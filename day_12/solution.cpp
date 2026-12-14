#include <iostream>
#include <fstream>
#include <format>
#include <algorithm>
#include <map>
#include <queue>
#include <set>
#include <queue>

#include "../utils.cpp"
#include "../grid.cpp"

const std::vector<char> charMap{'>', 'v', '<', '^'}; // Revered as it't used as entry position

struct node {
	// Map keys are < ^ > v (and resulting order are the same)
	std::map<char, std::array<aoc::ull, 4>> costmap{
		{'<', {0, 0, 0, 0}},
		{'^', {0, 0, 0, 0}},
		{'>', {0, 0, 0, 0}},
		{'v', {0, 0, 0, 0}}
	};
	// Cost 0 is invalid cost
};

node mundainToNode(const aoc::grid &room) {
	node n;

	int h = room.higth();
	int w = room.with();
	// < ^ > v
	std::vector<std::pair<int, int>> exits = {{0, h/2}, {w/2, 0}, {w-1, h/2}, {w/2, h-1}};

	// For all entranses
	for (int i{0}; i < exits.size(); ++i) {
		std::set<std::pair<int, int>> vist;
		std::queue<std::pair<int, std::pair<int, int>>> q;
		q.push({0, exits.at(i)});

		while(!q.empty()) {
			std::pair<int, std::pair<int, int>> next = q.front();
			q.pop();

			if (vist.contains(next.second)) {
				continue;
			}

			vist.insert(next.second);

			int cost = next.first;
			auto it = std::ranges::find(exits, next.second);
			if (it != exits.end() && next.second != exits.at(i)) {
				int index = it - exits.begin();
				n.costmap[charMap.at(i)][index] = cost; 
			}

			room.for_node_neighbour(next.second.first, next.second.second, false, '.', [&q, cost](int x, int y){
				q.push({cost + 1, {x, y}});
			});
		}
	}


	return n;
}

node getNode(const std::map<char, std::pair<aoc::grid, aoc::grid>> &rooms,
			 std::map<std::pair<int, char>, node> &memory, int exp, char room) {

	std::pair<int, char> state = {exp, room};

	// Step 1 check memory if <exp, char> is solved
	if (memory.contains(state)) {
		return memory.at(state);
	}

	// Step 2 if exp == 0 Convert Mondain to room
	if (exp == 0) {
		node n = mundainToNode(rooms.at(room).second);
		memory[state] = n;
		return n;
	}

	// Step 3 Solve room
	const aoc::grid &current = rooms.at(room).first;

	// Vector of all 4 exits
	int h = current.higth();
	int w = current.with();
	// < ^ > v
	std::vector<std::pair<int, int>> exits = {{0, h/2}, {w/2, 0}, {w-1, h/2}, {w/2, h-1}};
	// Start with one corner and find distance to the others

	node n;
	for (int i{0}; i < exits.size(); ++i) {
		std::set<std::pair<int, int>> vist;
		// (Cost, entrance), (x, y)
		std::queue<std::pair<std::pair<aoc::ull, char>, std::pair<int, int>>> q; // Apperetly i did not need dijkstra today
		q.push({{0, charMap.at(i)}, exits.at(i)});

		while(!q.empty()) {
			std::pair<std::pair<aoc::ull, char>, std::pair<int, int>> next = q.front();
			q.pop();

			std::pair<int, int> pos = next.second;

			if (vist.contains(pos)) {
				continue;
			}

			vist.insert(pos);

			node currentNode = getNode(rooms, memory, exp-1, current.at(pos.first, pos.second));
			char walk = next.first.second;
			std::array<aoc::ull, 4> costs = currentNode.costmap.at(walk);


			aoc::ull cost = next.first.first;
			auto it = std::ranges::find(exits, pos);
			if (it != exits.end() && pos != exits.at(i)) {
				int index = it - exits.begin();
				if (costs.at(index) != 0) {
					n.costmap[charMap.at(i)][index] = cost + costs.at(index);
				}
			}

			if (current.inside(pos.first-1, pos.second) && costs.at(0) != 0) {
				q.push({{cost + costs.at(0)+1, '<'}, {pos.first-1, pos.second}});
			}
			if (current.inside(pos.first, pos.second-1) && costs.at(1) != 0) {
				q.push({{cost + costs.at(1)+1, '^'}, {pos.first, pos.second-1}});
			}
			if (current.inside(pos.first+1, pos.second) && costs.at(2) != 0) {
				q.push({{cost + costs.at(2)+1, '>'}, {pos.first+1, pos.second}});
			}
			if (current.inside(pos.first, pos.second+1) && costs.at(3) != 0) {
				q.push({{cost + costs.at(3)+1, 'v'}, {pos.first, pos.second+1}});
			}
		}

	}

	memory[state] = n;
	return n;
}


int main(int argc, char* argv[]) {
	if (argc != 2) {
		throw std::runtime_error(std::format("Invalid args amount expexted 2 got: {}", argc));
	}
	
	std::string line;
	std::ifstream file_in;
	
	std::map<char, std::pair<aoc::grid, aoc::grid>> rooms;
	std::map<std::pair<int, char>, node> memory;

	std::cout << argv[1];
	file_in.open (argv[1], std::ifstream::in);

	if (file_in.is_open())
	{
		char room;
		bool rec{false}, mun{false};
		aoc::grid recG, munG;
		while(getline(file_in, line)) {
			if (line.contains("Room ")) {
				room = line.at(6);
			} else if (line.contains('#') || line.contains('.')) {
				munG.append_line(line);
			} else if (line.empty() && !recG.empty() && !munG.empty()) {
				rooms[room] = {recG, munG};
				recG = {};
				munG = {};
			} else if (!line.empty()) {
				recG.append_line(line);
			}
		}
		file_in.close();
	}

	std::cout << " -> Part1: " << getNode(rooms, memory, 9, 'T').costmap.at('>').at(2) << std::endl;
	return 0; 
}
