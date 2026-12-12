#include <iostream>
#include <fstream>
#include <format>
#include <map>
#include <set>
#include <algorithm>
#include <iterator>
#include <queue>

#include "../utils.cpp"



std::pair<std::string, std::string> getBetweenDep(const std::string &in) {
    int n = in.find("between ") + 8;
    std::string dep1 = in.substr(n, in.substr(n).find(" "));
    std::string dep2 = in.substr(in.find_last_of(" ")+1);
    return {dep1, dep2};
}

// ********************************************************************************
// ---------------------------------- DepTree -------------------------------------
// ********************************************************************************

void updateDepends(const std::string &in, std::map<std::string, std::set<std::string>> &depTree) {
    std::string key = in.substr(0,in.find(' '));
    if (in.contains("from")) {
        std::string dep = in.substr(in.find_last_of(' ')+1);
        depTree[key].insert(dep);
        depTree[dep].insert(key);
    } else if (in.contains("between")) {
        std::pair<std::string, std::string> dep = getBetweenDep(in);
        depTree[key].insert(dep.first);
        depTree[key].insert(dep.second);
        depTree[dep.first].insert(key);
        depTree[dep.first].insert(dep.second);
        depTree[dep.second].insert(dep.first);
        depTree[dep.second].insert(key);
    }
}

std::set<std::string> neededKeys(const std::string & goal, const std::map<std::string, std::set<std::string>> &depTree) {
    std::set<std::string> needed;

    std::queue<std::string> q;
    q.push(goal);

    while (!q.empty()) {
        std::string next = q.front();
        q.pop();

        if (needed.contains(next)) {
            continue;
        }
        needed.insert(next);

        if (!depTree.contains(next)) {
            continue;
        }

        for (std::string dep : depTree.at(next)) {
            q.push(dep);
        }
    }

    return needed;
}

// ********************************************************************************
// ---------------------------------- MATRIX --------------------------------------
// ********************************************************************************


// {Key, {X, Y}}
std::pair<std::string, std::pair<double, double>> processAT(const std::string &in) {

    std::string var = in.substr(0,in.find(' '));
    double x{-1}, y;
    aoc::for_all_numbers<aoc::ll>(in, [&](aoc::ll nr, int, int) -> void{
        if (x == -1) {
            x = nr;
        } else {
            y = nr;
        }
    });

    return {var, {x, y}};
}

// {{Key, Dep}, {X, Y}}
std::pair<std::pair<std::string, std::string>, std::pair<double, double>> processFROM(const std::string &in) {

    std::string var = in.substr(0,in.find(' '));
    std::string dep = in.substr(in.find_last_of(' ')+1);
    int x{-1}, y;
	aoc::for_all_numbers<int>(in, [&](int nr, int, int){
		if (x == -1) {
			x = nr;
		} else {
			y = nr;
		}
	});

    return {{var, dep}, {x, y}};
}

// {Key, {Dep, Dep}}
std::pair<std::string, std::pair<std::string, std::string>>
processBetween(const std::string &in) {

    std::string var = in.substr(0,in.find(' '));
    std::pair<std::string, std::string> dep = getBetweenDep(in);

    return {var, dep};
}

int getIndex(const std::vector<std::string> &var, const std::string &key) {
    auto it = std::ranges::find(var, key);
    if (it == var.end()) {
        return -1;
    }
    return it - var.begin();
}

void buildMatrix(const std::string &in, const std::vector<std::string> &var, 
                 std::vector<std::vector<double>> &matrixX,
                 std::vector<std::vector<double>> &matrixY) {

    // +1 to store the result
    std::vector<double> rowX(var.size()+1, 0);
    std::vector<double> rowY(var.size()+1, 0);
    if (in.contains("at")) {
        auto at = processAT(in);
        int index = getIndex(var, at.first);
        if (index == -1) {
            return;
        }
        rowX.at(index) = 1;
        rowY.at(index) = 1;
        rowX.at(var.size()) = at.second.first;
        rowY.at(var.size()) = at.second.second;
    } else if (in.contains("from")) {
        auto fr = processFROM(in);
        int index = getIndex(var, fr.first.first);
        int dep = getIndex(var, fr.first.second);
        if (index == -1 || dep == -1) {
            return;
        }
        rowX.at(index) = 1;
        rowY.at(index) = 1;
        rowX.at(dep) = -1;
        rowY.at(dep) = -1;
        rowX.at(var.size()) = fr.second.first;
        rowY.at(var.size()) = fr.second.second;
    } else if (in.contains("between")) {
        auto bt = processBetween(in);
        int index = getIndex(var, bt.first);
        int dep1 = getIndex(var, bt.second.first);
        int dep2 = getIndex(var, bt.second.second);
        if (index == -1 || dep1 == -1 || dep2 == -1) {
            return;
        }
        rowX.at(index) = 2;
        rowY.at(index) = 2;
        rowX.at(dep1) = -1;
        rowY.at(dep1) = -1;
        rowX.at(dep2) = -1;
        rowY.at(dep2) = -1;
    } else {
        throw std::runtime_error("Invalid input");
    }

    matrixX.push_back(rowX);
    matrixY.push_back(rowY);
}

// ********************************************************************************
// ----------------------------------- Process ------------------------------------
// ********************************************************************************

std::vector<double> process(std::vector<std::vector<double>> &matrix) {

    // Matrix
    // vector<eq>
    // Row: equation
    // Collum: Variable (+ last with solution)
    // Row size != collum size (This migth cause a bug)
    int variables = matrix.at(0).size()-1;
    int equations = matrix.size();

    // One entry for eavry variable
    std::vector<double> res(variables, NAN);

    // Solve all variables (Collums)
    for (int j{0}; j < variables-1; ++j) {
        // Step 1: Find larget element in colum
        int index = j;
        // Loop over all equations (rows) for variable (coxllumn)
        for (int i{j+1}; i < equations; ++i) {
            if (std::fabs(matrix.at(i).at(j)) > std::fabs(matrix.at(index).at(j))) {                
                index = i;
            }
        }

        // Step 2: Swap to top
        std::swap(matrix.at(j), matrix.at(index));

        // Step: 3 For all equations i (bellow moved)
        for (int i{j+1}; i < equations; ++i) {
            for (int k{variables}; k >= j; --k) {
                // currnt line current var - (Top line * Current line (top variable) ) / devided by top line top variable
                matrix.at(i).at(k) -= (matrix.at(j).at(k)*matrix.at(i).at(j)) / matrix.at(j).at(j);
            }
        }
    }

    // For all collums (exp result)
    for (int j{equations-1}; j >= 0; --j) {
        double t{0.0};
        for (int k{j+1}; k < variables; ++k) {
            t += matrix.at(j).at(k) * res.at(k);
        }
        res.at(j) = (matrix.at(j).at(variables) - t) / matrix.at(j).at(j);
    }

    return res;
}

int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;
    std::vector<std::string> var;
    std::vector<std::string> input;
    std::map<std::string, std::set<std::string>> depTree;

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
            updateDepends(line, depTree);
            input.push_back(line);
		}
		file_in.close();
	}

    std::string goal{"SHOVEL"};
    std::set<std::string> varSet = neededKeys(goal, depTree);

    for (const std::string & in : varSet) {
        var.push_back(in);
    }

    std::vector<std::vector<double>> matrixX;
    std::vector<std::vector<double>> matrixY;
    for (const std::string & in : input) {
        buildMatrix(in, var, matrixX, matrixY);
    }

    int index = getIndex(var, goal);

	std::cout << " -> Part1: " << process(matrixX).at(index) << "," << process(matrixY).at(index) << std::endl;

	return 0;
}