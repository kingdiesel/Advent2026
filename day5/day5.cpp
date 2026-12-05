// https://adventofcode.com/2026/day/5

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <format>
#define SAMPLE_INPUT 1

class Button
{
public:
	virtual void PressButton(const std::string& input, std::string& display) = 0;
};

/*
	[A]: When pressed, appends A to the displayed value. (If the displayed value was 0, it is replaced with A instead.) 
	So, if the screen currently shows 0, pushing [3] once would change the value to 3, 
	and pushing it a second time would change the value to 33.
*/
class AppendButton : public Button
{
public:
	void PressButton(const std::string& input, std::string& display) override
	{
		// extract payload
		int value = std::stoi(input.substr(1, input.length() - 2));
		if (display.length() == 1 && display[0] == '0')
		{
			display = std::to_string(value);
		}
		else
		{
			display += std::to_string(value);
		}
	}
};
/*
	[*A]: When pressed, multiplies the displayed value by A. If the screen currently shows 0, 
	pushing [*11] once would leave the value as 0; if the screen currently shows 123, 
	pushing [*11] would change the value to 1353.
*/
class MultiplyButton : public Button
{
public:
	void PressButton(const std::string& input, std::string& display) override
	{
		// extract payload
		int value = std::stoi(input.substr(2, input.length() - 2));

		int current_value = std::stoi(display);
		current_value *= value;
		display = std::to_string(current_value);
	}
};

/*
	[/A]: When pressed, divides the displayed value by A, rounded down. If the screen currently shows 118, 
	pushing [/7] would change the value to 16; pushing [/7] again would change the value to 2.
*/
class DivideButton : public Button
{
public:
	void PressButton(const std::string& input, std::string& display) override
	{
		// extract payload
		int value = std::stoi(input.substr(2, input.length() - 2));
		int current_value = std::stoi(display);
		current_value /= value;
		display = std::to_string(current_value);
	}
};

/*
	[A->B]: When pressed, replaces all instances of A in the displayed value with B. 
	If the screen currently shows 101, pushing [1->8] would change the value to 808. 
	If the screen currently shows 0, pushing [0->8] would change the value to 8.
*/
class ReplaceButton : public Button
{
public:
	void PressButton(const std::string& input, std::string& display) override
	{
		// extract payload
		int source = std::stoi(input.substr(1, input.length() - 4));
		int target = std::stoi(input.substr(4, input.length() - 1));

		std::string source_str = std::to_string(source);
		std::string target_str = std::to_string(target);

		std::replace(display.begin(), display.end(), source_str[0], target_str[0]);
	}
};

/*
	[oct]: When pressed, replaces the displayed value with the digits of its octal representation. 
	If the screen currently shows 123, pushing [oct] would change the value to 173; 
	pushing [oct] a second time would change the value to 255.
*/
class OctButton : public Button
{
public:
	void PressButton(const std::string& input, std::string& display) override
	{
		int current_value = std::stoi(display);
		display = std::format("{:o}", current_value);
	}
};

/*
	[bksp]: When pressed, removes the rightmost digit of the displayed value. 
	(If the displayed value only had one digit, the value becomes 0 instead.) 
	If the screen currently shows 26, pushing [bksp] would change the value to 2; pushing [bksp] a second 
	time would change the value to 0, and pushing [bksp] again would leave the value as 0.
*/
class BackSpaceButton : public Button
{
public:
	void PressButton(const std::string& input, std::string& display) override
	{
		if (display.length() == 1)
		{
			display = "0";
		}
		else
		{
			display.pop_back();
		}
	}
};

class Microwave
{
private:
	std::string m_display;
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

	// read raw input
	std::stringstream buffer;
	buffer << input_file.rdbuf();
	std::string button_input = buffer.str();

	// split by spaces
	std::vector<std::string> button_strings;
	std::istringstream iss(button_input);
	std::string temp;
	while (iss >> temp)
	{
		button_strings.push_back(temp);
	}

	AppendButton append_button;
	std::string test_display = "0";
	append_button.PressButton("[9]", test_display);
	append_button.PressButton("[9]", test_display);

	MultiplyButton multiply_button;
	multiply_button.PressButton("[*2]", test_display);
	multiply_button.PressButton("[*2]", test_display);

	DivideButton divide_button;
	test_display = "118";
	divide_button.PressButton("[/7]", test_display);
	divide_button.PressButton("[/7]", test_display);

	ReplaceButton replace_button;
	test_display = "101";
	replace_button.PressButton("[1->8]", test_display);

	OctButton oct_button;
	test_display = "123";
	oct_button.PressButton("[oct]", test_display);
	oct_button.PressButton("[oct]", test_display);

	BackSpaceButton backspace_button;
	test_display = "26";
	backspace_button.PressButton("[bksp]", test_display);
	backspace_button.PressButton("[bksp]", test_display);
	backspace_button.PressButton("[bksp]", test_display);
}
