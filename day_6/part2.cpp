#include <iostream>
#include <fstream>
#include <format>
#include <map>
#include <set>
#include <queue>
#include <algorithm>
#include <iterator>
#include <ranges>

#include "../utils.cpp"

void addEdge(std::map<int, std::set<int>> &edges, const std::string &in) {

	int primeNode{-1};

	aoc::for_all_substrings(in, "-", [&](std::string &&str){
		if (primeNode == -1) {
			primeNode = atoi(str.c_str());
		} else {
			aoc::for_all_numbers<int>(str, [&](int node, int, int){
				edges[primeNode].insert(node);
				edges[node].insert(primeNode);
			});
		}
	});
}

std::set<int> findNodesWithEdges(const std::map<int, std::set<int>> &edges, int i) {

	std::set<int> lowestNodes;

	for (const std::pair<int, std::set<int>> &node : edges) {
		if (node.second.size() == i) {
			lowestNodes.insert(node.first);
		}
	}

	return lowestNodes;
}

std::vector<std::vector<int>> createMap(const std::map<int, std::set<int>> &edges) {

	std::set<int> conners = findNodesWithEdges(edges, 2);
	std::set<int> edgeNodes = findNodesWithEdges(edges, 3);

	std::set<int> visited;

	// Create first row (function needed)
	int c = *conners.begin();
	std::vector<int> row;
	row.push_back(c);
	visited.insert(c);
	c = *edges.at(c).begin();
	row.push_back(c);
	visited.insert(c);

	while (!conners.contains(c)) {
		for (int next : edges.at(c)) {
			// This suld be a function
			if ((!edgeNodes.contains(next) && !conners.contains(next)) || visited.contains(next)) {
				continue;
			}
			c = next;
			break;
		}
		row.push_back(c);
		visited.insert(c);
	}

	// Have firt row here
	std::vector<std::vector<int>> grid;
	grid.push_back(row);

	for (int i{0}; i < row.size(); ++i) { // square

		std::vector<int> newRow;
		for (int j{0}; j < row.size(); ++j) { // square
			// Get the lates added row and get the j elemet of ot
			for (int n : edges.at(grid.at(grid.size()-1).at(j))) {
				// Shuld only find 1 node to visit here
				if (!visited.contains(n)) {
					visited.insert(n);
					newRow.push_back(n);
				}
			}
		}
		if(newRow.size() != 0) {
			// Figure out this edge case
			grid.push_back(std::move(newRow));
		}

	}

	return grid;
}

std::pair<int, int> find(const std::vector<std::vector<int>> &grid, int goal) {
	for (int i{0}; i < grid.size(); ++i) {
		for (int j{0}; j < grid.size(); ++j) {
			if (grid.at(i).at(j) == goal) {
				return {i, j};
			}
		}
	}

	throw std::runtime_error(std::format("Value {} not in grid", goal));
}

int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;
	std::map<int, std::set<int>> edges;

	std::cout << argv[1] << std::endl;
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			addEdge(edges, line);
		}
		file_in.close();
	}

	int goal;
	std::map<int, std::pair<int, int>> known;
	if (std::string(argv[1]) == "example.txt") {
		goal = 7;
		known = {{1, {11, 20}}, {2, {10, 22}}, {3, {12, 20}}};
	} else {
		goal = 2026;
		known = {{1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}};
	}

	std::vector<std::vector<int>> grid = createMap(edges);

	std::pair<int, int> res;
	res = find(grid, 1);
	std::cout << res.first << "," << res.second << std::endl;
	res = find(grid, 2);
	std::cout << res.first << "," << res.second << std::endl;
	res = find(grid, 3);
	std::cout << res.first << "," << res.second << std::endl;
	res = find(grid, goal);
	std::cout << res.first << "," << res.second << std::endl;

	// Can solve with pen an paper from here

	return 0;
}
