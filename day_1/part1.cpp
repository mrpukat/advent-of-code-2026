#include <iostream>
#include <fstream>
#include <algorithm>
#include <map>
#include <vector>
#include <ranges>
#include <format>

int process(std::map<int, int> &&counter) {

	std::vector<std::pair<int, int>> result;
	std::ranges::move(counter, std::back_inserter(result));
	std::ranges::sort(result, [](const auto &a, const auto &b){return a.second > b.second;});

	return result.at(0).first * result.at(1).first * result.at(2).first;
}


int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;

	std::map<int, int> counter;

	std::cout << "Reading input from: " << argv[1] << std::endl;
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			counter[atoi(line.c_str())]++;
		}
		file_in.close();
	}

	std::cout << "Part1: " << process(std::move(counter)) << std::endl;

	return 0;
}
