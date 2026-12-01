#pragma once

#include <list>
#include <vector>

#include <stack> // DFS
#include <queue> // BFS
#include "Node.h"

class Map{
	private:
		Node grid[8][12];
		int nodeAmount;
		int* adjMatrix;
		std::vector<std::vector<Node>> adjList; // vector of "linked list" of nodes, sorted by the ID of the head node
	public:
		Map();
		int rowNodeAmount(int row);
		void printMap() const;
		void printMatrix() const;
		void printList() const;

		void mostTreasure();
		void mostMystery(); 
		void safest();
		void dangerous();
};