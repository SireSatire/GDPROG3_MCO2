#pragma once

#include <random>
#include <ctime>



#include <iostream>

#include "Map.h"

Map::Map() {
	srand(time(NULL));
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
		while (!grid[0][random].isEmpty()) { 
			random = rand() % 12;
		}
		grid[0][random] = Node(nodeAmount, Enemy);

		temp.push_back(grid[0][random]); // creates temporary vector representing linked list
		adjList.push_back(temp);// adds it to the vector of linked lists
		temp.clear(); // removes it for the next one
		nodeAmount++;
	}

	for (int i = 1; i < 7; i++) { // generates connections for every row between the start and end

		for (int j = 0; j < 12; j++) { // finds every node on the row above
			if (!grid[i - 1][j].isEmpty()) { 
				random = rand() % 3 + j - 1;// picks a random grid space within 1 space from both sides
				grid[i - 1][j].connect();
				for (int connect = 0; connect < rand() % 3 + 1; connect++) { // and adds up to 3 connections to them, in adjacent columns
					
					
					random += connect; //iterates through every adjacent column
					if (random > j + 1 || random >= 12) {
						random = j - 1;
					}
					if (random < 0) {
						random = 0;
						connect++;
					}
					

					if (grid[i][random].isEmpty()) { //creates new node and connection if randomly selected grid space is empty
						grid[i][random] = Node(nodeAmount);
						while ((grid[i - 1][j].getType() == Treasure || grid[i - 1][j].getType() == Rest || grid[i - 1][j].getType() == Merchant) && grid[i][random].getType() == grid[i - 1][j].getType()) {
							//makes sure that treasure, rest, and merchant nodes can't be connected to another of its type
							grid[i][random] = Node(nodeAmount);
						}

						adjList.at(grid[i - 1][j].getID()).push_back(grid[i][random]); // adds the new connection to the "linked list"
						temp.push_back(grid[i][random]);
						grid[i][random].connect();
						adjList.push_back(temp);
						temp.clear();
						nodeAmount++;
					}
					else { // otherwise create new connection to existing node, if valid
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

	
	int connectedFinal = 0;

	while(connectedFinal > rowNodeAmount(6)){ //making rest nodes for last row
		if (rowNodeAmount(7) > 5 || rowNodeAmount(7) < 3) { // if there arent 3-5 nodes in this row then restart
			for (int i = 0; i < 12; i++) {
				adjList.at(6).pop_back();
				grid[7][i] = Node();

			}
		}

		while (!grid[7][random].isEmpty()) {
			random = rand() % 12;
		}
		grid[7][random] = Node(nodeAmount, Rest);
		for (int i = -1; i <= 1; i++) { // then finds all adjacent nodes above it to connect to them
			if (random + i < 0) {
				continue;
			}
			if (random + i >= 12) {
				break;
			}
			if (!grid[6][random + i].isEmpty() || 
				(!grid[7][random - 1].isEmpty() && i != -1) ||
				(!grid[7][random + 1].isEmpty() && i != 1)) {
				//makes sure that no intersections occur
				adjList.at(grid[6][random + i].getID()).push_back(grid[7][random]);
			}
		}

		temp.push_back(grid[0][random]);
		adjList.push_back(temp);
		temp.clear(); 
		nodeAmount++;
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

void Map::mostTreasure(){
	//function goes here
}
void Map::mostMystery(){
	//function goes here
}
void Map::safest(){
	//function goes here
}
void Map::dangerous(){
	//function goes here
}