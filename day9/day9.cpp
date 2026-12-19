// https://adventofcode.com/2026/day/8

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
#include <assert.h>
#define SAMPLE_INPUT 0
/*
	# is an obstruction; no traces can pass through this tile.
	. is a damaged trace. A trace clearly was supposed to be here, but you can't tell what shape it needs to be.
	| is a vertical trace. It connects to the tiles above and below it.
	- is a horizontal trace. It connects to its left and right.
	The last four types of tiles are all corner-shaped traces:
	F connects to the tile below it and the tile to the right.
	7 connects to the tile below it and the tile to the left.
	L connects to the tile above it and the tile to the right.
	J connects to the tile above it and the tile to the left.
*/

struct Connection
{
	bool up = false;
	bool down = false;
	bool left = false;
	bool right = false;

	int GetNumConnections() const
	{
		return up + down + left + right;
	}

	void Reset()
	{
		up = down = left = right = false;
	}
};

class Grid
{
public:
	Grid(const int width, const int height) :
		m_width(width), m_height(height)
	{
		m_grid.resize(height, std::vector<char>(width, 0));
	}

	char GetTileBasedOnConnection(const Connection& connection) const
	{
		// up down
		if (connection.up && connection.down && !connection.left && !connection.right)
		{
			return '|';
		}
		// left right
		else if (!connection.up && !connection.down && connection.left && connection.right)
		{
			return '-';
		}
		// down right
		else if (!connection.up && connection.down && !connection.left && connection.right)
		{
			return 'F';
		}
		// down left
		else if (!connection.up && connection.down && connection.left && !connection.right)
		{
			return '7';
		}
		// up right
		else if (connection.up && !connection.down && !connection.left && connection.right)
		{
			return 'L';
		}
		// up left
		else if (connection.up && !connection.down && connection.left && !connection.right)
		{
			return 'J';
		}
		// no connections
		else
		{
			return '.';
		}
	}

	bool HasKnownConnectionUp(int x, int y) const
	{
		if (y <= 0)
		{
			return false;
		}
		char tile = m_grid[y - 1][x];
		return tile == '|' || tile == 'F' || tile == '7';
	}

	bool HasPossibleConnectionUp(int x, int y) const
	{
		if (y <= 0)
		{
			return false;
		}
		char tile = m_grid[y - 1][x];
		return tile == '|' || tile == 'F' || tile == '7' || tile == '.';
	}

	bool IsBlockedUp(int x, int y) const
	{
		if (y <= 0)
		{
			return true;
		}
		char tile = m_grid[y - 1][x];
		return tile == '#' || tile == 'J' || tile == 'L' || tile == '-';
	}

	bool HasKnownConnectionDown(int x, int y) const
	{
		if (y >= m_height - 1)
		{
			return false;
		}
		char tile = m_grid[y + 1][x];
		return tile == '|' || tile == 'L' || tile == 'J';
	}

	bool HasPossibleConnectionDown(int x, int y) const
	{
		if (y >= m_height - 1)
		{
			return false;
		}
		char tile = m_grid[y + 1][x];
		return tile == '|' || tile == 'L' || tile == 'J' || tile == '.';
	}

	bool IsBlockedDown(int x, int y) const
	{
		if (y >= m_height - 1)
		{
			return true;
		}
		
		char tile = m_grid[y + 1][x];
		return tile == '#' || tile == '7' || tile == 'F' || tile == '-';
	}

	bool HasKnownConnectionLeft(int x, int y) const
	{
		if (x <= 0)
		{
			return false;
		}
		char tile = m_grid[y][x - 1];
		return tile == '-' || tile == 'L' || tile == 'F';
	}

	bool HasPossibleConnectionLeft(int x, int y) const
	{
		if (x <= 0)
		{
			return false;
		}
		char tile = m_grid[y][x - 1];
		return tile == '-' || tile == 'L' || tile == 'F' || tile == '.';
	}

	bool IsBlockedLeft(int x, int y) const
	{

		if (x <= 0)
		{
			return true;
		}
		char tile = m_grid[y][x - 1];
		return tile == '#' || tile == 'J' || tile == '7' || tile == '|';
	}

	bool HasKnownConnectionRight(int x, int y) const
	{
		if (x >= m_width - 1)
		{
			return false;
		}
		char tile = m_grid[y][x + 1];
		return tile == '-' || tile == '7' || tile == 'J';
	}

	bool HasPossibleConnectionRight(int x, int y) const
	{
		if (x >= m_width - 1)
		{
			return false;
		}
		char tile = m_grid[y][x + 1];
		return tile == '-' || tile == '7' || tile == 'J' || tile == '.';
	}

