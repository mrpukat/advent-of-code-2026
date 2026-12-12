#include <iostream>
#include <fstream>
#include <format>
#include <map>
#include <vector>
#include <functional>
#include <optional>

#include "../utils.cpp"


struct instruction {
    std::string solvs;
    std::function<std::pair<int,int>(const std::vector<std::pair<int,int>> &)> relation;
    std::vector<std::string> depends;   
};

std::string getKey(const std::string &in) {
    return in.substr(0, in.find(" "));
}

void checkSize(const std::string &name, const std::vector<std::pair<int,int>> &dep, int n) {
    if (dep.size() != n) {
        throw std::runtime_error(std::format("Invalid arguments for '{}': got: '{}' deps", name, dep.size()));
    }
}

// ********************************************************************************
// -------------------------------------- AT --------------------------------------
// ********************************************************************************


std::vector<instruction> atInstruction(const std::string &in) {
    instruction ins;

    int x{-1}, y;
	aoc::for_all_numbers<int>(in, [&](int nr, int, int){
		if (x == -1) {
			x = nr;
		} else {
			y = nr;
		}
	});

    ins.solvs = getKey(in);
    ins.relation = [x, y](const std::vector<std::pair<int,int>> &dep) -> std::pair<int,int> {
        checkSize("from", dep, 0);
        return {x, y};
    };

    return {ins};
}

// ********************************************************************************
// ------------------------------------- From -------------------------------------
// ********************************************************************************


instruction createFrom(std::string solv, std::string dep, int x, int y) {

    instruction ins;
    ins.solvs = solv;
    ins.depends = {dep};
    ins.relation = [x, y](const std::vector<std::pair<int,int>> &dep) -> std::pair<int,int> {
        checkSize("from", dep, 1);
        return {dep.at(0).first+x, dep.at(0).second+y};
    };
    return ins;
}

std::vector<instruction> fromInstruction(const std::string &in) {

    std::vector<instruction> res;

    std::string key = getKey(in);
    std::string dep = in.substr(in.find_last_of(' ')+1);
    int x{-1}, y;
	aoc::for_all_numbers<int>(in, [&](int nr, int, int){
		if (x == -1) {
			x = nr;
		} else {
			y = nr;
		}
	});

    res.push_back(createFrom(key, dep, x, y));
    res.push_back(createFrom(dep, key, -x, -y));

    return res;
}

// *********************************************************************************
// ------------------------------------ Between ------------------------------------
// *********************************************************************************

std::pair<std::string, std::string> getBetweenDep(const std::string &in) {
    int n = in.find("between ") + 8;
    std::string dep1 = in.substr(n, in.substr(n).find(" "));
    std::string dep2 = in.substr(in.find_last_of(" ")+1);
    return {dep1, dep2};
}

std::pair<int,int> normalBetween(const std::vector<std::pair<int,int>> &dep) {
    checkSize("between", dep, 2);

    std::pair<int, int> pos1 = dep.at(0);
    std::pair<int, int> pos2 = dep.at(1);

    int x = (std::abs(pos1.first - pos2.first)/2) + std::min(pos1.first, pos2.first);
    int y = (std::abs(pos1.second - pos2.second)/2) + std::min(pos1.second, pos2.second);

    return {x, y};
}

std::pair<int,int> otherBetween(const std::vector<std::pair<int,int>> &dep) {
    checkSize("between", dep, 2);

    std::pair<int, int> mittel = dep.at(0);
    std::pair<int, int> pos = dep.at(1);

    int x = 2*mittel.first - pos.first;
    int y = 2*mittel.second - pos.second;

    return {x, y};
}

std::vector<instruction> betweenInstruction(const std::string &in) {

    std::vector<instruction> res;

    std::string mittel = getKey(in);
    std::pair<std::string, std::string> dep = getBetweenDep(in);
    
    // Normal mittle
    {
        instruction ins;
        ins.solvs = mittel;
        ins.depends = {dep.first, dep.second};
        ins.relation = normalBetween;
        res.push_back(ins);
    }
    // Dep1 + mittle known
    {
        instruction ins;
        ins.solvs = dep.second;
        ins.depends = {mittel, dep.first};
        ins.relation = otherBetween;
        res.push_back(ins);
    }
    {
        instruction ins;
        ins.solvs = dep.first;
        ins.depends = {mittel, dep.second};
        ins.relation = otherBetween;
        res.push_back(ins);
    }

    return res;
}

// *********************************************************************************
// ---------------------------------- Format input ---------------------------------
// *********************************************************************************

std::vector<instruction> getInstruction(const std::string &in) {

    if (in.contains(" at ")) {
        return atInstruction(in);
    } else if (in.contains(" between ")) {
        return betweenInstruction(in);
    } else if (in.contains(" from ")) {
        return fromInstruction(in);
    }

    throw std::runtime_error(std::format("Invalid instruction: '{}'", in));
}

void generateInstructions(const std::string &in, std::map<std::string, std::vector<instruction>> &rules) {
    for (instruction ins : getInstruction(in)) {
        rules[ins.solvs].push_back(ins);
    }
}

// *********************************************************************************
// ------------------------------------- Solve -------------------------------------
// *********************************************************************************

bool allDepSolved(const std::map<std::string, std::pair<int, int>> &solved, const std::vector<std::string> &dep) {
    for (const std::string &d : dep) {
        if (!solved.contains(d)) {
            return false;
        }
    }
    return true;
}

std::optional<instruction>
findNewSolve(const std::map<std::string, std::pair<int, int>> &solved, 
             const std::map<std::string, std::vector<instruction>> &rules) {

    for (auto it = rules.begin(); it != rules.end(); it++) {
        for (instruction ins : it->second) {
            if (solved.contains(ins.solvs) || !allDepSolved(solved, ins.depends)) {
                continue;
            }

            return ins;
        }
    }

    return std::nullopt;
}


std::vector<std::pair<int, int>>
getDepends(const std::map<std::string, std::pair<int, int>> &solved, const std::vector<std::string> &depends) {

    std::vector<std::pair<int, int>> dep;
    for (const std::string &str : depends) {
        dep.push_back(solved.at(str));
    }
    return dep;
}

std::pair<int, int>
process(std::map<std::string, std::pair<int, int>> &solved,
        const std::map<std::string, std::vector<instruction>> &rules) {

    // Loops untill no more points can be solved
    std::optional<instruction> ins = findNewSolve(solved, rules);
    while(ins.has_value()) {
        {
            instruction & i = ins.value();
            solved[i.solvs] = i.relation(getDepends(solved ,i.depends));
        }
        ins = findNewSolve(solved, rules);
    }

    if (!solved.contains("SHOVEL")) {
        throw std::runtime_error("Your priness in in another castle");
    }

    return solved.at("SHOVEL");
}

// ********************************************************************************
// ------------------------------------- Main -------------------------------------
// ********************************************************************************
int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;
	std::map<std::string, std::vector<instruction>> rules;
	std::map<std::string, std::pair<int, int>> solved;

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			generateInstructions(line, rules);
		}
		file_in.close();
	}

	std::pair<int, int> res = process(solved, rules);
	std::cout << " -> Part1: " << res.first << "," << res.second << std::endl;

	return 0;
}