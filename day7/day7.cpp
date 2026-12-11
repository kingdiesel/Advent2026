// https://adventofcode.com/2026/day/7

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <format>
#include <map>
#include <ranges>
#include <string_view>
#include <queue>
#include <regex>
#include <assert.h>
#include <iomanip>
#include <cmath>

#define SAMPLE_INPUT 0

struct Point
{
	int x = 0;
	int y = 0;

	Point operator+(const Point& other) const
	{
		return Point{ x + other.x, y + other.y };
	}

	Point operator/(int divisor) const
	{
		return Point{ x / divisor, y / divisor };
	}

	friend std::ostream& operator<<(std::ostream& os, const Point& p)
	{
		os << p.x << ", " << p.y;
		return os;
	}
};

class Grid
{
public:
	Point GetPoint(const std::string& name)
	{
		if (m_grid.find(name) != m_grid.end())
		{
			return m_grid.at(name);
		}
		return {};
	}
	bool HasPoint(const std::string& name) const
	{
		return m_grid.find(name) != m_grid.end();
	}
	
	void AddPoint(const std::string& name, const Point& p)
	{
		assert(!HasPoint(name));
		m_grid[name] = p;
	}

	void AddPointRelative(const std::string& name, const Point& relative_coordinate, const std::string& relative_to)
	{
		assert(HasPoint(relative_to));
		assert(!HasPoint(name));

		const Point location = m_grid[relative_to] + relative_coordinate;
		m_grid[name] = location;
	}

	void AddPointBetween(const std::string& name, const Point& one, const Point& two)
	{
		assert(!HasPoint(name));
		const Point location = (one + two) / 2;
		m_grid[name] = location;
	}
private:
	std::map<std::string, Point> m_grid;
};

