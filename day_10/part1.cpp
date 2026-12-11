#include <iostream>
#include <fstream>
#include <format>
#include <algorithm>
#include <queue>
#include <set>

#include "../utils.cpp"
#include "../grid.cpp"


aoc::ull BFS(aoc::grid grid, int sx, int sy) {

	std::queue<std::pair<aoc::ull,std::pair<int, int>>> step;
	step.push({0, {sx, sy}});

	while(!step.empty()) {
		std::pair<aoc::ull,std::pair<int, int>> next = step.front();
		step.pop();

		int x = next.second.first;
		int y = next.second.second;

		grid.set(x, y, 'V');

		bool foundShelter{false};
		grid.for_node_neighbour(x, y, false, 'S', [&foundShelter](int, int){
			foundShelter = true;
		});

		if (foundShelter) {
			return next.first+1;
		}

		grid.for_node_neighbour(x, y, false, '.', [&step, &next](int nx, int ny){
			step.push({next.first+1, {nx, ny}});
		});
	}

	throw std::runtime_error("No path found");
}


aoc::ull process(aoc::grid &&grid) {

	aoc::ull res{0};
	grid.find('@', [&](int x, int y){
		res += BFS(grid, x, y);
	});

	return res;
}


int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;
	
	aoc::grid grid;
	aoc::ull res{1};

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			if (line.empty()) {
				res *= process(std::move(grid));
				grid = {};
			} else {
				grid.append_line(line);
			}
		}
		file_in.close();
	}

	std::cout << " -> Part1: " << res << std::endl;

	return 0;
}