	bool IsBlockedRight(int x, int y) const
	{
		if (x >= m_width - 1)
		{
			return true;
		}
		char tile = m_grid[y][x + 1];
		return tile == '#' || tile == 'L' || tile == 'F' || tile == '|';
	}

	Connection GetConnectionForTile(int x, int y) const
	{
		Connection connection;
		{
			// check for 100% connections based on known tiles around this tile
			connection.up = HasKnownConnectionUp(x, y);
			connection.down = HasKnownConnectionDown(x, y);
			connection.left = HasKnownConnectionLeft(x, y);
			connection.right = HasKnownConnectionRight(x, y);
			if (connection.GetNumConnections() == 2)
			{
				return connection;
			}

			// check for being absoluately blocked in two directions
			connection.up = !IsBlockedUp(x, y);
			connection.down = !IsBlockedDown(x, y);
			connection.left = !IsBlockedLeft(x, y);
			connection.right = !IsBlockedRight(x, y);
			if (connection.GetNumConnections() == 2)
			{
				return connection;
			}

		}
		
		connection.Reset();
		return connection;
	}

	void SetTile(const int x, const int y, const char tile)
	{
		assert(x >= 0 && x < m_width);
		assert(y >= 0 && y < m_height);
		assert(tile == '#' || tile == '.' || tile == '|' || tile == '-' || tile == 'F' || tile == '7' || tile == 'L' || tile == 'J');
		m_grid[y][x] = tile;
	}

	void PrintGrid() const
	{
		for (int y = 0; y < m_height; ++y)
		{
			for (int x = 0; x < m_width; ++x)
			{
				std::cout << m_grid[y][x];
			}
			std::cout << std::endl;
		}
	}

	void SolveGrid()
	{
		constexpr int iterations = 1000;
		for (int i = 0; i < iterations; ++i)
		{
			for (int y = 0; y < m_height; ++y)
			{
				for (int x = 0; x < m_width; ++x)
				{
					if (m_grid[y][x] == '.')
					{
						Connection connection = GetConnectionForTile(x, y);
						char new_tile = GetTileBasedOnConnection(connection);
						m_grid[y][x] = new_tile;
					}
				}
			}
		}
	}

	/*
		| takes 2 microseconds to print.
		- takes 3 microseconds to print.
		F takes 5 microseconds to print.
		7 takes 7 microseconds to print.
		L takes 11 microseconds to print.
		J takes 13 microseconds to print.

		So, the print time of a tile in the top-left corner would be multiplied by a position factor of 1 (1 + 0 + 0), 
		whereas the print time of a tile in the bottom-right corner of a board which is 26 tiles tall and 3 tiles wide 
		would be multiplied by a position factor of 2026 (1 + 25 + 2000). (If that bottom-right tile were a J shape, 
		it would take a total of 26338 microseconds (13 * 2026) to print that one trace.)
	*/
	int64_t GetCost(char c, int x, int y) const
	{
		const int position_factor = 1 + y + (x * 1000);
		switch (c)
		{
			case '|':
				return 2 * position_factor;
			case '-':
				return 3 * position_factor;
			case 'F':
				return 5 * position_factor;
			case '7':
				return 7 * position_factor;
			case 'L':
				return 11 * position_factor;
			case 'J':
				return 13 * position_factor;
			default:
				assert(false);
				return 0;
		}
	}

	int64_t GetGridCost() const
	{
		int64_t total_cost = 0;
		for (int y = 0; y < m_height; ++y)
		{
			for (int x = 0; x < m_width; ++x)
			{
				char tile = m_grid[y][x];
				if (tile == '#' || tile == '.')
				{
					continue;
				}
				total_cost += GetCost(tile, x, y);
			}
		}
		return total_cost;
	}
private:
	std::vector<std::vector<char>> m_grid;
	int m_width = 0;
	int m_height = 0;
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
	int width = 0, height = 0;
	std::vector<std::string> lines;
	while (std::getline(input_file, line))
	{
		width = static_cast<int>(line.size());
		height++;
		lines.push_back(line);
	}

	Grid grid(width, height);
	for(int y = 0; y < height; ++y)
	{
		for(int x = 0; x < width; ++x)
		{
			grid.SetTile(x, y, lines[y][x]);
		}
	}
	//grid.PrintGrid();
	grid.SolveGrid();
	std::cout << std::endl;
	//grid.PrintGrid();
	std::cout << std::endl;
	std::cout <<  grid.GetGridCost() << std::endl;
}