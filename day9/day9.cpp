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
#define SAMPLE_INPUT 1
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
class Grid
{
public:
	Grid(const int width, const int height) :
		m_width(width), m_height(height)
	{
		m_grid.resize(height, std::vector<char>(width, 0));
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

	/*
		| takes 2 microseconds to print.
		- takes 3 microseconds to print.
		F takes 5 microseconds to print.
		7 takes 7 microseconds to print.
		L takes 11 microseconds to print.
		J takes 13 microseconds to print.
	*/
	static int GetCost(char c)
	{
		switch (c)
		{
			case '|':
				return 2;
			case '-':
				return 3;
			case 'F':
				return 5;
			case '7':
				return 7;
			case 'L':
				return 11;
			case 'J':
				return 13;
			default:
				assert(false);
				return 0;
		}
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
	grid.PrintGrid();
}