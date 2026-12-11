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

class ConstraintMatrix
{
public:
	void AddPoint(const std::string& name, const Point& point)
	{
		const int variable = AddVariable(name);
		AddRow();

		m_matrix.back()[variable] = 1;
		m_matrix.back()[GetXColumn()] = point.x;
		m_matrix.back()[GetYColumn()] = point.y;
	}

	void AddPointRelative(const std::string& target, const Point& offset, const std::string& source)
	{
		const int target_variable = AddVariable(target);
		const int source_variable = AddVariable(source);
		AddRow();

		m_matrix.back()[target_variable] = 1;
		m_matrix.back()[source_variable] = -1;
		m_matrix.back()[GetXColumn()] = offset.x;
		m_matrix.back()[GetYColumn()] = offset.y;
	}

	void AddPointBetween(const std::string& name, const std::string& one, const std::string& two)
	{
		const int name_variable = AddVariable(name);
		const int one_variable = AddVariable(one);
		const int two_variable = AddVariable(two);
		AddRow();

		m_matrix.back()[name_variable] = 2;
		m_matrix.back()[one_variable] = -1;
		m_matrix.back()[two_variable] = -1;
	}

	void Reduce()
	{
		m_pivot_rows.clear();

		const int variable_count = static_cast<int>(m_variable_indices.size());
		const int row_count = static_cast<int>(m_matrix.size());
		int pivot_row = 0;

		for (int pivot_column = 0; pivot_column < variable_count && pivot_row < row_count; ++pivot_column)
		{
			const int pivot = GetPivotRow(pivot_row, pivot_column);
			if (pivot == -1 || IsZero(m_matrix[pivot][pivot_column]))
			{
				continue;
			}

			SwapRows(pivot_row, pivot);

			const double pivot_value = m_matrix[pivot_row][pivot_column];
			ScaleRow(m_matrix[pivot_row], 1.0 / pivot_value);

			for (int row = 0; row < row_count; ++row)
			{
				if (row == pivot_row)
				{
					continue;
				}

				const double factor = m_matrix[row][pivot_column];
				if (IsZero(factor))
				{
					continue;
				}

				std::vector<double> scaled_pivot_row = m_matrix[pivot_row];
				ScaleRow(scaled_pivot_row, -factor);
				AddRows(m_matrix[row], scaled_pivot_row);
				m_matrix[row][pivot_column] = 0;
			}

			m_pivot_rows[pivot_column] = pivot_row;
			++pivot_row;
		}

		m_is_reduced = true;
	}

	void PrintMatrix() const
	{
		for (const std::vector<double>& row : m_matrix)
		{
			for (double value : row)
			{
				std::cout << std::setw(12) << value << " ";
			}
			std::cout << std::endl;
		}
	}

	Point GetPoint(const std::string& name) const
	{
		const int variable = m_variable_indices.at(name);
		const int row = m_pivot_rows.at(variable);
		return Point{
			static_cast<int>(std::llround(m_matrix[row][GetXColumn()])),
			static_cast<int>(std::llround(m_matrix[row][GetYColumn()])) };
	}

private:
	static bool IsZero(double value)
	{
		return std::abs(value) < 0.000001;
	}

	int AddVariable(const std::string& name)
	{
		const auto found = m_variable_indices.find(name);
		if (found != m_variable_indices.end())
		{
			return found->second;
		}

		const int variable = static_cast<int>(m_variable_indices.size());
		m_variable_indices[name] = variable;

		for (std::vector<double>& row : m_matrix)
		{
			row.insert(row.begin() + variable, 0);
		}

		return variable;
	}

	void AddRow()
	{
		m_matrix.push_back(std::vector<double>(m_variable_indices.size() + 2, 0));
	}

	int GetXColumn() const
	{
		return static_cast<int>(m_variable_indices.size());
	}

	int GetYColumn() const
	{
		return GetXColumn() + 1;
	}

	int GetPivotRow(int start_row, int pivot_column) const
	{
		int pivot_row = -1;
		double max_value = 0;

		for (int row = start_row; row < m_matrix.size(); ++row)
		{
			const double value = std::abs(m_matrix[row][pivot_column]);
			if (value > max_value)
			{
				max_value = value;
				pivot_row = row;
			}
		}

		return pivot_row;
	}

	static void ScaleRow(std::vector<double>& row, double scale)
	{
		for (double& value : row)
		{
			value *= scale;
		}
	}

	static void AddRows(std::vector<double>& target_row, const std::vector<double>& source_row)
	{
		for (int column = 0; column < target_row.size(); ++column)
		{
			target_row[column] += source_row[column];
		}
	}

	void SwapRows(int row_one, int row_two)
	{
		std::swap(m_matrix[row_one], m_matrix[row_two]);
	}

	std::map<std::string, int> m_variable_indices;
	std::vector<std::vector<double>> m_matrix;
	std::map<int, int> m_pivot_rows;
	bool m_is_reduced = false;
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

	ConstraintMatrix constraints;
	while (std::getline(input_file, line))
	{
		std::smatch matches;

		if (std::regex_match(line, matches, is_at_pattern))
		{
			const std::string name = matches[1];
			const Point point{ std::stoi(matches[3]), std::stoi(matches[4]) };
			constraints.AddPoint(name, point);
		}
		else if (std::regex_match(line, matches, relative_pattern))
		{
			const std::string target = matches[1];
			const Point offset{ std::stoi(matches[2]), std::stoi(matches[3]) };
			const std::string source = matches[4];
			constraints.AddPointRelative(target, offset, source);
		}
		else if (std::regex_match(line, matches, between_pattern))
		{
			constraints.AddPointBetween(matches[1], matches[2], matches[3]);
		}
	}

	constraints.Reduce();
	std::cout << constraints.GetPoint("X") << std::endl;
	constraints.PrintMatrix();
#if 0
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
#endif
}
