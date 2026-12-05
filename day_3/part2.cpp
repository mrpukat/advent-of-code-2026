#include <iostream>
#include <fstream>
#include <format>
#include <map>

#include "../grid.cpp"

bool checkSquare(const aoc::grid &forest, int x, int y, int l, int r) {
	// 4 corners (check inside)
	// Top left + 0
	// Top rigth: x + l, y + r
	// Bottom left: x - r, y + l
	// Bottom rigth: x + l - r, y + r + l

	if(!forest.inside(x-r, y+l) || !forest.inside(x + l - r, y + r + l)) {
		return false;
	}

	//std::cout << forest.with() << " " << forest.higth() << std::endl;
	//std::cout << x << " " << y << " " << r << " " << l << std::endl;

	return forest.at(x, y) == '#' && forest.at(x + l, y + r) == '#' && forest.at(x-r, y+l) == '#' && forest.at(x + l - r, y + r + l) == '#';
}

int checkAllSquare(const aoc::grid &forest, int x, int y) {
	int count{0};

	// How many setps in X
	for(int l{1}; l + x < forest.with(); ++l) {
		// How many steps in Y?
		for(int r{0}; r + y < forest.higth(); ++r) {
			// TODO: chck inside
			if(checkSquare(forest, x, y, l, r)) {
				++count;
			}
		}
	}
	return count;
}

int process(const aoc::grid &forest) {

	int count{0};

	for(int y{0}; y < forest.higth(); ++y) {
		for(int x{0}; x < forest.with(); ++x) {
			count += checkAllSquare(forest, x, y);
		}
	}


	return count; 
}


int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;
	aoc::grid forest;

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			forest.append_line(line);
		}
		file_in.close();
	}

	std::cout << " -> Part1: " << process(forest) << std::endl;

	return 0;
}
