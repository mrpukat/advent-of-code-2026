#include <iostream>
#include <fstream>
#include <format>
#include <map>
#include <algorithm>

constexpr std::string order{"roygbv"};
constexpr std::string sortOrder{"rvbgyo"};

int getDistance(int a, int b) {
	if (a < b) {
		return b - a;
	}
	else {
		return order.length() + (b - a);
	}
}

int process(std::string &&in) {

	std::ranges::sort(in, [](char a, char b){
		return sortOrder.find(a) < sortOrder.find(b);
	});

	int distance{0};
	int current = 0;
	for(char c : in) {
		int newPos = order.find(c);
		distance += getDistance(current, newPos);
		current = newPos;
	}

	return distance; 
}


int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			break;
		}
		file_in.close();
	}

	std::cout << " -> Part2: " << process(std::move(line)) << std::endl;

	return 0;
}
