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
#include <queue>
#include <assert.h>
#define SAMPLE_INPUT 0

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

	const std::vector<Node*>& GetConnections() const
	{
		return m_connections;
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

	void FindCornerNodes(std::vector<int>& corners) const
	{
		corners.clear();
		for (const auto& [id, node] : m_id_map)
		{
			if (node->GetConnections().size() == 2)
			{
				corners.push_back(id);
			}
		}
	}

	std::vector<int> FindShortestPath(int start_id, int goal_id) const
	{
		auto start_it = m_id_map.find(start_id);
		auto goal_it = m_id_map.find(goal_id);
		assert(start_it != m_id_map.end() && goal_it != m_id_map.end());
		
		std::queue<Node*> frontier;
		std::map<int, bool> visited;
		std::map<int, int> previous;

		// let's begin...
		frontier.push(start_it->second);
		visited[start_id] = true;

		while (!frontier.empty())
		{
			Node* current = frontier.front();
			frontier.pop();

			if (current->GetId() == goal_id)
			{
				break;
			}

			for (Node* neighbor : current->GetConnections())
			{
				int neighbor_id = neighbor->GetId();

				if (visited.contains(neighbor_id))
				{
					continue;
				}

				visited[neighbor_id] = true;
				previous[neighbor_id] = current->GetId();
				frontier.push(neighbor);
			}
		}

		if (!visited.contains(goal_id))
		{
			return {};
		}

		std::vector<int> path;
		for (int node_id = goal_id;; node_id = previous[node_id])
		{
			path.push_back(node_id);

			if (node_id == start_id)
			{
				break;
			}
		}

		std::reverse(path.begin(), path.end());
		return path;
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

	std::vector<int> corner_ids;
	graph.FindCornerNodes(corner_ids);

	std::vector<int> a = graph.FindShortestPath(corner_ids[0], corner_ids[1]);
	std::vector<int> b = graph.FindShortestPath(corner_ids[0], corner_ids[2]);
	std::vector<int> c = graph.FindShortestPath(corner_ids[0], corner_ids[3]);
	std::vector<int> d = graph.FindShortestPath(corner_ids[1], corner_ids[2]);
	std::vector<int> e = graph.FindShortestPath(corner_ids[1], corner_ids[3]);
	std::vector<int> f = graph.FindShortestPath(corner_ids[2], corner_ids[3]);

	std::cout << corner_ids[0] << " => " << corner_ids[1] << " : " << a.size() << std::endl;
	std::cout << corner_ids[0] << " => " << corner_ids[2] << " : " << b.size() << std::endl;
	std::cout << corner_ids[0] << " => " << corner_ids[3] << " : " << c.size() << std::endl;
	std::cout << corner_ids[1] << " => " << corner_ids[2] << " : " << d.size() << std::endl;
	std::cout << corner_ids[1] << " => " << corner_ids[3] << " : " << e.size() << std::endl;
	std::cout << corner_ids[2] << " => " << corner_ids[3] << " : " << f.size() << std::endl;

	const int mid_index = b.size() / 2;
	const int mid_id_one = b[mid_index];
	const int mid_id_two = e[mid_index];

	std::vector<int> g = graph.FindShortestPath(mid_id_one, mid_id_two);
	const int center_mid_index = g.size() / 2;
	std::cout << "middle = " << g[center_mid_index] << std::endl;
}
