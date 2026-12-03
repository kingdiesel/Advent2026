// https://adventofcode.com/2026/day/1
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

#define SAMPLE_INPUT 0

struct id_element
{
	int id = 0;
	int count = 0;

	bool operator==(const id_element& other) const
	{
		return id == other.id;
	}
	
	bool operator==(const int id) const
	{
		return this->id == id;
	}

	bool operator<(const id_element& other) const
	{
		return count < other.count;
	}

	bool operator>(const id_element& other) const
	{
		return count > other.count;
	}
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

	int id = 0;
	std::vector<id_element> id_list;
	while (input_file >> id)
	{
		auto it = std::find(id_list.begin(), id_list.end(), id);
		if (it != id_list.end())
		{
			it->count++;
		}
		else
		{
			id_list.push_back({id, 1});
		}
	}

	std::sort(id_list.begin(), id_list.end(), std::greater<id_element>());
	std::cout << id_list[0].id * id_list[1].id * id_list[2].id << std::endl;

	std::sort(id_list.begin(), id_list.end(), std::less<id_element>());
	std::cout << id_list[0].id * id_list[1].id * id_list[2].id << std::endl;
}