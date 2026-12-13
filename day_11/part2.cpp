#include <iostream>
#include <fstream>
#include <format>
#include <algorithm>
#include <queue>

#include "../utils.cpp"

struct range{
	bool unboundUpper;
	aoc::ll upper;
	bool unboundLower;
	aoc::ll lower;
	aoc::ll dup;


	bool operator==(const range &other) const {
		return upper == other.upper && unboundLower == other.unboundLower && lower == other.lower && unboundUpper == other.unboundUpper;
	}

	bool operator<(aoc::ll cmpNr) const {
		return !unboundUpper && upper < cmpNr;
	}

	bool operator>(aoc::ll cmpNr) const {
		return !unboundLower && lower > cmpNr;
	}

	bool operator==(aoc::ll cmpNr) const {
		return (unboundLower || lower <= cmpNr) && (unboundUpper || upper >= cmpNr);
	}
};

range updateACC(const std::string &in, range ran) {

	bool addition = in.find_first_of('+') != std::string::npos;
	aoc::ll addNr{0};
	aoc::for_all_numbers<aoc::ll>(in, [&addNr](aoc::ll nr, int, int){
		addNr = nr;

	});

	if(addition) {
		ran.lower += addNr;
		ran.upper += addNr;
	} else {
		ran.lower = addNr - ran.lower;
		ran.upper = addNr - ran.upper;
		std::swap(ran.lower, ran.upper); 
		std::swap(ran.unboundLower, ran.unboundUpper);
	}

	return ran;
}


std::vector<range> handelIf(const std::string &in, range ran) {

	int n = in.find(" if ");
	bool lessThan = in.find_first_of('<') != std::string::npos;
	aoc::ll cmpNr{0};
	aoc::for_all_numbers<aoc::ll>(in.substr(n), [&cmpNr](aoc::ll nr, int, int){
		cmpNr = nr;
	});

	if (ran > cmpNr) {
		// Fall before range
		if (lessThan) {
			return {ran};
		} else {
			return{updateACC(in.substr(0, n), ran)};
		}

	} else if (ran < cmpNr) {
		// Fall after the range
		if (!lessThan) {
			return {ran};
		} else {
			return{updateACC(in.substr(0, n), ran)};
		}

	} else {
		// Fall within
		std::vector<range> ranges;
		if (lessThan) {
			ranges.emplace_back(ran.unboundUpper, ran.upper, false, cmpNr, ran.dup);
			range r{false, cmpNr-1, ran.unboundLower, ran.lower, ran.dup};
			ranges.push_back(updateACC(in.substr(0, n), r));

		} else {
			ranges.emplace_back(false, cmpNr, ran.unboundLower, ran.lower, ran.dup);
			range r{ran.unboundUpper, ran.upper, false, cmpNr+1, ran.dup};
			ranges.push_back(updateACC(in.substr(0, n), r));
		}
		return ranges;
	}
}

void eraeDupl(std::vector<range> &ranges) {

	for (int i{0}; i < ranges.size(); ++i) {
		for (int j{i+1}; j < ranges.size(); ++j) {
			range &a = ranges.at(i);
			if (i == j || a.dup == -1) {
				continue;
			}
			range &b = ranges.at(j);
			if (a == b) {
				a.dup += b.dup;
				b.dup = -1;
			}
		}
	}

	for (auto it = ranges.begin(); it != ranges.end();) {
		if (it->dup == -1) {
			it = ranges.erase(it);
		} else {
			++it;
		}
	}
}

void process(std::string &in, std::vector<range> &ranges) {

	std::vector<range> ranges2;

	for (range r : ranges) {
		if (in.contains("if")) {
			for(range res : handelIf(in, r)) {
				ranges2.push_back(res);
			}
		} else {
			ranges2.push_back(updateACC(in, r));
		}
	}

	eraeDupl(ranges2);
	ranges.swap(ranges2);
}

aoc::ull countRangeInside(const std::vector<range> &ranges, aoc::ll goal) {

	aoc::ull res{0};
	for (const range &r : ranges) {
		if (r == goal) {
			res += r.dup;
		}
	}

	return res;
}

int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;

	std::vector<range> ranges{{true,0, true, 0, 1}};

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			process(line, ranges);
		}
		file_in.close();
	}

	std::cout << " -> Part2: " << countRangeInside(ranges, 2026) << std::endl;

	return 0;
}
