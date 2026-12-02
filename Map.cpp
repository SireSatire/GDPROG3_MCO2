#pragma once

#include <random>
#include <ctime>
#include <algorithm> 
#include <chrono>
#include <iomanip>
#include <cstdlib>
#include <iostream>
#include "Map.h"

// ------------------------------ MAP GENERATION ------------------------------

// Map config - easy to tweak for gameplay balance
static const int FIRST_LAST_MIN = 3;
static const int FIRST_LAST_MAX = 5;
static const int MID_MIN = 2;
static const int MID_MAX = 8;
static const int MAX_SPAN = 1;

static const int typeWeight[6] = { 0, 40, 25, 15, 15, 5 };

static char typeSymbol(nodeType type) {
	switch (type) {
		case Enemy: return 'E';
		case Mystery: return '?';
		case Treasure: return 'T';
		case Rest: return 'R';
		case Merchant: return '$';
		default: return '.';
	}
}

// picks n different columns and sorts them
static std::vector<int> pickColumns(int cols, int n) {
	std::vector<int> all;
	for (int i = 0; i < cols; i++) {
		all.push_back(i);
	}
	for (int i = cols - 1; i > 0; i--) {
		std::swap(all.at(i), all.at(rand() % (i + 1)));
	}
	std::vector<int> picked(all.begin(), all.begin() + n);
	std::sort(picked.begin(), picked.end());
	return picked;
}

// Recursive floor linking with path tracking
static bool linkFloors(int i, int j, int n, int cols, const std::vector<int>& below, std::vector<int>& above,
					   std::vector<std::vector<std::vector<bool>>>& dead, std::vector<std::pair<int, int>>& path) {
	int moveI[3] = { 1, 0, 1 };
	int moveJ[3] = { 0, 1, 1 };
	int order[3] = { 0, 1, 2 };

	path.push_back(std::make_pair(i, j));
	if (i == (int)below.size() - 1 && j == n - 1) return true;

	// Randomize step order to vary paths
	for (int k = 2; k > 0; k--) std::swap(order[k], order[rand() % (k + 1)]);

	for (int k = 0; k < 3; k++) {
		int ni = i + moveI[order[k]];
		int nj = j + moveJ[order[k]];
		if (ni >= (int)below.size() || nj >= n) continue;

		// Same column above - connect to next node below
		if (nj == j) {
			if (std::abs(below.at(ni) - above.at(j)) <= MAX_SPAN && !dead.at(ni).at(nj).at(above.at(j))) {
				if (linkFloors(ni, nj, n, cols, below, above, dead, path)) return true;
			}
		} else {
			// New column above - must be right of last one and within span
			std::vector<int> choices;
			for (int c = below.at(ni) - MAX_SPAN; c <= below.at(ni) + MAX_SPAN; c++) {
				if (c >= 0 && c < cols && c > above.at(j)) choices.push_back(c);
			}
			for (int x = (int)choices.size() - 1; x > 0; x--) std::swap(choices.at(x), choices.at(rand() % (x + 1)));
			for (int x = 0; x < (int)choices.size(); x++) {
				if (dead.at(ni).at(nj).at(choices.at(x))) continue;
				above.push_back(choices.at(x));
				if (linkFloors(ni, nj, n, cols, below, above, dead, path)) return true;
				above.pop_back();
			}
		}
	}

	dead.at(i).at(j).at(above.at(j)) = true;
	path.pop_back();
	return false;
}

// makes a floor of n nodes on top of the floor with the columns in lower, returns false if it can't be done
static bool connectFloors(const std::vector<int>& lower, int n, int cols, std::vector<int>& upper, std::vector<std::pair<int, int>>& path) {
	std::vector<std::vector<std::vector<bool>>> dead(lower.size(), std::vector<std::vector<bool>>(n, std::vector<bool>(cols, false)));
	std::vector<int> firstChoices;

	for (int c = lower.at(0) - MAX_SPAN; c <= lower.at(0) + MAX_SPAN; c++) {
		if (c >= 0 && c < cols) {
			firstChoices.push_back(c);
		}
	}
	for (int x = (int)firstChoices.size() - 1; x > 0; x--) {
		std::swap(firstChoices.at(x), firstChoices.at(rand() % (x + 1)));
	}

	for (int x = 0; x < (int)firstChoices.size(); x++) {
		upper.clear();
		path.clear();
		upper.push_back(firstChoices.at(x));
		if (linkFloors(0, 0, n, cols, lower, upper, dead, path)) {
			return true;
		}
	}
	return false;
}

