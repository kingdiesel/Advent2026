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

void Part1(const std::string& seed, int password_start, int password_length);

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
	int64_t password_start = 0;
	int64_t password_length = 0;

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

	// how many steps will it take to get to the password start?
	auto GetLengthAtStep = [&seed](const int64_t step) -> int64_t
	{
		return seed.length() + (step * (step + 1)) / 2;
	};

	int64_t step = 0;
	int64_t length_at_step = 0;
	while (length_at_step < password_start + password_length)
	{
		length_at_step = GetLengthAtStep(step);
		++step;
	}
	std::cout << step - 1 << ": " << length_at_step << std::endl;

	// 14142136: 100000012392321
}

void Part1(const std::string& seed, int password_start, int password_length)
{
	std::string extended_string = seed;
	int step = 0;
	auto GetStepString = [](const int step, const std::string password_string) -> std::string
		{
			std::string sub = password_string.substr(step, step + 1);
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

	const std::string password = extended_string.substr(password_start - 1, password_length);
	std::cout << "Password: " << password;
}