// https://adventofcode.com/2026/day/6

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
#include <assert.h>
#define SAMPLE_INPUT 1

class Node
{
public:
	Node(int id) : m_id(id)
	{
	}

	void AddConnection(Node* connection)
	{
		assert(std::find(m_connections.begin(), m_connections.end(), connection) == m_connections.end());
		m_connections.push_back(connection);
	}

	int GetId() const
	{
		return m_id;
	}

	bool HasConnection(int id)
	{
		for (Node* node : m_connections)
		{
			if (node->GetId() == id)
			{
				return true;
			}
		}
		return false;
	}
private:
	int m_id;
	std::vector<Node*> m_connections;
};

class Graph
{
public:
	void AddNode(int node_id, const std::vector<int>& neighbor_ids)
	{
		Node* node = FindOrAddNode(node_id);
		for (int neighbor_id : neighbor_ids)
		{
			// neighbor already exists
			if (node->HasConnection(neighbor_id))
			{
				continue;
			}

			Node* neighbor_node = FindOrAddNode(neighbor_id);
			assert(!neighbor_node->HasConnection(node->GetId()));
			neighbor_node->AddConnection(node);
			node->AddConnection(neighbor_node);
			assert(neighbor_node->HasConnection(node->GetId()));
			assert(node->HasConnection(neighbor_node->GetId()));
		}
	}
private:
	Node* FindOrAddNode(int node_id)
	{
		Node* found_or_added_node = nullptr;
		auto map_node = m_id_map.find(node_id);
		if (map_node != m_id_map.end())
		{
			// node exists
			found_or_added_node = map_node->second;
		}
		else
		{
			// node is created
			found_or_added_node = new Node(node_id);
			m_id_map.insert({ node_id, found_or_added_node });
		}
		return found_or_added_node;
	}
	std::map<int, Node*> m_id_map;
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

	// init grid
	Graph graph;
	std::string line;
	while (std::getline(input_file, line))
	{
		std::vector<std::string> tokens;
		for (auto&& subrange : line | std::views::split('-'))
		{
			tokens.emplace_back(subrange.begin(), subrange.end());
		}

		int lhs_node_id = std::stoi(tokens[0]);
		std::vector<std::string> neighbor_strings;
		for (auto&& subrange : tokens[1] | std::views::split(','))
		{
			neighbor_strings.emplace_back(subrange.begin(), subrange.end());
		}
		
		std::vector<int> neighbor_ids;
		for (const std::string& neighbor_string : neighbor_strings)
		{
			int rhs_node_id = std::stoi(neighbor_string);
			neighbor_ids.push_back(rhs_node_id);
		}
		graph.AddNode(lhs_node_id, neighbor_ids);
	}
}