// rolls a type of node using the chances, types that are forbidden are skipped
static nodeType rollType(const bool forbidden[6]) {
	int total = 0;
	for (int t = Enemy; t <= Merchant; t++) {
		if (!forbidden[t]) {
			total += typeWeight[t];
		}
	}

	int roll = rand() % total;
	for (int t = Enemy; t <= Merchant; t++) {
		if (!forbidden[t]) {
			if (roll < typeWeight[t]) {
				return (nodeType)t;
			}
			roll -= typeWeight[t];
		}
	}
	return Enemy;
}

Map::Map() {
	srand((unsigned)time(NULL)); // only called once here, never inside Node

	const int rows = sizeof(grid) / sizeof(grid[0]);
	const int cols = sizeof(grid[0]) / sizeof(grid[0][0]);

	std::vector<Node> temp;
	bool done = false;

	while (!done) { // start over if a floor can't be connected to the floor below it
		bool failed = false;

		nodeAmount = 0;
		adjList.clear();
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < cols; j++) {
				grid[i][j] = Node();
			}
		}

		// first row, 3-5 enemy nodes, the amount is rolled once
		int firstRowAmount = rand() % (FIRST_LAST_MAX - FIRST_LAST_MIN + 1) + FIRST_LAST_MIN;
		std::vector<int> firstCols = pickColumns(cols, firstRowAmount);

		for (int k = 0; k < (int)firstCols.size(); k++) {
			grid[0][firstCols.at(k)] = Node(nodeAmount, Enemy);

			temp.push_back(grid[0][firstCols.at(k)]);
			adjList.push_back(temp);
			temp.clear();
			nodeAmount++;
		}

		// every other row, the last row is made the same way but with 3-5 rest nodes
		for (int i = 1; i < rows && !failed; i++) {
			int minNodes = MID_MIN;
			int maxNodes = MID_MAX;
			if (i == rows - 1) {
				minNodes = FIRST_LAST_MIN;
				maxNodes = FIRST_LAST_MAX;
			}
			if (maxNodes > cols) {
				maxNodes = cols;
			}

			// columns of the nodes on the row below
			std::vector<int> lowerCols;
			for (int j = 0; j < cols; j++) {
				if (!grid[i - 1][j].isEmpty()) {
					lowerCols.push_back(j);
				}
			}

			// choose the columns of this row and connect them to the row below
			// the connections are made first so that no edges cross, if it doesn't work the columns are chosen again
			std::vector<int> upperCols;
			std::vector<std::pair<int, int>> path; // (index in lowerCols, index in upperCols) of every edge
			bool linked = false;

			for (int tries = 0; tries < 300 && !linked; tries++) {
				int n = rand() % (maxNodes - minNodes + 1) + minNodes;
				if (connectFloors(lowerCols, n, cols, upperCols, path)) {
					linked = true;
				}
			}

			if (!linked) {
				failed = true;
				continue;
			}

			// make the nodes of this row
			for (int k = 0; k < (int)upperCols.size(); k++) {
				nodeType type;

				if (i == rows - 1) {
					type = Rest; // the last row is all rest
				}
				else {
					bool forbidden[6] = { false, false, false, false, false, false };

					// no Rest, Treasure or Merchant right after the same type
					for (int p = 0; p < (int)path.size(); p++) {
						if (path.at(p).second == k) {
							nodeType parentType = grid[i - 1][lowerCols.at(path.at(p).first)].getType();
							if (parentType == Treasure || parentType == Rest || parentType == Merchant) {
								forbidden[parentType] = true;
							}
						}
					}
					if (i == rows - 2) { // the last row is all rest
						forbidden[Rest] = true;
					}

					type = rollType(forbidden);
				}

				grid[i][upperCols.at(k)] = Node(nodeAmount, type);

				temp.push_back(grid[i][upperCols.at(k)]);
				adjList.push_back(temp);
				temp.clear();
				nodeAmount++;
			}

			// connect the row below to this row
			for (int p = 0; p < (int)path.size(); p++) {
				Node& from = grid[i - 1][lowerCols.at(path.at(p).first)];
				Node& to = grid[i][upperCols.at(path.at(p).second)];

				adjList.at(from.getID()).push_back(to);
				from.connect();
				to.connect();
			}
		}

		if (!failed) {
			done = true;
		}
	}

	adjMatrix = (int*)malloc(sizeof(int) * nodeAmount * nodeAmount); // creating the adjacency matrix
	for (int i = 0; i < nodeAmount; i++) {
		for (int j = 0; j < nodeAmount; j++) {
			adjMatrix[j * nodeAmount + i] = 0;
		}
	}
	for (int i = 0; i < (int)adjList.size(); i++) { // loops through every "linked list"
		for (int j = 1; j < (int)adjList.at(i).size(); j++) { // skips the first member (the node itself) so there are no self loops
			adjMatrix[adjList.at(i).at(j).getID() * nodeAmount + i] = 1;
		}
	}
}

