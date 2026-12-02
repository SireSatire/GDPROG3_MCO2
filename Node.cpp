#pragma once

#include <random>
#include <ctime>


#include <iostream>
#include "Node.h"

Node::Node() {
	ID = -1;
	type = None;
	connected = false;
}

Node::Node(int _id) {
	srand(time(NULL));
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

	connected = false;
}

Node::Node(int _id, nodeType input) {
	ID = _id;
	type = input;
	connected = false;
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
			break;
		case Mystery:
			std::cout << "Mystery";
			break;
		case Treasure:
			std::cout << "Treasure";
			break;
		case Rest:
			std::cout << "Rest";
			break;
		case Merchant:
			std::cout << "Merchant";
			break;
	}

}

void Node::connect() {
	connected = true;
}

bool Node::isConnected() {
	return connected;
}
