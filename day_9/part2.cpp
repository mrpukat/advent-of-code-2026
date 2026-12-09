#include <iostream>
#include <fstream>
#include <format>
#include <algorithm>
#include <map>
#include <set>
#include <queue>

#include "../utils.cpp"
#include "../grid.cpp"

std::set<char> checkConnections(const aoc::grid &grid, int x, int y) {

	std::set<char> validConenctions = {'|', '-', 'F', '7', 'L', 'J'};

	// Above
	if (!grid.inside(x, y-1) || grid.at(x, y-1) == '#' || grid.at(x, y-1) == 'J' || grid.at(x, y-1) == 'L' || grid.at(x, y-1) == '-') {
		validConenctions.erase('|');
		validConenctions.erase('L');
		validConenctions.erase('J');
	} else if (grid.at(x, y-1) != '.') {
		validConenctions.erase('-');
		validConenctions.erase('F');
		validConenctions.erase('7');
	}

	// Rigth
	if (!grid.inside(x+1, y) || grid.at(x+1, y) == '#' || grid.at(x+1, y) == 'F' || grid.at(x+1, y) == 'L' || grid.at(x+1, y) == '|') {
		validConenctions.erase('L');
		validConenctions.erase('F');
		validConenctions.erase('-');
	} else if (grid.at(x+1, y) != '.') {
		validConenctions.erase('|');
		validConenctions.erase('7');
		validConenctions.erase('J');
	}

	// Bellow
	if (!grid.inside(x, y+1) || grid.at(x, y+1) == '#' || grid.at(x, y+1) == 'F' || grid.at(x, y+1) == '7' || grid.at(x, y+1) == '-') {
		validConenctions.erase('|');
		validConenctions.erase('7');
		validConenctions.erase('F');
	} else if (grid.at(x, y+1) != '.') {
		validConenctions.erase('-');
		validConenctions.erase('J');
		validConenctions.erase('L');
	}

	// Left
	if (!grid.inside(x-1, y) || grid.at(x-1, y) == '#' || grid.at(x-1, y) == '7' || grid.at(x-1, y) == 'J' || grid.at(x-1, y) == '|') {
		validConenctions.erase('-');
		validConenctions.erase('7');
		validConenctions.erase('J');
	} else if (grid.at(x-1, y) != '.') {
		validConenctions.erase('|');
		validConenctions.erase('L');
		validConenctions.erase('F');
	}


	return validConenctions;
}

const std::map<char, int> nodeCost = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};

aoc::ull calculateCost(const aoc::grid &grid) {

	aoc::ull sum{0};

	for (int y{0}; y < grid.higth(); ++y) {
		for (int x{0}; x < grid.with(); ++x) {
	
			char c = grid.at(x, y);
			if (nodeCost.contains(c)) {
				sum += (1 + y + x*1000)*nodeCost.at(c);
			}
	
		}
	}

	return sum;
}

std::set<std::pair<int,int>> fillGrid(aoc::grid &grid) {

	std::set<std::pair<int,int>> changed;

	int n;
	do {
		n = changed.size();

		for (int y{0}; y < grid.higth(); ++y) {
			for (int x{0}; x < grid.with(); ++x) {

				if (grid.at(x, y) != '.') {
					continue;
				}

				std::set<char> c = checkConnections(grid, x, y);
				if (c.size() == 1) {
					grid.set(x, y, *c.begin());
					changed.insert({x, y});
				}

			}
		}
	} while(n != changed.size());

	return changed;
}

int detectLoopAt(const aoc::grid &grid, int x, int y) {

	std::set<std::pair<int, int>> visit;

	std::queue<std::pair<int, int>> queue;
	queue.push({x, y});

	while(!queue.empty()) {

		std::pair<int, int> pos = queue.front();
		queue.pop();

		visit.insert(pos);

		if (grid.at(pos.first, pos.second) == '.') {
			// Not a loop
			return -1;
		}

		std::pair<int, int> walk;
		if (grid.at(pos.first, pos.second) == '-' ||
			grid.at(pos.first, pos.second) == 'J' ||
			grid.at(pos.first, pos.second) == '7') {
			walk = {pos.first-1, pos.second};
			if (!visit.contains(walk)) {
				queue.push(walk);
			}
		}
		if (grid.at(pos.first, pos.second) == '-' ||
			grid.at(pos.first, pos.second) == 'L' ||
			grid.at(pos.first, pos.second) == 'F') {
			walk = {pos.first+1, pos.second};
			if (!visit.contains(walk)) {
				queue.push(walk);
			}
		}
		if (grid.at(pos.first, pos.second) == '|' ||
			grid.at(pos.first, pos.second) == 'L' ||
			grid.at(pos.first, pos.second) == 'J') {
			walk = {pos.first, pos.second-1};
			if (!visit.contains(walk)) {
				queue.push(walk);
			}
		}
		if (grid.at(pos.first, pos.second) == '|' ||
			grid.at(pos.first, pos.second) == '7' ||
			grid.at(pos.first, pos.second) == 'F') {
			walk = {pos.first, pos.second+1};
			if (!visit.contains(walk)) {
				queue.push(walk);
			}
		}
	}

	return visit.size();
}


std::optional<aoc::grid> solve(aoc::grid grid, const int pathSize) {

	// Setp 1 Chose 1 valid placement (Note if pos is not found then this is a bug)
	std::pair<int, int> pos{-1, -1};
	grid.find_first('.', [&pos](int x, int y){
		pos = {x, y};
	});
	
	std::set<char> c = checkConnections(grid, pos.first, pos.second);

	for (auto it = c.begin(); it != c.end(); ++it) {
		// Setp 2 place forced
		aoc::grid newGrid = grid;
		newGrid.set(pos.first, pos.second, *it);
		std::set<std::pair<int,int>> filledPos = fillGrid(newGrid);
		filledPos.insert(pos);

		// Setp 3 check if placment from 2 closed a loocal loop
		// - If yes -> check loop size
		//		- if Fullt -> Solved 
		//		- If local revert change (invalid path)
		bool validChange{true};
		for (std::pair<int,int> pos : filledPos) {
			int size = detectLoopAt(newGrid, pos.first, pos.second);
			if (size == pathSize) {
				return newGrid; // full loop
			} else if (size != -1) {
				validChange = false;
				break; // Local loop invalid change
			}
		}
		// - If no goto step 1
		if (validChange) {
			std::optional<aoc::grid> res = solve(newGrid, pathSize);
			if (res.has_value()) {
				return res;
			}
		}
	}

	return std::nullopt;
}


aoc::ull process(aoc::grid &&grid) {

	int pathSize{grid.with()*grid.higth()};
	grid.find('#', [&pathSize](int, int) {
		--pathSize;
	});

	fillGrid(grid);
	std::optional<aoc::grid> solvedGrid = solve(grid, pathSize);
	return calculateCost(solvedGrid.value());
}


int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;
	
	aoc::grid grid;

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			grid.append_line(line);
		}
		file_in.close();
	}

	std::cout << " -> Part2: " << process(std::move(grid)) << std::endl;

	return 0;
}
