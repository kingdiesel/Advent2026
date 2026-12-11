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

struct Point
{
	int x = 0;
	int y = 0;

	Point operator+(const Point& other) const
	{
		return Point{ x + other.x, y + other.y };
	}

	Point operator-(const Point& other) const
	{
		return Point{ x - other.x, y - other.y };
	}

	Point operator/(int divisor) const
	{
		return Point{ x / divisor, y / divisor };
	}

	friend std::ostream& operator<<(std::ostream& os, const Point& p)
	{
		os << p.x << ", " << p.y;
		return os;
	}
};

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

	void SetPosition(const Point& point)
	{
		m_position = point;
		m_position_initialized = true;
	}

	bool IsInitialized() const
	{
		return m_position_initialized;
	}

	Point& GetPosition()
	{
		return m_position;
	}

	friend std::ostream& operator<<(std::ostream& os, const Node& node)
	{
		os << node.m_id << ":" << node.m_position << std::endl;
		return os;
	}
private:
	int m_id;
	Point m_position;
	bool m_position_initialized = false;
	std::vector<Node*> m_connections;
};

class Graph
{
public:
	void SetNodePosition(int node_id, const Point& position)
	{
		Node* node = FindOrAddNode(node_id);
		node->SetPosition(position);
	}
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

	Node* FindNode(int node_id)
	{
		assert(m_id_map.contains(node_id));
		return m_id_map.at(node_id);
	}

	bool VerifyAllNodesInitialized() const
	{
		bool all_initialized = true;
		for (const auto& [id, node] : m_id_map)
		{
			if (!node->IsInitialized())
			{
				std::cerr << "Node " << id << " has no grid position." << std::endl;
				all_initialized = false;
			}
		}
		return all_initialized;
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

	const int origin_id = 95;
	const int opposite_id = 1081;
	const int side_a_id = 190;
	const int side_b_id = 591;

	graph.SetNodePosition(origin_id, { 0,0 });

	std::vector<int> a = graph.FindShortestPath(origin_id, opposite_id);
	std::vector<int> b = graph.FindShortestPath(origin_id, side_a_id);
	std::vector<int> c = graph.FindShortestPath(origin_id, side_b_id);

	//     190 -------- 95
	//     |            |
	//     1081 ------ 591
	std::cout << a.size() - 1 << std::endl; // 80
	std::cout << b.size() - 1 << std::endl; // 40
	std::cout << c.size() - 1 << std::endl; // 40

	std::vector<int> d = graph.FindShortestPath(side_a_id, opposite_id);
	std::vector<int> e = graph.FindShortestPath(side_b_id, opposite_id);

	Node* origin_node = graph.FindNode(origin_id);
	for (int i = 0; i < b.size(); ++i)
	{
		Node* node = graph.FindNode(b[i]);
		if (!node->IsInitialized())
		{
			node->SetPosition(origin_node->GetPosition() + Point{ 0, i });
		}
	}

	for (int i = 0; i < c.size(); ++i)
	{
		Node* node = graph.FindNode(c[i]);
		if (!node->IsInitialized())
		{
			node->SetPosition(origin_node->GetPosition() + Point{ i, 0 });
		}
	}

	origin_node = graph.FindNode(side_a_id);
	for (int i = 0; i < d.size(); ++i)
	{
		Node* node = graph.FindNode(d[i]);
		if (!node->IsInitialized())
		{
			node->SetPosition(origin_node->GetPosition() + Point{ i, 0 });
		}
	}

	origin_node = graph.FindNode(side_b_id);
	for (int i = 0; i < e.size(); ++i)
	{
		Node* node = graph.FindNode(e[i]);
		if (!node->IsInitialized())
		{
			node->SetPosition(origin_node->GetPosition() + Point{ 0, i });
		}
	}

	assert(b.size() == e.size());
	assert(c.size() == d.size());

	// For each matching point on opposite sides, find the path across the grid
	// and assign its coordinates.
	for (int i = 0; i < b.size(); ++i)
	{
		std::vector<int> path = graph.FindShortestPath(b[i], e[i]);
		origin_node = graph.FindNode(b[i]);
		for (int j = 0; j < path.size(); ++j)
		{
			Node* node = graph.FindNode(path[j]);
			if (!node->IsInitialized())
			{
				node->SetPosition(origin_node->GetPosition() + Point{ j, 0 });
			}
		}
	}

	for (int i = 0; i < c.size(); ++i)
	{
		std::vector<int> path = graph.FindShortestPath(c[i], d[i]);
		origin_node = graph.FindNode(c[i]);
		for (int j = 0; j < path.size(); ++j)
		{
			Node* node = graph.FindNode(path[j]);
			if (!node->IsInitialized())
			{
				node->SetPosition(origin_node->GetPosition() + Point{ 0, j });
			}
		}
	}

	assert(graph.VerifyAllNodesInitialized());
	for (int node_id : { 1, 2, 3, 2026 })
	{
		std::cout << node_id << ": " << graph.FindNode(node_id)->GetPosition() << std::endl;
	}

	/*
		1: 13, 36 => 47, 30
		2: 31, 7 => 29, 59
		3: 4, 31 => 56, 35
		2026: 26, 16

		The light with ID 1 goes at coordinates 47,30.
		The light with ID 2 goes at coordinates 29,59.
		The light with ID 3 goes at coordinates 56,35.
	*/

	std::cout << "light 1 to light 2 = " << graph.FindNode(2)->GetPosition() - graph.FindNode(1)->GetPosition() << std::endl;
	std::cout << "light 1 to light 2 (real) = " << Point{ 29,59 } - Point{ 47,30 } << std::endl;

	/*
		light 1 to light 2 = 18, -29
		light 1 to light 2 (real) = -18, 29
		1: -13, -36 => 47, 30
		2: -31, -7 => 29, 59
		3: -4, -31 => 56, 35
	*/

	// flip sign, add {60,66}
	auto transform = [](const Point& point)
	{
		Point p{-point.x, -point.y};
		p = p + Point{60, 66};
		return p;
	};

	for (int node_id : { 1, 2, 3, 2026 })
	{
		Point transformed_position = transform(graph.FindNode(node_id)->GetPosition());
		std::cout << node_id << " transformed: " << transformed_position << std::endl;
	}
}

void Part1(const Graph& graph)
{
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

	const auto mid_index = b.size() / 2;
	const int mid_id_one = b[mid_index];
	const int mid_id_two = e[mid_index];

	std::vector<int> g = graph.FindShortestPath(mid_id_one, mid_id_two);
	const auto center_mid_index = g.size() / 2;
	std::cout << "middle = " << g[center_mid_index] << std::endl;
}
