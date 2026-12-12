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
		// https://letstalkscience.ca/educational-resources/backgrounders/gauss-summation
		return seed.length() + (step * (step + 1)) / 2;
	};

	auto PrintStepTable = [&GetLengthAtStep](const int64_t step)
	{
		const int64_t previous_length = GetLengthAtStep(step - 1);

		std::cout << "Step " << step << " block:" << std::endl;

		std::cout << "position:";
		for (int64_t offset = 1; offset <= step; ++offset)
		{
			std::cout << " " << previous_length + offset;
		}
		std::cout << std::endl;

		std::cout << "offset:  ";
		for (int64_t offset = 1; offset <= step; ++offset)
		{
			std::cout << " " << offset;
		}
		std::cout << std::endl;

		std::cout << "source:  ";
		for (int64_t offset = 1; offset <= step; ++offset)
		{
			// reversed
			std::cout << " " << (2 * step - offset);
		}
		std::cout << std::endl;
	};

	PrintStepTable(20);

	int64_t step = 0;
	int64_t length_at_step = 0;
	while (length_at_step < password_start + password_length)
	{
		length_at_step = GetLengthAtStep(step);
		++step;
	}
	std::cout << step - 1 << ": " << length_at_step << std::endl;

	// 14142136: 100000012392321

	/*
		Step 20 block:
		position: 196 197 198 199 200 201 202 203 204 205 206 207 208 209 210 211 212 213 214 215
		offset:   1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
		source:   39 38 37 36 35 34 33 32 31 30 29 28 27 26 25 24 23 22 21 20
	*/

	// sample input answer "edebcaac"
	// the local offset of the password is at the end of the previous step

	auto GetStepForPosition = [&GetLengthAtStep](const int64_t position) -> int64_t
	{
		int64_t low = 1;
		int64_t high = 1;

		while (GetLengthAtStep(high) < position)
		{
			high *= 2;
		}

		while (low < high)
		{
			const int64_t middle = low + (high - low) / 2;
			if (GetLengthAtStep(middle) < position)
			{
				low = middle + 1;
			}
			else
			{
				high = middle;
			}
		}

		return low;
	};

	auto BacktrackPosition = [&seed, &GetLengthAtStep, &GetStepForPosition](int64_t position)
	{
		while (position > static_cast<int64_t>(seed.length()))
		{
			const int64_t step = GetStepForPosition(position);
			const int64_t previous_length = GetLengthAtStep(step - 1);
			position = previous_length + 2 * step - position;
		}

		return position;
	};

	std::string password;
	for (int64_t position = password_start; position < password_start + password_length; ++position)
	{
		const int64_t seed_position = BacktrackPosition(position);
		password += seed[seed_position - 1];
	}

	std::cout << "Password: " << password << std::endl;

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
