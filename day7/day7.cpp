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
				std::cout << name << " is at " << x << "," << y << std::endl;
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

				std::cout << target << " is " << dx << "," << dy << " from " << source << std::endl;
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

				std::cout << name << " is between " << one << " and " << two << std::endl;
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
}