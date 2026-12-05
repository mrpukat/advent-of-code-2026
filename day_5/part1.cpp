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


void solve(const std::vector<std::function<int(int)>> &buttons, std::set<int> &memory, int pos, int value) {

	// Step 2 DFS with DP

	// Too deep
	if(pos > 3) {
		return;
	}

	memory.insert(value);

	// Take eavary path
	for (const auto& func : buttons) {
		solve(buttons, memory, pos+1, func(value));
	}

}

int bksp(int value) {
	return value / 10;
}

int oct(int value) {
	std::stringstream ss;
	ss << std::oct << value;
	return atoi(ss.str().c_str());
}

std::function<int(int)> mult(int mul) {
	return [mul](int v) -> int{
		return v*mul;
	};
}

std::function<int(int)> divide(int div) {
	return [div](int v) -> int{
		return v/div;
	};
}

std::function<int(int)> replace(char from, char to) {
	return [from, to](int v) -> int{
		std::string res = std::to_string(v);
		std::ranges::replace(res, from, to);
		return atoi(res.c_str());
	};
}

std::function<int(int)> append(std::string app) {
	return [app](int v) -> int{
		if (v == 0) {
			return atoi(app.c_str());
		}

		std::string res = std::to_string(v) + app;
		return atoi(res.c_str());
	};
}

int process(const std::string &in) {

	// Setp 0 how to represent altanatives
	// somthing i can loop over
	std::vector<std::function<int(int)>> buttons;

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

	std::set<int> memory;
	solve(buttons, memory, 0, 0);
	int res{0};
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

	std::cout << " -> Part1: " << res << std::endl;

	return 0;
}
