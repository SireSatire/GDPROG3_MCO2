// MCO2.cpp : Defines the entry point for the application.
//

#include <iostream>
#include "Map.h"

using namespace std;

int main()
{
	Map map;
	cout << "Map (ID, x = no node)" << endl;
	map.printMap();

	cout << endl << "Node types by position" << endl;
	map.printTypeTable();

	cout << endl << "Adjacency list" << endl;
	map.printList();
	
	cout << endl << "Adjacency matrix" << endl;
	map.printMatrix();
	
	cout << endl << "Routes and runtimes" << endl;
	map.searchAll();

	return 0;
}
