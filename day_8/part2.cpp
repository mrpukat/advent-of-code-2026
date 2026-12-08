#include <iostream>
#include <fstream>
#include <format>
#include <algorithm>
#include <cmath>

#include "../utils.cpp"


std::string getSeed(const std::string &in) {
	return in.substr(6);
}

int getStart(const std::string &in) {
	return atoi(in.substr(16).c_str());
}

int getLength(const std::string &in) {
	return atoi(in.substr(17).c_str());
}


aoc::ull getIndex(const aoc::ull seedSize, aoc::ull pos) {

	if (seedSize >= pos) {
		return pos -1;
	}

	long double thing = (sqrt (1.0 + (8.0 * (pos - seedSize))) - 1.0) / 2.0;
	aoc::ull N = std::ceil(thing);
	aoc::ull NSize = seedSize + (((N+1)*N)/2);
	aoc::ull newPos = NSize - pos + N;
	return getIndex(seedSize, newPos);
	
}


std::string process(std::string seed, aoc::ull start, aoc::ull length) {

	std::string passowed{""};

	for (int i{0}; i < length; ++i) {
		passowed += seed.at(getIndex(seed.length(), start + i));
	}

	return passowed;

}


int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;
	std::string seed;
	aoc::ull start, length;

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			if (line.contains("Seed")) {
				seed = getSeed(line);
			} else if (line.contains("start")) {
				start = getStart(line) + 100000000000000;
			} else {
				length = getLength(line);
			}
		}
		file_in.close();
	}

	std::cout << " -> Part2: " << process(seed, start, length) << std::endl;

	return 0;
}
