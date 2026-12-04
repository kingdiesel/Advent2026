// https://adventofcode.com/2026/day/3

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#define SAMPLE_INPUT 0

struct GridPoint
{
	GridPoint(bool is_ground)
		: m_is_ground(is_ground)
	{
	}

	bool IsGround() const
	{
		return m_is_ground;
	}

	bool IsTree() const
	{
		return !IsGround();
	}
	bool m_is_ground = false;
};

class Grid
{
public:
	void SetRows(int rows)
	{
		m_rows = rows;
	}

	void SetColumns(int columns)
	{
		m_columns = columns;
	}
	const GridPoint& GetGridPoint(int x, int y) const
	{
		return m_Grid[x * m_columns + y];
	}

	void AddGridPoint(const GridPoint& grid_point)
	{
		m_Grid.push_back(grid_point);
	}

	// returns false if square extends beyond the grid boundaries
	bool IsValidSquareSize(int corner_x, int corner_y, int square_size) const
	{
		if (corner_x + square_size >= m_rows || corner_y + square_size >= m_columns)
		{
			return false;
		}
		return true;
	}

	// checks to see if there is tree at all four corners of the square
	bool HasTreeSquare(int corner_x, int corner_y, int square_size, int num_rotations = 0) const
	{
		bool b_top_left_square = GetGridPoint(corner_x + num_rotations, corner_y).IsTree();
		bool b_top_right_square = GetGridPoint(corner_x + square_size, corner_y + num_rotations).IsTree();
		bool b_bottom_left_square = GetGridPoint(corner_x, corner_y + square_size - num_rotations).IsTree();
		bool b_bottom_right_square = GetGridPoint(corner_x + square_size - num_rotations, corner_y + square_size).IsTree();
		return b_top_left_square && b_top_right_square && b_bottom_left_square && b_bottom_right_square;
	}
private:
	std::vector<GridPoint> m_Grid;
	int m_rows = 0;
	int m_columns = 0;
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
	int rows = 0, columns = 0;
	Grid grid;

	// init grid
	while (std::getline(input_file, line))
	{
		columns = static_cast<int>(line.length());
		for (char c : line)
		{
			if (c == '.')
			{
				grid.AddGridPoint(GridPoint(true));
			}
			else
			{
				grid.AddGridPoint(GridPoint(false));
			}
		}
		rows++;
	}
	grid.SetRows(rows);
	grid.SetColumns(columns);

	// create a square and grow it up to max size and each point, if it the growing square
	// matches a tree at each corner -- it's a match.
	int cur_row = 0, cur_col = 0;
	int max_square_size = std::min(rows, columns);
	int num_squares = 0;
	for(int cur_row = 0; cur_row < rows; cur_row++)
	{
		for(int cur_col = 0; cur_col < columns; cur_col++)
		{
			for (int i = 1; i < max_square_size; i++)
			{
				if (grid.IsValidSquareSize(cur_row, cur_col, i))
				{
					if (grid.HasTreeSquare(cur_row, cur_col, i))
					{
						num_squares++;
					}
				}
			}
		}
	}
	std::cout << "Number of non-rotated squares: " << num_squares << std::endl;

	// part 2
	cur_row = 0, cur_col = 0;
	num_squares = 0;
	for (int cur_row = 0; cur_row < rows; cur_row++)
	{
		for (int cur_col = 0; cur_col < columns; cur_col++)
		{
			for (int i = 1; i < max_square_size; i++)
			{
				if (grid.IsValidSquareSize(cur_row, cur_col, i))
				{
					// a square can be rotated at most max square size times before it becomes the same data
					for (int j = 0; j < i; ++j)
					{
						if (grid.HasTreeSquare(cur_row, cur_col, i, j))
						{
							num_squares++;
						}
					}
				}
			}
		}
	}

	std::cout << "Number of rotated squares: " << num_squares << std::endl;
}
