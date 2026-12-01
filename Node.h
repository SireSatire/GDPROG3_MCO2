#pragma once

typedef enum {
	None,
	Enemy,
	Mystery,
	Treasure,
	Rest,
	Merchant
} nodeType;

class Node {
	private:
		int ID;
		nodeType type;
		bool connected;
		bool connected;
	public:
		Node(); // empty node
		Node(int _id); // random type of node
		Node(int _id, nodeType input); // custom node

		int getID() const;
		nodeType getType() const;
		bool isEmpty() const;
		void printNode() const;

		void connect();
		bool isConnected();

};