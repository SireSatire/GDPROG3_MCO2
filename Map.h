#pragma once

#include <list>
#include <vector>
#include "Node.h"

class Map{
	private:
		Node grid[8][12];
		int nodeAmount;
		int* adjMatrix;
		std::vector<std::vector<Node>> adjList;
	public:
		Map();
		int rowNodeAmount(int row);
		void printMatrix() const;
		void printList() const;


};