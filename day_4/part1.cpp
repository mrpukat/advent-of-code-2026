#include <iostream>
#include <fstream>
#include <algorithm>
#include <map>
#include <vector>
#include <ranges>
#include <format>
#include <queue>

bool isSame(const std::string &a, const std::string &b) {
	if (a.length() != b.length()) {
		throw std::runtime_error("Invaild lenth compare");
	}

	for (int i{0}; i < a.length(); ++i) {

		if (a.at(i) == '?' || b.at(i) == '?') {
			continue;
		}

		if (a.at(i) != b.at(i)) {
			return false;
		}
	}

	return true;
}

std::string repete(std::string_view str, int n) {

	std::string strN;

	for(int i{0}; i < n; ++i) {
		strN += str.at(i % str.length());
	}

	return strN;
}

constexpr std::string letters{"roygbv"};

int process(const std::string &in) {
	std::queue<std::pair<std::string, int>> branches;

	if (in.at(0) == '?') {
		for (char c : letters) {
			branches.push({std::string{c}, 1});
		}
	} else {
		branches.push({std::string{in.at(0)}, 1});
	}


	while(!branches.empty()) {

		// Get data
		std::pair<std::string, int> bransh = branches.front();
		branches.pop();

		// Test string
		if (isSame(repete(bransh.first, in.length()), in)) {
			return bransh.second;
		}

		// String can't be increased any longer
		if (bransh.second == in.length()) {
			continue;
		}


		// Increses/Queu string
		if (in.at(bransh.second) != '?') {
			branches.push({bransh.first + in.at(bransh.second), bransh.second+1});
		} else {
			for (char c : letters) {
				branches.push({bransh.first + c, bransh.second+1});
			}
		}
	}

	throw std::runtime_error("No solutions found");
}

int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;

	int res{0};

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			res += process(line);
		}
		file_in.close();
	}

	std::cout << " -> Part1: " << res << std::endl;

	return 0;
}
