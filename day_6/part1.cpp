#include <iostream>
#include <fstream>
#include <format>
#include <map>
#include <set>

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

std::set<int> findMinNodes(const std::map<int, std::set<int>> &edges) {

	int lowestEdges = INT_MAX;
	std::set<int> lowestNodes;

	for (const std::pair<int, std::set<int>> &node : edges) {
		if (node.second.size() < lowestEdges) {
			lowestEdges = node.second.size();
			lowestNodes = {node.first};
		} else if (node.second.size() == lowestEdges) {
			lowestNodes.insert(node.first);
		}
	}

	return lowestNodes;
}

void removeNode(std::map<int, std::set<int>> &edges, int node) {

	std::set<int> nodes = edges.at(node);
	edges.erase(node);

	for (int n : nodes) {
		edges.at(n).erase(node);
	}
}

int process(std::map<int, std::set<int>> &&edges) {

	while(edges.size() > 1) {
		std::set<int> removeEdges = findMinNodes(edges);
		for (int n : removeEdges) {
			removeNode(edges, n);
		}
	}

	if (edges.size() != 1) {
		std::runtime_error(std::format("This algo is not correct, nodes left {}", edges.size()));
	}
	int res;
	for (const std::pair<int, std::set<int>> e : edges) {
		res = e.first;
	} 

	return res;
}


int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;
	std::map<int, std::set<int>> edges;

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			addEdge(edges, line);
		}
		file_in.close();
	}

	std::cout << " -> Part1: " << process(std::move(edges)) << std::endl;

	return 0;
}
