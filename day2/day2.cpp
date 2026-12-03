// https://adventofcode.com/2026/day/2
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

#define SAMPLE_INPUT 0

class Robot
{
public:
	Robot()
	{

	}

	void Seek(char waypoint)
	{
		int current_index = GetIndex(m_current_waypoint);
		int target_index = GetIndex(waypoint);

		if (current_index < target_index)
		{
			m_total_distance += target_index - current_index;
		}
		else if (current_index > target_index)
		{
			m_total_distance += 6 - (current_index - target_index);
		}
		else
		{
			m_total_distance += 6;
		}
		m_current_waypoint = waypoint;
	}

	int GetIndex(char waypoint) const
	{
		switch (waypoint)
		{
			case 'r':
				return 0;
			case 'o':
				return 1;
			case 'y':
				return 2;
			case 'g':
				return 3;
			case 'b':
				return 4;
			case 'v':
				return 5;
		}
		return -1;
	}

	int GetTotalDistance() const
	{
		return m_total_distance;
	}
private:
	char m_current_waypoint = 'r';
	int m_total_distance = 0;
	char m_waypoints[6] = { 'r', 'o', 'y', 'g', 'b', 'v' };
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

	std::stringstream buffer;
	buffer << input_file.rdbuf();
	std::string waypoints = buffer.str();

	Robot robot;
	for (char c : waypoints)
	{
		robot.Seek(c);
	}

	std::cout << "Total distance: " << robot.GetTotalDistance() << std::endl;
}