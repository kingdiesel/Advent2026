// https://adventofcode.com/2026/day/5

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <format>
#include <assert.h>
#define SAMPLE_INPUT 0

class Button
{
public:
	virtual void PressButton(std::string& display) = 0;
	void SetDisplay(const std::string new_display, std::string& display)
	{
		if (new_display.length() <= 4)
		{
			display = new_display;
		}
	}
};

/*
	[A]: When pressed, appends A to the displayed value. (If the displayed value was 0, it is replaced with A instead.) 
	So, if the screen currently shows 0, pushing [3] once would change the value to 3, 
	and pushing it a second time would change the value to 33.
*/
class AppendButton : public Button
{
public:
	AppendButton(const std::string& input)
	{
		m_value = std::stoi(input.substr(1, input.length() - 2));
	}

	void PressButton(std::string& display) override
	{
		std::string out_display(display);
		if (display.length() == 1 && display[0] == '0')
		{
			out_display = std::to_string(m_value);
		}
		else
		{
			out_display += std::to_string(m_value);
		}
		SetDisplay(out_display, display);
	}

	int GetValue() const
	{
		return m_value;
	}
private:
	int m_value;
};
/*
	[*A]: When pressed, multiplies the displayed value by A. If the screen currently shows 0, 
	pushing [*11] once would leave the value as 0; if the screen currently shows 123, 
	pushing [*11] would change the value to 1353.
*/
class MultiplyButton : public Button
{
public:
	MultiplyButton(const std::string& input)
	{
		m_value = std::stoi(input.substr(2, input.length() - 2));
	}
	void PressButton(std::string& display) override
	{
		int current_value = std::stoi(display);
		current_value *= m_value;
		std::string out_display = std::to_string(current_value);
		SetDisplay(out_display, display);
	}
private:
	int m_value;
};

/*
	[/A]: When pressed, divides the displayed value by A, rounded down. If the screen currently shows 118, 
	pushing [/7] would change the value to 16; pushing [/7] again would change the value to 2.
*/
class DivideButton : public Button
{
public:
	DivideButton(const std::string& input)
	{
		m_value = std::stoi(input.substr(2, input.length() - 2));
	}
	void PressButton(std::string& display) override
	{
		int current_value = std::stoi(display);
		current_value /= m_value;
		std::string out_display = std::to_string(current_value);
		SetDisplay(out_display, display);
	}
private:
	int m_value;
};

/*
	[A->B]: When pressed, replaces all instances of A in the displayed value with B. 
	If the screen currently shows 101, pushing [1->8] would change the value to 808. 
	If the screen currently shows 0, pushing [0->8] would change the value to 8.
*/
class ReplaceButton : public Button
{
public:
	ReplaceButton(const std::string& input)
	{
		m_source = std::stoi(input.substr(1, input.length() - 4));
		m_target = std::stoi(input.substr(4, input.length() - 1));
	}

	void PressButton(std::string& display) override
	{
		std::string source_str = std::to_string(m_source);
		std::string target_str = std::to_string(m_target);

		std::string out_display(display);
		std::replace(out_display.begin(), out_display.end(), source_str[0], target_str[0]);
		SetDisplay(out_display, display);
	}
private:
	int m_source;
	int m_target;
};

/*
	[oct]: When pressed, replaces the displayed value with the digits of its octal representation. 
	If the screen currently shows 123, pushing [oct] would change the value to 173; 
	pushing [oct] a second time would change the value to 255.
*/
class OctButton : public Button
{
public:
	void PressButton(std::string& display) override
	{
		int current_value = std::stoi(display);
		std::string out_display = std::format("{:o}", current_value);
		SetDisplay(out_display, display);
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
	void PressButton(std::string& display) override
	{
		std::string out_display(display);
		if (display.length() == 1)
		{
			out_display = "0";
		}
		else
		{
			out_display.pop_back();
		}
		SetDisplay(out_display, display);
	}
};

class ButtonFactory
{
public:
	static Button* CreateButton(const std::string& input)
	{
		if (input[0] == '[' && input.back() == ']')
		{
			if (input.find("->") != std::string::npos)
			{
				return new ReplaceButton(input);
			}
			else if (input.find("*") != std::string::npos)
			{
				return new MultiplyButton(input);
			}
			else if (input.find("/") != std::string::npos)
			{
				return new DivideButton(input);
			}
			else if (input == "[oct]")
			{
				return new OctButton();
			}
			else if (input == "[bksp]")
			{
				return new BackSpaceButton();
			}
			else
			{
				return new AppendButton(input);
			}
		}
		assert(false);
		return nullptr;
	}
};

struct MicrowaveTreeNode
{
	std::string display = "0";
	std::vector<MicrowaveTreeNode*> children;
	Button* button = nullptr;

