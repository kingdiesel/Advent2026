// https://adventofcode.com/2026/day/4

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <limits>

#define SAMPLE_INPUT 0

char g_red = 'r';
char g_orange = 'o';
char g_yellow = 'y';
char g_blue = 'b';
char g_green = 'g';
char g_violet = 'v';

char g_colors[] = { g_red, g_orange, g_yellow, g_blue, g_green, g_violet };

class Pattern
{
public:
	Pattern() = default;

	Pattern(const std::string& pattern)
		: m_pattern(pattern)
	{
	}
	const std::string& GetPattern() const
	{
		return m_pattern;
	}

	void SetPattern(const std::string& pattern)
	{
		m_pattern = pattern;
	}

	int GetLength() const
	{
		return static_cast<int>(m_pattern.length());
	}

	char GetCharacter(int index) const
	{
		return m_pattern[index];
	}

	void SetCharacter(int index, char character)
	{
		m_pattern[index] = character;
	}

	void Assign(int length, char character)
	{
		m_pattern.assign(length, character);
	}

	bool operator==(const Pattern& other) const
	{
		if (m_pattern.length() != other.m_pattern.length())
		{
			return false;
		}

		for (int i = 0; i < GetLength(); i++)
		{
			if (m_pattern[i] == '?' || other.m_pattern[i] == '?')
			{
				continue;
			}
			if (m_pattern[i] == other.m_pattern[i])
			{
				continue;
			}
			return false;
		}
		return true;
	}

	void operator+=(const Pattern& other)
	{
		m_pattern += other.m_pattern;
	}

	void Resize(int new_length)
	{
		if (new_length < 0)
		{
			new_length = 0;
		}
		m_pattern.resize(new_length);
	}
private:
	std::string m_pattern;
};

struct KnownColor
{
	int position;
	char color;
};
std::vector<KnownColor> g_known_colors;

bool FindCandidateForLength(const int candidate_length, Pattern& candidate)
{
	// all wildcards
	candidate.Assign(candidate_length, '?');

	// fill in the known colors
	for (const KnownColor& known : g_known_colors)
	{
		int candidate_index = known.position % candidate_length;
		char candidate_color = candidate.GetCharacter(candidate_index);

		if (candidate_color == '?')
		{
			candidate.SetCharacter(candidate_index, known.color);
		}
		else if (candidate_color != known.color)
		{
			return false;
		}
	}

	for (int i = 0; i < candidate.GetLength(); ++i)
	{
		if (candidate.GetCharacter(i) == '?')
		{
			candidate.SetCharacter(i, g_colors[0]);
		}
	}

	return true;
}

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

	std::string pattern_temp;
	Pattern pattern;
	std::vector<Pattern> pattern_list;
	while (input_file >> pattern_temp)
	{
		pattern += Pattern{ pattern_temp };
	}
	pattern_list.push_back(pattern);


	int total_pattern_lengths = 0;
	for (const Pattern& pattern : pattern_list)
	{
		for (int i = 0; i < pattern.GetLength(); ++i)
		{
			if (pattern.GetCharacter(i) != '?')
			{
				g_known_colors.push_back({ i, pattern.GetCharacter(i) });
			}
		}

		bool found = false;
		for (int length = 1; length <= pattern.GetLength() && !found; ++length)
		{
			Pattern candidate;

			if (FindCandidateForLength(length, candidate))
			{
				std::cout << pattern.GetPattern() << ":" << candidate.GetPattern() << ":" << candidate.GetLength() << std::endl;
				found = true;
				total_pattern_lengths += length;
			}
		}
	}
	
	std::cout << "Total pattern lengths: " << total_pattern_lengths << std::endl;
}
