#pragma once

#include <random>
#include <ctime>
srand(time(NULL));

#include <stack>
#include <queue>

#include "Map.h"

Map::Map() {
	nodeAmount = 0;
	int random = random = rand() % 12;

	for (int i = 0; i < 8; i++) { // first fills the grid with empty nodes
		for (int j = 0; j < 12; j++) {
			grid[i][j] = Node();
		}
	}

	//then determines location of nodes and their connections

	std::vector<Node> temp; // first element of this vector is the head of the list

	for (int i = 0; i < rand() % 2 + 3; i++) { //making enemy nodes for first row
		while (grid[0][random].getType != None) { 
			random = rand() % 12;
		}
		grid[0][random] = Node(nodeAmount, Enemy);

		temp.push_back(grid[0][random]);
		adjList.push_back(temp);
		temp.clear();
		nodeAmount++;
	}

	for (int i = 1; i < 7; i++) { // generates connections for every row between the start and end

		for (int j = 0; j < 12; j++) { // finds every node on the row above
			if (!grid[i - 1][j].isEmpty()) { 
				for (int place = 0; place < rand() % 3 + 1; place++) { // and connects a node for every node on the row above
					grid[i][]
				}
			}
		}

	}

	adjMatrix = (int*)malloc(sizeof(int) * nodeAmount * nodeAmount);
}

int Map::rowNodeAmount(int row) {
	int output = 0;
	for (int i = 0; i < 12; i++) {
		if (grid[row][i].getType != None) {
			output++;
		}
	}
	return output;
}