	bool IsRoot() const
	{
		return button == nullptr;
	}
};

class Microwave
{
public:
	Microwave()
	{

	}

	void AddButton(Button* button)
	{
		m_buttons.push_back(button);
	}

	void RecursiveCompute(int depth, std::string display)
	{
		if (depth == 3)
		{
			int computed_value = std::stoi(display);
			if (std::find(m_computed_numbers.begin(), m_computed_numbers.end(), computed_value) == m_computed_numbers.end())
			{
				m_computed_numbers.push_back(computed_value);
			}
			return;
		}
		for (int i = 0; i < m_buttons.size(); ++i)
		{
			std::string new_display = display;
			m_buttons[i]->PressButton(new_display);
			RecursiveCompute(depth + 1, new_display);
		}
	}

	void RecursiveCreateTree(const int max_depth, int depth, MicrowaveTreeNode* parent)
	{
		for(int i = 0; i < m_buttons.size(); ++i)
		{
			MicrowaveTreeNode* child = new MicrowaveTreeNode();
			child->button = m_buttons[i];
			child->display = parent->display;
			m_buttons[i]->PressButton(child->display);
			parent->children.push_back(child);
			int display_value = std::stoi(child->display);
			if (std::find(m_computed_numbers.begin(), m_computed_numbers.end(), display_value) == m_computed_numbers.end())
			{
				m_computed_numbers.push_back(display_value);
				if (depth < max_depth)
				{
					RecursiveCreateTree(max_depth, depth + 1, child);
				}
			}
		}
	}

	void Compute()
	{
		MicrowaveTreeNode* root = new MicrowaveTreeNode();
		RecursiveCreateTree(10000, 0, root);
	}

	int GetSum() const
	{
		int sum = 0;
		for (const int& num : m_computed_numbers)
		{
			sum += num;
		}
		return sum;
	}

private:
	std::string m_display;
	std::vector<Button*> m_buttons;
	std::vector<int> m_computed_numbers;
};

void RunTests();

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

	RunTests();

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

	Microwave microwave;
	for (const auto& button_str : button_strings)
	{
		Button* button = ButtonFactory::CreateButton(button_str);
		microwave.AddButton(button);
	}

	microwave.RecursiveCompute(0, "0");
	std::cout << "Sum: " << microwave.GetSum() << std::endl;

	Microwave microwave2;
	for (const auto& button_str : button_strings)
	{
		Button* button = ButtonFactory::CreateButton(button_str);
		microwave2.AddButton(button);
	}
	microwave2.Compute();
	std::cout << "Sum 2: " << microwave2.GetSum() << std::endl;
}

void RunTests()
{
	AppendButton append_button("[9]");
	std::string test_display = "0";
	append_button.PressButton(test_display);
	append_button.PressButton(test_display);
	assert(test_display == "99");

	MultiplyButton multiply_button("[*2]");
	multiply_button.PressButton(test_display);
	multiply_button.PressButton(test_display);
	assert(test_display == "396");

	DivideButton divide_button("[/7]");
	test_display = "118";
	divide_button.PressButton(test_display);
	divide_button.PressButton(test_display);
	assert(test_display == "2");

	ReplaceButton replace_button("[1->8]");
	test_display = "101";
	replace_button.PressButton(test_display);
	assert(test_display == "808");

	OctButton oct_button;
	test_display = "123";
	oct_button.PressButton(test_display);
	oct_button.PressButton(test_display);
	assert(test_display == "255");

	BackSpaceButton backspace_button;
	test_display = "26";
	backspace_button.PressButton(test_display);
	backspace_button.PressButton(test_display);
	backspace_button.PressButton(test_display);
	assert(test_display == "0");

	test_display = "4096";
	multiply_button.PressButton(test_display);
	multiply_button.PressButton(test_display);
	assert(test_display == "8192");
}
