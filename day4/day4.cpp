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

	bool operator==(const Pattern& other) const
	{
		if (m_pattern.length() != other.m_pattern.length())
		{
			return false;
		}

		bool all_match = true;
		for (int i = 0; i < m_pattern.length(); i++)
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

class Printer
{
public:
	static void PrintPatttern(const Pattern& pattern, const int max_length, Pattern& output)
	{
		while(output.GetLength() < max_length)
		{
			output += pattern;
		}
		output.Resize(max_length);
	}
private:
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

	std::string pattern;
	std::vector<Pattern> pattern_list;
	int max_length = std::numeric_limits<int>::min();
	while (input_file >> pattern)
	{
		pattern_list.push_back({ pattern });
		if (static_cast<int>(pattern.length()) > max_length)
		{
			max_length = static_cast<int>(pattern.length());
		}
	}

	int total_pattern_lengths = 0;
	for (const Pattern& pattern : pattern_list)
	{
		bool found = false;
		for (int i = 0; i < 6; ++i)
		{
			Pattern potential_pattern({g_colors[i]});
			Pattern output_pattern;
			Printer::PrintPatttern(potential_pattern, pattern.GetLength(), output_pattern);
			if (output_pattern == pattern)
			{
				std::cout << pattern.GetPattern() << ":" << potential_pattern.GetPattern() << ":" << potential_pattern.GetLength() << std::endl;
				found = true;
				total_pattern_lengths += potential_pattern.GetLength();
				break;
			}
		}

		for (int i = 0; i < 6 && !found; ++i)
		{
			for (int j = 0; j < 6 && !found; ++j)
			{
				Pattern potential_pattern({ g_colors[i], g_colors[j] });
				Pattern output_pattern;
				Printer::PrintPatttern(potential_pattern, pattern.GetLength(), output_pattern);
				if (output_pattern == pattern)
				{
					std::cout << pattern.GetPattern() << ":" << potential_pattern.GetPattern() << ":" << potential_pattern.GetLength() << std::endl;
					found = true;
					total_pattern_lengths += potential_pattern.GetLength();
					break;
				}
			}
		}

		for (int i = 0; i < 6 && !found; ++i)
		{
			for (int j = 0; j < 6 && !found; ++j)
			{
				for (int k = 0; k < 6 && !found; ++k)
				{
					Pattern potential_pattern({ g_colors[i], g_colors[j], g_colors[k] });
					Pattern output_pattern;
					Printer::PrintPatttern(potential_pattern, pattern.GetLength(), output_pattern);
					if (output_pattern == pattern)
					{
						std::cout << pattern.GetPattern() << ":" << potential_pattern.GetPattern() << ":" << potential_pattern.GetLength() << std::endl;
						found = true;
						total_pattern_lengths += potential_pattern.GetLength();
						break;
					}
				}
			}
		}

		for (int i = 0; i < 6 && !found; ++i)
		{
			for (int j = 0; j < 6 && !found; ++j)
			{
				for (int k = 0; k < 6 && !found; ++k)
				{
					for (int l = 0; l < 6 && !found; ++l)
					{
						Pattern potential_pattern({ g_colors[i], g_colors[j], g_colors[k], g_colors[l] });
						Pattern output_pattern;
						Printer::PrintPatttern(potential_pattern, pattern.GetLength(), output_pattern);
						if (output_pattern == pattern)
						{
							std::cout << pattern.GetPattern() << ":" << potential_pattern.GetPattern() << ":" << potential_pattern.GetLength() << std::endl;
							found = true;
							total_pattern_lengths += potential_pattern.GetLength();
							break;
						}
					}
				}
			}
		}

		for (int i = 0; i < 6 && !found; ++i)
		{
			for (int j = 0; j < 6 && !found; ++j)
			{
				for (int k = 0; k < 6 && !found; ++k)
				{
					for (int l = 0; l < 6 && !found; ++l)
					{
						for (int m = 0; m < 6 && !found; ++m)
						{
							Pattern potential_pattern({ g_colors[i], g_colors[j], g_colors[k], g_colors[l], g_colors[m] });
							Pattern output_pattern;
							Printer::PrintPatttern(potential_pattern, pattern.GetLength(), output_pattern);
							if (output_pattern == pattern)
							{
								std::cout << pattern.GetPattern() << ":" << potential_pattern.GetPattern() << ":" << potential_pattern.GetLength() << std::endl;
								found = true;
								total_pattern_lengths += potential_pattern.GetLength();
								break;
							}
						}
					}
				}
			}
		}

		for (int i = 0; i < 6 && !found; ++i)
		{
			for (int j = 0; j < 6 && !found; ++j)
			{
				for (int k = 0; k < 6 && !found; ++k)
				{
					for (int l = 0; l < 6 && !found; ++l)
					{
						for (int m = 0; m < 6 && !found; ++m)
						{
							for(int n = 0; n < 6 && !found; ++n)
							{
								Pattern potential_pattern({ g_colors[i], g_colors[j], g_colors[k], g_colors[l], g_colors[m], g_colors[n] });
								Pattern output_pattern;
								Printer::PrintPatttern(potential_pattern, pattern.GetLength(), output_pattern);
								if (output_pattern == pattern)
								{
									std::cout << pattern.GetPattern() << ":" << potential_pattern.GetPattern() << ":" << potential_pattern.GetLength() << std::endl;
									found = true;
									total_pattern_lengths += potential_pattern.GetLength();
									break;
								}
							}
						}
					}
				}
			}
		}

		for (int i = 0; i < 6 && !found; ++i)
		{
			for (int j = 0; j < 6 && !found; ++j)
			{
				for (int k = 0; k < 6 && !found; ++k)
				{
					for (int l = 0; l < 6 && !found; ++l)
					{
						for (int m = 0; m < 6 && !found; ++m)
						{
							for (int n = 0; n < 6 && !found; ++n)
							{
								for (int o = 0; o < 6 && !found; ++o)
								{
									Pattern potential_pattern({ g_colors[i], g_colors[j], g_colors[k], g_colors[l], g_colors[m], g_colors[n], g_colors[o] });
									Pattern output_pattern;
									Printer::PrintPatttern(potential_pattern, pattern.GetLength(), output_pattern);
									if (output_pattern == pattern)
									{
										std::cout << pattern.GetPattern() << ":" << potential_pattern.GetPattern() << ":" << potential_pattern.GetLength() << std::endl;
										found = true;
										total_pattern_lengths += potential_pattern.GetLength();
										break;
									}
								}
							}
						}
					}
				}
			}
		}

		for (int i = 0; i < 6 && !found; ++i)
		{
			for (int j = 0; j < 6 && !found; ++j)
			{
				for (int k = 0; k < 6 && !found; ++k)
				{
					for (int l = 0; l < 6 && !found; ++l)
					{
						for (int m = 0; m < 6 && !found; ++m)
						{
							for (int n = 0; n < 6 && !found; ++n)
							{
								for (int o = 0; o < 6 && !found; ++o)
								{
									for (int p = 0; p < 6 && !found; ++p)
									{
										Pattern potential_pattern({ g_colors[i], g_colors[j], g_colors[k], g_colors[l], g_colors[m], g_colors[n], g_colors[o], g_colors[p] });
										Pattern output_pattern;
										Printer::PrintPatttern(potential_pattern, pattern.GetLength(), output_pattern);
										if (output_pattern == pattern)
										{
											std::cout << pattern.GetPattern() << ":" << potential_pattern.GetPattern() << ":" << potential_pattern.GetLength() << std::endl;
											found = true;
											total_pattern_lengths += potential_pattern.GetLength();
											break;
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
	
	std::cout << "Total pattern lengths: " << total_pattern_lengths << std::endl;
}
