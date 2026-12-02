#pragma once

#include <random>
#include <ctime>
#include <algorithm> 
#include <chrono>
#include <iomanip>

#include <iostream>

#include "Map.h"

Map::Map() {
	srand(time(NULL));
	nodeAmount = 0;
	int random = random = rand() % 12;

	for (int i = 0; i < 8; i++) {
		for (int j = 0; j < 12; j++) {
			grid[i][j] = Node();
		}
	}
	std::vector<Node> temp; 

	for (int i = 0; i < rand() % 2 + 3; i++) { 
		while (!grid[0][random].isEmpty()) { 
			random = rand() % 12;
		}
		grid[0][random] = Node(nodeAmount, Enemy);

		temp.push_back(grid[0][random]);
		adjList.push_back(temp);
		temp.clear();
		nodeAmount++;
	}
	for (int i = 1; i < 7; i++) {
		for (int j = 0; j < 12; j++) { 
			if (!grid[i - 1][j].isEmpty()) { 
				random = rand() % 3 + j - 1;
				grid[i - 1][j].connect();
				for (int connect = 0; connect < rand() % 3 + 1; connect++) {
					random += connect; 
					if (random > j + 1 || random >= 12) { 
						random = j - 1;
					}
					if (random < 0) {
						random = 0;
						connect++;
					}
					if (grid[i][random].isEmpty()) { 
						grid[i][random] = Node(nodeAmount);
						while ((grid[i - 1][j].getType() == Treasure || grid[i - 1][j].getType() == Rest || grid[i - 1][j].getType() == Merchant) && grid[i][random].getType() == grid[i - 1][j].getType()) {
							grid[i][random] = Node(nodeAmount);
						}
						adjList.at(grid[i - 1][j].getID()).push_back(grid[i][random]); 
						temp.push_back(grid[i][random]);
						grid[i][random].connect();
						adjList.push_back(temp);
						temp.clear();
						nodeAmount++;
					}
					else {
						if ((!grid[i - 1][j - 1].isEmpty() && grid[i][j - 1].isConnected() && i > 0) || (!grid[i - 1][j + 1].isEmpty() && grid[i][j + 1].isConnected() && i < 11) ||
							(grid[i - 1][j].getType() == Treasure || grid[i - 1][j].getType() == Rest || grid[i - 1][j].getType() == Merchant) && grid[i][random].getType() == grid[i - 1][j].getType()) {
							//makes sure there are no intersecting edges or consecutive treasure, rest, and merchant nodes
							continue;
						}
						else {
							adjList.at(grid[i - 1][j].getID()).push_back(grid[i][random]);
						}
					}
				}
			}
		}

	}
	
	//making final rest node
	int pivot = -1;

	while(rowNodeAmount(7) < 3){ // makes sure there are at least 3 nodes in this row
	for (int i = 0; i < 12; i++) { // loops through every space at the bottom, finding an existing node above to make the point below a pivot
		if(grid[7][i + 1].isEmpty() && i + 1 < 12){
		if (!grid[6][i].isEmpty() && pivot != -1) {
			pivot = i;
		}
		if (i == pivot + 2 ) { // then finds if there are any more nodes to connect to after moving 2 spaces
			grid[7][i] = Node(nodeAmount, Rest);
			for (int newConn = -1; newConn <= 1; newConn++) {
				if (!grid[6][i + newConn].isEmpty() && i + newConn >= 0 && i + newConn < 12) { // then connects the nodes from the top, left. and right
					adjList.at(grid[6][i + newConn].getID()).push_back(grid[7][i]);
				}
			}
			pivot = -1;
			temp.push_back(grid[7][i]);
			grid[7][i].connect();
			adjList.push_back(temp);
			temp.clear();
			nodeAmount++;
		}
		}else{ //it only comes here when it finishes through a loop without reaching 3 total nodes
			grid[7][i] == Node(nodeAmount, Rest)
			for(int newConn = -1; newConn <= 0; newConn++){
				if (!grid[6][i + newConn].isEmpty() && i + newConn >= 0 && i + newConn < 12) { // only connects the nodes from the top and the left
					adjList.at(grid[6][i + newConn].getID()).push_back(grid[7][i]);
				}
			}
			temp.push_back(grid[7][i]);
			grid[7][i].connect();
			adjList.push_back(temp);
			temp.clear();
			nodeAmount++;
			break;
		}
		
	}
	}


	adjMatrix = (int*)malloc(sizeof(int) * nodeAmount * nodeAmount); // creating the adjacency matrix
	for (int i = 0; i < nodeAmount; i++) {
		for (int j = 0; j < nodeAmount; j++) {
			adjMatrix[j * nodeAmount + i] = 0;
		}
	}
	for (int i = 0; i < adjList.size(); i++) { // loops through every "linked list"
		for (int j = 0; j < adjList.at(i).size(); j++) { //loops through every member of the "linked list", finding their IDs to represent in the adj matrix
			adjMatrix[adjList.at(i).at(j).getID() * nodeAmount + i] = 1;
		}
	}
}

