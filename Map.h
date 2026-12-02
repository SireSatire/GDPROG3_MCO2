#pragma once

#include <list>
#include <vector>

#include <stack> // DFS
#include <queue> // BFS
#include "Node.h"

typedef struct {
	std::vector<int> route; 
	int count;              
	int explored;           
} routeResult;


class Map{
	private:
		Node grid[8][12];
		int nodeAmount;
		int* adjMatrix;
		std::vector<std::vector<Node>> adjList; // vector of "linked list" of nodes, sorted by the ID of the head node

		std::vector<int> rowOf;                 
		std::vector<int> colOf;                  
		std::vector<nodeType> typeOf;            
		std::vector<std::vector<int>> nextNodes; 
		std::vector<int> startNodes;             
		int lastRow;                             

		double dfsTime[4]; 
		double bfsTime[4];
		int routesExplored[4];

		void prepareSearch();
		routeResult dfs(nodeType target, bool maximize);
		routeResult bfs(nodeType target, bool maximize);
		void printRoute(const routeResult& result) const;
		void searchObjective(int which); // runs DFS and BFS for one of the four and prints the results
	public:
		Map();
		int rowNodeAmount(int row);
		void printMap() const;
		void printMatrix() const;
		void printList() const;
		void printTypeTable() const;

		void mostTreasure();
		void mostMystery(); 
		void safest();
		void dangerous();
		void searchAll();
};
