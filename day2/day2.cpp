// https://adventofcode.com/2026/day/2
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#define SAMPLE_INPUT 0
class Robot
{
public:
	Robot()
	{

	}

	void Seek(char waypoint)
	{
		m_total_distance += GetDistance(m_current_waypoint, waypoint);
		m_current_waypoint = waypoint;
	}

	static int GetDistance(char waypoint_a, char waypoint_b)
	{
		int current_index = GetIndex(waypoint_a);
		int target_index = GetIndex(waypoint_b);

		if (current_index < target_index)
		{
			return target_index - current_index;
		}
		else if (current_index > target_index)
		{
			return 6 - (current_index - target_index);
		}
		else
		{
			return 6;
		}
	}

	static int GetIndex(char waypoint)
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

	char GetCurrentWaypoint() const
	{
		return m_current_waypoint;
	}
private:
	char m_current_waypoint = 'r';
	int m_total_distance = 0;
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

	// part 2
	Robot robot2;
	std::vector<char> waypoint_list(waypoints.begin(), waypoints.end());

	while(true)
	{
		// sort by distance
		char waypoint = robot2.GetCurrentWaypoint();
		std::sort(waypoint_list.begin(), waypoint_list.end(), [waypoint](char a, char b) {
			return Robot::GetDistance(waypoint, a) > Robot::GetDistance(waypoint, b);
			});

		// seek until the waypoint changes
		int waypoints_used = 0;
		char seeking_waypoint = waypoint_list[0];
		for (char c : waypoint_list)
		{
			if (c != seeking_waypoint)
			{
				break;
			}
			robot2.Seek(c);
			waypoints_used++;
		}

		// erase the waypoints that were used
		waypoint_list.erase(waypoint_list.begin(), waypoint_list.begin() + std::min<size_t>(waypoints_used, waypoint_list.size()));

		if (waypoint_list.empty())
		{
			break;
		}
	}
	std::cout << "Total distance: " << robot2.GetTotalDistance() << std::endl;
}