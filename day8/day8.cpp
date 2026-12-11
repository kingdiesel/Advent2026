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

	std::string seed;
	int password_start = 0;
	int password_length = 0;

	std::string line;
	while (std::getline(input_file, line))
	{
		if (line.starts_with("Seed:"))
		{
			seed = line.substr(6);
		}
		else if (line.starts_with("Password start:"))
		{
			password_start = std::stoi(line.substr(15));
		}
		else if (line.starts_with("Password length:"))
		{
			password_length = std::stoi(line.substr(16));
		}
	}

	std::cout << seed << std::endl;
	std::cout << password_start << std::endl;
	std::cout << password_length << std::endl;

	password_start += 100000000000000;
	

	std::string extended_string = seed;
	int step = 0;
	auto GetStepString = [](const int step, const std::string password_string) -> std::string
	{
		std::string sub = password_string.substr(step, step+1);
		std::reverse(sub.begin(), sub.end());
		return sub;
	};
	
	while (extended_string.length() < password_start + password_length)
	{
		const std::string to_append = GetStepString(step, extended_string);
		extended_string += to_append;
		++step;
		std::cout << step << ": " << extended_string << std::endl;
	}

	const std::string password = extended_string.substr(password_start-1, password_length);
	std::cout << "Password: " << password;
}