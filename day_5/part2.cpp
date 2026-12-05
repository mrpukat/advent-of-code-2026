#include <iostream>
#include <fstream>
#include <algorithm>
#include <format>
#include <functional>
#include <vector>
#include <string>
#include <sstream>
#include <set>

#include "../utils.cpp"


void solve(const std::vector<std::function<aoc::ull(aoc::ull)>> &buttons, std::set<aoc::ull> &memory, aoc::ull value) {

	// Step 2 DFS with DP

	// Too long
	// Marked as visited
	if(value > 9999 || memory.contains(value)) {
		return;
	}

	// Mark visit
	memory.insert(value);

	// Take eavary path
	for (const auto& func : buttons) {
		solve(buttons, memory, func(value));
	}

}

aoc::ull bksp(aoc::ull value) {
	return value / 10;
}

aoc::ull oct(aoc::ull value) {
	std::stringstream ss;
	ss << std::oct << value;
	return atoi(ss.str().c_str());
}

std::function<aoc::ull(aoc::ull)> mult(int mul) {
	return [mul](aoc::ull v) -> aoc::ull{
		return v*mul;
	};
}

std::function<aoc::ull(aoc::ull)> divide(int div) {
	return [div](aoc::ull v) -> aoc::ull{
		return v/div;
	};
}

std::function<aoc::ull(aoc::ull)> replace(char from, char to) {
	return [from, to](aoc::ull v) -> aoc::ull{
		std::string res = std::to_string(v);
		std::ranges::replace(res, from, to);
		return atoi(res.c_str());
	};
}

std::function<aoc::ull(aoc::ull)> append(std::string app) {
	return [app](aoc::ull v) -> aoc::ull{
		if (v == 0) {
			return atoi(app.c_str());
		}

		std::string res = std::to_string(v) + app;
		return atoi(res.c_str());
	};
}

int process(const std::string &in) {

	std::vector<std::function<aoc::ull(aoc::ull)>> buttons;

	// Sep 1 decode altanatives
	aoc::for_all_substrings(in, " ", [&buttons](std::string &&button) {
		button.erase(0, 1);
		button.erase(button.length()-1, 1);

		if (button == "bksp") {
			buttons.push_back(bksp);
			return;
		}
		if (button == "oct") {
			buttons.push_back(oct);
			return;
		}
		if (button.at(0) == '*') {
			button.erase(0, 1);
			buttons.push_back(mult(atoi(button.c_str())));
			return;
		}
		if (button.at(0) == '/') {
			button.erase(0, 1);
			buttons.push_back(divide(atoi(button.c_str())));
			return;
		}
		if (button.contains("->")) {
			buttons.push_back(replace(button.at(0), button.at(button.length()-1)));
			return;
		}

		// Assume
		buttons.push_back(append(button));

	});

	std::set<aoc::ull> memory;
	solve(buttons, memory, 0);
	aoc::ull res{0};
	for (int v : memory) {
		res += v;
	}
	return res;
}


int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;
	int res;

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			res = process(line);
			break;
		}
		file_in.close();
	}

	std::cout << " -> Part2: " << res << std::endl;

	return 0;
}
