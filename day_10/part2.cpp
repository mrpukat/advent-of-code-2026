#include <iostream>
#include <fstream>
#include <format>
#include <algorithm>
#include <queue>
#include <set>
#include <map>
#include <memory>

#include "../utils.cpp"
#include "../grid.cpp"

// part 1
void BFS(aoc::grid grid, std::map<std::pair<int, int>, aoc::ull> &costMap,const std::pair<int, int> &start) {

	std::queue<std::pair<aoc::ull,std::pair<int, int>>> step;
	step.push({0, start});

	while(!step.empty()) {
		std::pair<aoc::ull, std::pair<int, int>> next = step.front();
		step.pop();

		int x = next.second.first;
		int y = next.second.second;

		grid.set(x, y, 'V');
		costMap[{x, y}] = next.first;

		grid.for_node_neighbour(x, y, false, '.', [&step, &next](int nx, int ny){
			step.push({next.first+1, {nx, ny}});
		});
		grid.for_node_neighbour(x, y, false, '@', [&step, &next](int nx, int ny){
			step.push({next.first+1, {nx, ny}});
		});
	}
}

struct node {
	aoc::ull cost;
	std::vector<std::pair<int, int>> state;
	std::shared_ptr<std::map<std::pair<int, int>, aoc::ull>> costMap;
};

class Compare
{
public:
    bool operator() (node a, node b)
    {
		aoc::ull aCost{0}, bCost{0};
		aoc::ull stateSize{a.state.size()};
		aoc::ull maxSize{6}; // Greedy for some examples
		for (int i{0}; i < stateSize; ++i) {
			aCost += a.costMap->at(a.state.at(i));
			bCost += a.costMap->at(b.state.at(i));
		}

        return aCost + a.cost*std::min(maxSize, stateSize) > bCost + b.cost*std::min(maxSize, stateSize);
    }
};

// AStar part 2
aoc::ull BFS2(const aoc::grid &grid, std::shared_ptr<std::map<std::pair<int, int>, aoc::ull>> costMap, std::vector<std::pair<int, int>> state) {

	std::priority_queue<node, std::vector<node>, Compare> step;
	std::set<std::vector<std::pair<int, int>>> visited;
	step.push({0, state, costMap});

	while(!step.empty()) {
		node next = step.top();
		step.pop();

		if (visited.contains(next.state)) {
			continue;
		}

		aoc::ull cost = next.cost;
		visited.insert(next.state);

		bool goalState{true};
		for(const std::pair<int, int> &pos : next.state) {
			if(grid.at(pos.first, pos.second) != 'S') {
				goalState = false;
				break;
			}
		}

		if(goalState) {
			return cost;
		}

		std::vector<std::pair<int, int>> walk {{1,0}, {0,1}, {-1,0}, {0,-1}};
		for (std::pair<int,int> go : walk) {
			std::vector<std::pair<int, int>> futureState;

			bool moved{false};
			for (std::pair<int,int> robot : next.state) {
				std::pair<int,int> robotF = robot;
				robotF.first += go.first;
				robotF.second += go.second;
				if (grid.at(robotF.first, robotF.second) != '#') {
					moved = true;
					futureState.push_back(robotF);
				} else {
					futureState.push_back(robot);
				}
			}

			if (moved && !visited.contains(futureState)) {
				step.push({cost+1, futureState, costMap});
			}
		}

	}

	throw std::runtime_error("No path found");
}


aoc::ull process(aoc::grid &&grid) {

	std::map<std::pair<int, int>, aoc::ull> costMap;
	grid.find('S', [&](int x, int y){
		BFS(grid, costMap, {x, y});
	});

	std::vector<std::pair<int, int>> state;
	grid.find('@', [&state](int x, int y){
		state.push_back({x, y});
	});

	return BFS2(grid, std::make_shared<std::map<std::pair<int, int>, aoc::ull> >(costMap), state);
}


int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;
	
	aoc::grid grid;
	aoc::ull res{1};

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		while(getline(file_in, line)) {
			if (line.empty()) {
				res *= process(std::move(grid));
				grid = {};
			} else {
				grid.append_line(line);
			}
		}
		file_in.close();
	}

	std::cout << " -> Part2: " << res << std::endl;

	return 0;
}
