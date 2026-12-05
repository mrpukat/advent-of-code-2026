#include <iostream>
#include <fstream>
#include <format>
#include <map>

#include "../grid.cpp"

bool checkSquare(const aoc::grid &forest, int x, int y, int l) {
	return forest.at(x, y) == '#' && forest.at(x + l, y) == '#' && forest.at(x, y + l) == '#' && forest.at(x + l, y + l) == '#';
}

int checkAllSquare(const aoc::grid &forest, int x, int y) {
	int count{0};
	for(int l{1}; l + x < forest.with() && l + y < forest.higth(); ++l) {
		if(checkSquare(forest, x, y, l)) {
			++count;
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
