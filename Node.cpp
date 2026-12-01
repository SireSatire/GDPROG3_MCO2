#pragma once

#include <random>
#include <ctime>
srand(time(NULL));

#include <iostream>
#include "Node.h"

Node::Node() {
	ID = -1;
	type = None;
	isConnected = false;
}

Node::Node(int _id) {
	ID = _id;
	int random = rand() % 20;

	if (random == 0) { // follows chances of node
		type = Merchant;
	}
	else if (random > 0 && random <= 3) {
		type = Rest;
	}
	else if (random > 3 && random <= 6) {
		type = Treasure;
	}
	else if (random > 6 && random <= 11) {
		type = Mystery;
	}
	else {
		type = Enemy;
	}

	isConnected = false;
}

Node::Node(int _id, nodeType input) {
	ID = _id;
	type = input;
	isConnected = false;
}

int Node::getID() const{
	return ID;
}
nodeType Node::getType() const{
	return type;
}

bool Node::isEmpty() const{
	return type == None;
}

void Node::printNode() const{
	std::cout << ID << ",";
		switch (type) {
		case Enemy:
			std::cout << "Enemy";
		case Mystery:
			std::cout << "Mystery";
		case Treasure:
			std::cout << "Treasure";
		case Rest:
			std::cout << "Rest";
		case Merchant:
			std::cout << "Merchant";
	}

}

void Node::connect() {
	isConnected = true;
}

bool Node::isConnected() {
	return isConnected;
}