#include <iostream>
#include <fstream>
#include <format>
#include <algorithm>
#include <queue>
#include <set>

#include "../utils.cpp"
#include "../grid.cpp"

bool handelIf(std::string &in, aoc::ll acc) {


	int n = in.find(" if ");
	std::string ifString = in.substr(n);
	bool lessThan = in.find_first_of('<') != std::string::npos;
	bool result{false};
	aoc::for_all_numbers<aoc::ll>(ifString, [&acc, &result, lessThan](aoc::ll nr, int, int){
		if(lessThan && acc < nr) {
			result = true;
		} else if (!lessThan && acc > nr) {
			result = true;
		}
	});

	in = in.substr(0,n);
	return result;
}

aoc::ull updateACC(std::string &in, aoc::ll acc) {

	bool addition = in.find_first_of('+') != std::string::npos;

	aoc::for_all_numbers<aoc::ll>(in, [&acc, addition](aoc::ll nr, int, int){
		if (addition) {
			acc += nr;
		} else {
			acc = nr - acc;
		}

	});


	return acc;
}

aoc::ull process(std::string &in, aoc::ll acc) {

	in = in.substr(6);

	if (!in.contains("if") || handelIf(in, acc)) {
		acc = updateACC(in, acc);
	}

	return acc;
}


int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;
	
	aoc::ll acc{2026};

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			acc = process(line, acc);
		}
		file_in.close();
	}

	std::cout << " -> Part1: " << acc << std::endl;

	return 0;
}
