#include <iostream>
#include <fstream>
#include <format>
#include <algorithm>
#include <map>
#include <set>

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

aoc::ull process(aoc::grid &&grid) {

	bool changes{false};

	do {
		changes = false;
		for (int y{0}; y < grid.higth(); ++y) {
			for (int x{0}; x < grid.with(); ++x) {

				if (grid.at(x, y) != '.') {
					continue;
				}

				std::set<char> c = checkConnections(grid, x, y);
				if (c.size() == 1) {
					changes = true;
					grid.set(x, y, *c.begin());
				}

			}
		}
	} while(changes);

	return calculateCost(grid);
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

	std::cout << " -> Part1: " << process(std::move(grid)) << std::endl;

	return 0;
}