int Map::rowNodeAmount(int row) {
	int output = 0;
	for (int i = 0; i < 12; i++) {
		if (!grid[row][i].isEmpty()) {
			output++;
		}
	}
	return output;
}

void Map::printMatrix() const{
	for (int i = 0; i < nodeAmount; i++) {
		for (int j = 0; j < nodeAmount; j++) {
			std::cout << adjMatrix[j * nodeAmount + i] << " ";
		}
		std::cout << std::endl;
	}
}

void Map::printMap() const {
	for (int i = 0; i < 8; i++) {
		for (int j = 0; j < 12; j++) {
			if (grid[i][j].isEmpty()) {
				std::cout << " x ";
			}
			else {
				std::cout << std::setw(2) << grid[i][j].getID() << " ";
			}

		}
		std::cout << std::endl;
	}
}

void Map::printList() const{
	for (int i = 0; i < adjList.size(); i++) {
		for (int j = 0; j < adjList.at(i).size(); j++) {
			adjList.at(i).at(j).printNode();
			std::cout << " -> ";
		}
		std::cout << "NULL" << std::endl;
	}
}

// table of the type of node at every position, floor 1 is at the bottom
void Map::printTypeTable() const {
	int rows = sizeof(grid) / sizeof(grid[0]);
	int cols = sizeof(grid[0]) / sizeof(grid[0][0]);

	std::cout << "Legend: E = Enemy, ? = Mystery, T = Treasure, R = Rest, $ = Merchant, . = no node" << std::endl;
	std::cout << "          ";
	for (int j = 0; j < cols; j++) {
		std::cout << std::left << std::setw(4) << "C" + std::to_string(j + 1);
	}
	std::cout << std::endl;

	for (int i = rows - 1; i >= 0; i--) {
		std::cout << "Floor " << std::right << std::setw(2) << i + 1 << "  ";
		for (int j = 0; j < cols; j++) {
			std::cout << std::left << std::setw(4) << typeSymbol(grid[i][j].getType());
		}
		std::cout << std::endl;
	}
}

// ------------------------------ SEARCH ------------------------------

typedef struct {
	std::vector<int> route;
	int count;
} partialRoute;

const int SEARCH_RUNS = 100;

static const char* objectiveName[4] = { "Most Treasure", "Most Mystery", "Safest (fewest Enemy)", "Most Dangerous (most Enemy)" };
static const nodeType objectiveType[4] = { Treasure, Mystery, Enemy, Enemy };
static const bool objectiveMax[4] = { true, true, false, true };

