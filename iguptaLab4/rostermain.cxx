/*
CSEN 79 Lab 4: Dynamic Student Roster
Name: Ishika Gupta
Program Description: This program is the main program to test the roster by taking input from a txt file, performing insert and erase operations, and writing the output into a separate test file. It also handles different test cases such as deleting from the empty roster and adding to a full roster.
School ID: 7700006186
Contact: igupta@scu.edu
*/

#include <cstddef>
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <limits>
#include <fstream>
#include "roster.h"

using namespace std;
using namespace iguptaLab4;

// Test code for class roster
// Input file: <CMD> [ID] [FIRST LAST]
// CMD : A | X | L
// ID: 7-digit unsigned integer
// FIRST, LAST: string
int main() {
	Roster r;
	int id;
	string cmd, first, last;

	clock_t begin = clock();

	// Read cmd first, then branch accordingly
	while (cin >> cmd) {
		if (cmd == "A") {
			// your code to insert 
			cin >> id >> first >> last;
			if (cin.fail() || id < 1000000 || id > 9999999) { 
				cout << "Error - Invalid data format" << endl;
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			} else {
				Student s(id, first, last);
				cout << "Calling insert function" << endl;
				r.insert(s);
			}
		} 
		else if (cmd == "X") {
			// your code to erase
			cin >> id;
			if (cin.fail() || id < 1000000 || id > 9999999) { 
				cout << "Error - Invalid ID format" << endl;
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			} else {
				cout << "Erasing: " << id << endl; 
				r.erase(id);
			}
		} 
		else if (cmd == "L") {
			// this should just work, if you did your begin/end/next correctly
			if(r.getSize() == 0) {
				cout << "Roster is empty" << endl;
				continue;
			}
			cout << "Printing the roster:" << endl;
            for (auto a = r.begin(); a != nullptr; a = r.next()) {
               cout << *a << endl;  
            }
		} 
		else {
			cout << "Invalid operator character" << endl;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	}

	clock_t stop = clock();
	double time_spent = double(stop - begin) / CLOCKS_PER_SEC;
	std::cout << "Time taken: " << time_spent << " seconds" << std::endl;

	return EXIT_SUCCESS;
}

