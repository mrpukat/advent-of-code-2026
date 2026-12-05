#include <iostream>
#include <fstream>
#include <format>
#include <set>

bool checkstring(const std::string &in, int start, int l) {

	std::set<char> letters;
	for (int i{start}; i < in.length(); i += l) {
		letters.insert(in.at(i));
	}

	return letters.size() < 3;
}

int process(const std::string &in) {

	// 1. For all lenths 1:N
	// 2. get all n:th chars
	// 3. if more than 2 uniqe chars goto 1
	// 4. else return solution

	// Setp 1
	for (int i{1}; i < in.length(); ++i) {
		// setp 2
		bool solution{true};
		for (int j{0}; j < i; ++j) {
			// Step 3
			if (!checkstring(in, j, i)) {
				// Not a solution
				solution = false;
				break;
			}
		}
		if (solution) {
			return i;
		}
	}

	throw std::runtime_error("No valid solution found");
}

int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;

	std::string total;

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			total += line;
		}
		file_in.close();
	}

	std::cout << " -> Part2: " << process(total) << std::endl;

	return 0;
}