static const char* typeName(nodeType type) {
	switch (type) {
		case Enemy: 
			return "Enemy";
		case Mystery: 
			return "Mystery";
		case Treasure: 
			return "Treasure";
		case Rest: 
			return "Rest";
		case Merchant: 
			return "Merchant";
		default: 
			return "None";
	}
}

static void checkRoute(routeResult& best, const std::vector<int>& route, int count, bool maximize) {
	bool better;
	best.explored++;

	if (best.count == -1) better = true;
	else if (count != best.count) better = maximize ? count > best.count : count < best.count;
	else better = route < best.route;

	if (better) {
		best.route = route;
		best.count = count;
	}
}

void Map::prepareSearch() {
	int rows = sizeof(grid) / sizeof(grid[0]);
	int cols = sizeof(grid[0]) / sizeof(grid[0][0]);

	rowOf.assign(nodeAmount, -1);
	colOf.assign(nodeAmount, -1);
	typeOf.assign(nodeAmount, None);
	nextNodes.assign(nodeAmount, std::vector<int>());
	startNodes.clear();
	lastRow = 0;

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (!grid[i][j].isEmpty()) {
				int id = grid[i][j].getID();
				if (id < 0 || id >= nodeAmount) continue;
				rowOf[id] = i; colOf[id] = j; typeOf[id] = grid[i][j].getType();
				if (i == 0) startNodes.push_back(id);
				lastRow = i;
			}
		}
	}

	for (int i = 0; i < (int)adjList.size(); i++) {
		if (adjList.at(i).empty()) continue;
		int head = adjList.at(i).at(0).getID();
		if (head < 0 || head >= nodeAmount) continue;
		for (int j = 1; j < (int)adjList.at(i).size(); j++) {
			int next = adjList.at(i).at(j).getID();
			if (next < 0 || next >= nodeAmount) continue;
			if (std::find(nextNodes.at(head).begin(), nextNodes.at(head).end(), next) == nextNodes.at(head).end()) {
				nextNodes.at(head).push_back(next);
			}
		}
	}

	for (int i = 0; i < nodeAmount; i++) std::sort(nextNodes.at(i).begin(), nextNodes.at(i).end());
}

// depth first search, uses a stack of unfinished routes and checks every route from the first row to the last row
routeResult Map::dfs(nodeType target, bool maximize) {
	routeResult best;
	best.count = -1;
	best.explored = 0;

	std::stack<partialRoute> toVisit;

	for (int i = (int)startNodes.size() - 1; i >= 0; i--) {
		partialRoute start;
		start.route.push_back(startNodes.at(i));
		start.count = (typeOf.at(startNodes.at(i)) == target) ? 1 : 0;
		toVisit.push(start);
	}

	while (!toVisit.empty()) {
		partialRoute current = toVisit.top();
		toVisit.pop();
		int node = current.route.back();

		if (rowOf.at(node) == lastRow) { // reached the end of the map
			checkRoute(best, current.route, current.count, maximize);
			continue;
		}

		for (int i = (int)nextNodes.at(node).size() - 1; i >= 0; i--) { // backwards so the smallest ID is on top of the stack
			int next = nextNodes.at(node).at(i);
			if (rowOf.at(next) <= rowOf.at(node)) { // edges only go up
				continue;
			}
			partialRoute extended = current;
			extended.route.push_back(next);
			if (typeOf.at(next) == target) {
				extended.count++;
			}
			toVisit.push(extended);
		}
	}

	return best;
}