int main()
{
#if SAMPLE_INPUT
	std::ifstream input_file("sample_input.txt");
#else
	std::ifstream input_file("input.txt");
#endif
	if (!input_file)
	{
		std::cerr << "Cannot open file.";
		return 1;
	}

	std::string line;
	std::regex is_at_pattern(R"(^(\S+)\s+(.+?)\s+(\d+),(\d+)$)");
	std::regex between_pattern(R"(^(\S+)\s+is\s+between\s+(\S+)\s+and\s+(\S+)$)");
	std::regex relative_pattern(R"(^(\S+)\s+is\s+([+-]?\d+),([+-]?\d+)\s+from\s+(\S+)$)");

	std::vector<std::string> instructions;
	while (std::getline(input_file, line))
	{
		instructions.push_back(line);
	}

	Grid grid;
	while (!grid.HasPoint("SHOVEL"))
	{
		for (const std::string& instruction : instructions)
		{
			std::smatch matches;

			// is at
			if (std::regex_match(instruction, matches, is_at_pattern))
			{
				std::string name = matches[1];
				int x = std::stoi(matches[3]);
				int y = std::stoi(matches[4]);
				//std::cout << name << " is at " << x << "," << y << std::endl;
				if (!grid.HasPoint(name))
				{
					grid.AddPoint(name, Point{ x, y });
				}
				continue;
			}

			// is relative to
			if (std::regex_match(instruction, matches, relative_pattern))
			{
				std::string target = matches[1];
				int dx = std::stoi(matches[2]);
				int dy = std::stoi(matches[3]);
				std::string source = matches[4];

				//std::cout << target << " is " << dx << "," << dy << " from " << source << std::endl;
				if (grid.HasPoint(source) && !grid.HasPoint(target))
				{
					grid.AddPointRelative(target, Point{ dx,dy }, source);
				}
				continue;
			}

			// is between
			if (std::regex_match(instruction, matches, between_pattern))
			{
				std::string name = matches[1];
				std::string one = matches[2];
				std::string two = matches[3];

				//std::cout << name << " is between " << one << " and " << two << std::endl;
				if (!grid.HasPoint(name) && grid.HasPoint(one) && grid.HasPoint(two))
				{
					Point point_one = grid.GetPoint(one);
					Point point_two = grid.GetPoint(two);
					grid.AddPointBetween(name, point_one, point_two);
				}

			}
		}
	}

	Point shovel_point = grid.GetPoint("SHOVEL");
	std::cout << shovel_point << std::endl;

	// constraint solver
	/*
		A is at 10606,13707,  a = x,y
		B is +17,-161 from A, -a + b = 17,-161
		C is -91,+60 from D, -d + c = -91,60
		E is at 10379,13888, e = x,y
		G is +0,-0 from H, -h + g = 0,0
		SHOVEL is between F and C, 2S - f - c = 0,0
		F is at 9960,13817, f = x,y
		D is between E and B, 2d - e - b = 0,0
	*/

	// lhs variables: A, B, C, D, E, F, G, H, SHOVEL
	// rhs variables: x, y

	int columns = 11;	// lhs + rhs
	int rows = 8;		// number of constraints

	std::vector<std::vector<double>> matrix(rows, std::vector<double>(columns, 0));
	matrix[0][0] = 1; matrix[0][9] = 10606; matrix[0][10] = 13707;
	matrix[1][0] = -1; matrix[1][1] = 1; matrix[1][9] = 17; matrix[1][10] = -161;
	matrix[2][2] = 1; matrix[2][3] = -1; matrix[2][9] = -91; matrix[2][10] = 60;
	matrix[3][4] = 1; matrix[3][9] = 10379; matrix[3][10] = 13888;
	matrix[4][6] = 1; matrix[4][7] = -1;
	matrix[5][2] = -1; matrix[5][5] = -1; matrix[5][8] = 2;
	matrix[6][5] = 1; matrix[6][9] = 9960; matrix[6][10] = 13817;
	matrix[7][1] = -1; matrix[7][3] = 2; matrix[7][4] = -1;

	auto PrettyPrintMatrix = [&]()
	{
		for(int i = 0; i < rows; ++i)
		{
			for(int j = 0; j < columns; ++j)
			{
				std::cout << std::setw(6) << matrix[i][j] << " ";
			}
			std::cout << std::endl;
		}
	};

	auto IsZero = [](double value)
	{
		return std::abs(value) < 0.000001;
	};

	auto ScaleRow = [](std::vector<double>& row, double scale)
	{
		for (double& value : row)
		{
			value *= scale;
		}
	};

	auto AddRows = [](std::vector<double>& target_row,
		const std::vector<double>& source_row)
	{
		for (int column = 0; column < target_row.size(); ++column)
		{
			target_row[column] += source_row[column];
		}
	};

	auto GetPivotRow = [&](int start_row, int pivot_column) -> int
	{
		int pivot_row = -1;
		double max_value = 0.0;
		for (int row = start_row; row < rows; ++row)
		{
			const double value = std::abs(matrix[row][pivot_column]);

			if (value > max_value)
			{
				max_value = value;
				pivot_row = row;
			}
		}
		return pivot_row;
	};

	auto SwapRows = [&](int row1, int row2)
	{
		std::swap(matrix[row1], matrix[row2]);
	};

	PrettyPrintMatrix();

	/*
		1      0      0      0      0      0      0      0      0  10606  13707
	   -1      1      0      0      0      0      0      0      0     17   -161
		0      0      1     -1      0      0      0      0      0    -91     60
		0      0      0      0      1      0      0      0      0  10379  13888
		0      0      0      0      0      0      1     -1      0      0      0
		0      0     -1      0      0     -1      0      0      2      0      0
		0      0      0      0      0      1      0      0      0   9960  13817
		0     -1      0      2     -1      0      0      0      0      0      0
	*/

	/*
		For the first pivot:

		1. Use column A.
		2. Find the largest absolute coefficient in that column.
		3. Swap that row into row 0.
		4. Divide the pivot row by its pivot.
		5. Eliminate column A from every other row, including both RHS columns.
	*/

	const int variable_columns = 9;
	int pivot_row = 0;

	for (int pivot_column = 0; pivot_column < variable_columns && pivot_row < rows; ++pivot_column)
	{
		const int pivot = GetPivotRow(pivot_row, pivot_column);
		if (pivot == -1 || IsZero(matrix[pivot][pivot_column]))
		{
			continue;
		}

		SwapRows(pivot_row, pivot);

		const double pivot_value = matrix[pivot_row][pivot_column];
		ScaleRow(matrix[pivot_row], 1.0 / pivot_value);

		for (int row = 0; row < rows; ++row)
		{
			if (row == pivot_row)
			{
				continue;
			}

			const double factor = matrix[row][pivot_column];
			if (IsZero(factor))
			{
				continue;
			}

			std::vector<double> scaled_pivot_row = matrix[pivot_row];
			ScaleRow(scaled_pivot_row, -factor);
			AddRows(matrix[row], scaled_pivot_row);
			matrix[row][pivot_column] = 0.0;
		}

		++pivot_row;
	}

	std::cout << "Reduced matrix:" << std::endl;
	PrettyPrintMatrix();
}
