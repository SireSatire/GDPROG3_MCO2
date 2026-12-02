// MCO2.cpp : Defines the entry point for the application.
//

#include <iostream>
#include "Map.h"

using namespace std;

int main()
{
	Map map;
	cout << "Map (ID, x = no node") << endl;
	map.printMap();

	cout << endl << "Adjacenly list" << endl;
	map.printList();
	
	cout << endl << "Adjacenly matrix" << endl;
	map.printMatrix();
	
	cout << endl << "Routines and runtimes" << endl;
	map.searchAll();

	return 0;
}