int Map::rowNodeAmount(int row) {
	int output = 0;
	for (int i = 0; i < 12; i++) {
		if (grid[row][i].isEmpty()) {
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
				std::cout << grid[i][j].getID();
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

// ------------------------------ SEARCH ------------------------------

typedef struct {
	std::vector<int> route; // IDs of the nodes passed so far
	int count;              // how many nodes of the searched type are on it
} partialRoute;

const int SEARCH_RUNS = 100; // each search is repeated this many times to get the average runtime

// the four routes we are looking for
static const char* objectiveName[4] = { "Most Treasure", "Most Mystery", "Safest (fewest Enemy)", "Most Dangerous (most Enemy)" };
static const nodeType objectiveType[4] = { Treasure, Mystery, Enemy, Enemy }; // type of node that is counted
static const bool objectiveMax[4] = { true, true, false, true };              // true = as many as possible, false = as few as possible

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

// compares a finished route with the best one so far
// if the count is the same, the route with the smaller IDs is kept so that DFS and BFS give the same route
static void checkRoute(routeResult& best, const std::vector<int>& route, int count, bool maximize) {
	bool better;
	best.explored++;

	if (best.count == -1) { // first route found
		better = true;
	}
	else if (count != best.count) {
		better = maximize ? count > best.count : count < best.count;
	}
	else {
		better = route < best.route;
	}

	if (better) {
		best.route = route;
		best.count = count;
	}
}

// collects what the search needs from grid and adjList
// adjList[i][0] is the node itself (the head of the "linked list") and the rest of it are the nodes it connects to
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
				if (id < 0 || id >= nodeAmount) {
					continue;
				}
				
				rowOf[id] = i;;
				colOf[id] = j;
				typeOf[id] = grid[i][j].getType();
				if (i == 0) {
					startNodes.push_back(id);
				}
				lastRow = i; // rows are checked from the first to the last so this ends as the last row with nodes
			}
		}
	}

	for (int i = 0; i < (int)adjList.size(); i++) {
		if (adjList.at(i).empty()) {
			continue;
		}
		int head = adjList.at(i).at(0).getID();
		if (head < 0 || head >= nodeAmount) {
			continue;
		}
		for (int j = 1; j < (int)adjList.at(i).size(); j++) {
			int next = adjList.at(i).at(j).getID();
			if (next < 0 || next >= nodeAmount) {
				continue;
			}
			// the same connection is only counted once
			if (std::find(nextNodes.at(head).begin(), nextNodes.at(head).end(), next) == nextNodes.at(head).end()) {
				nextNodes.at(head).push_back(next);
			}
		}
	}

	for (int i = 0; i < nodeAmount; i++) {
		std::sort(nextNodes.at(i).begin(), nextNodes.at(i).end());
	}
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

		if (rowOf.at(node) == lastRow) { 
			checkRoute(best, current.route, current.count, maximize);
			continue;
		}

		for (int i = (int)nextNodes.at(node).size() - 1; i >= 0; i--) { 
			int next = nextNodes.at(node).at(i);
			if (rowOf.at(next) <= rowOf.at(node)) { 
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

		if (rowOf.at(node) == lastRow) {
			checkRoute(best, current.route, current.count, maximize);
			continue;
		}

		for (int i = 0; i < (int)nextNodes.at(node).size(); i++) {
			int next = nextNodes.at(node).at(i);
			if (rowOf.at(next) <= rowOf.at(node)) { 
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
	volatile int sink = 0; 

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