// breadth first search, same as dfs but uses a queue so the routes grow one row at a time
routeResult Map::bfs(nodeType target, bool maximize) {
	routeResult best;
	best.count = -1;
	best.explored = 0;

	std::queue<partialRoute> toVisit;

	for (int i = 0; i < (int)startNodes.size(); i++) {
		partialRoute start;
		start.route.push_back(startNodes.at(i));
		start.count = (typeOf.at(startNodes.at(i)) == target) ? 1 : 0;
		toVisit.push(start);
	}

	while (!toVisit.empty()) {
		partialRoute current = toVisit.front();
		toVisit.pop();
		int node = current.route.back();

		if (rowOf.at(node) == lastRow) { // reached the end of the map
			checkRoute(best, current.route, current.count, maximize);
			continue;
		}

		for (int i = 0; i < (int)nextNodes.at(node).size(); i++) {
			int next = nextNodes.at(node).at(i);
			if (rowOf.at(next) <= rowOf.at(node)) { // edges only go up
				continue;
			}
			partialRoute extended = current;
			extended.route.push_back(next);
			if (typeOf.at(next) == target) {
				extended.count++;
			}
			toVisit.push(extended);
		}
	}

	return best;
}

// prints a route as F(floor)C(column)(type), floor 1 is the first row
void Map::printRoute(const routeResult& result) const {
	for (int i = 0; i < (int)result.route.size(); i++) {
		int id = result.route.at(i);
		if (i > 0) {
			std::cout << " -> ";
		}
		std::cout << "F" << rowOf.at(id) + 1 << "C" << colOf.at(id) + 1 << "(" << typeName(typeOf.at(id)) << ")";
	}
	std::cout << std::endl;
}

void Map::searchObjective(int which) {
	prepareSearch();

	routeResult dfsResult, bfsResult;
	volatile int sink = 0; // so the compiler doesn't skip the repeated searches

	auto start = std::chrono::steady_clock::now();
	for (int run = 0; run < SEARCH_RUNS; run++) {
		dfsResult = dfs(objectiveType[which], objectiveMax[which]);
		sink = sink + dfsResult.count;
	}
	auto end = std::chrono::steady_clock::now();
	dfsTime[which] = std::chrono::duration<double, std::milli>(end - start).count() / SEARCH_RUNS;

	start = std::chrono::steady_clock::now();
	for (int run = 0; run < SEARCH_RUNS; run++) {
		bfsResult = bfs(objectiveType[which], objectiveMax[which]);
		sink = sink + bfsResult.count;
	}
	end = std::chrono::steady_clock::now();
	bfsTime[which] = std::chrono::duration<double, std::milli>(end - start).count() / SEARCH_RUNS;

	routesExplored[which] = dfsResult.explored;

	std::cout << objectiveName[which] << " [counting " << typeName(objectiveType[which]) << " nodes]" << std::endl;

	if (dfsResult.count == -1) {
		std::cout << "  no route from the first row to the last row was found" << std::endl << std::endl;
		return;
	}

	std::cout << "  DFS: " << dfsResult.count << " node(s)" << std::endl << "     route: ";
	printRoute(dfsResult);
	std::cout << "  BFS: " << bfsResult.count << " node(s)" << std::endl << "     route: ";
	printRoute(bfsResult);
	std::cout << "  DFS and BFS agree on the route: " << (dfsResult.route == bfsResult.route ? "True" : "False") << std::endl << std::endl;
}

void Map::mostTreasure(){
	searchObjective(0);
}
void Map::mostMystery(){
	searchObjective(1);
}
void Map::safest(){
	searchObjective(2);
}
void Map::dangerous(){
	searchObjective(3);
}

void Map::searchAll() {
	mostTreasure();
	mostMystery();
	safest();
	dangerous();

	std::cout << "Runtime comparison (average of " << SEARCH_RUNS << " runs, milliseconds)" << std::endl;
	std::cout << std::left << std::setw(30) << "Route" << std::right << std::setw(12) << "DFS (ms)" << std::setw(12) << "BFS (ms)" << std::setw(18) << "Routes explored" << std::endl;
	for (int i = 0; i < 4; i++) {
		std::cout << std::left << std::setw(30) << objectiveName[i] << std::right << std::fixed << std::setprecision(4)
			<< std::setw(12) << dfsTime[i] << std::setw(12) << bfsTime[i] << std::setw(18) << routesExplored[i] << std::endl;
	}
}
