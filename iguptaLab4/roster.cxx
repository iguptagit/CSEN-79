/*
CSEN 79 Lab 4: Dynamic Student Roster
Name: Ishika Gupta
Program Description: This program implements the Student and Roster classes. It includes constructors for the student class, and overloads the output operator to display each line of data in the roster. Then, functions for the roster are defined (insert, erase, begin, end, next). 
School ID: 7700006186
Contact: igupta@scu.edu
*/

#include <string>
#include <iostream>
#include <stdexcept>
#include <fstream>
#include "roster.h"

using namespace std;

namespace iguptaLab4 {
	// student class default constructor 
	Student::Student() : id(0), first_name(""), last_name("") {};

	// student class parameterized constructor 
	Student::Student(ID_t n, std::string fn, std::string ln) : id(n), first_name(fn), last_name(ln) {}

	id_t Student::getID() {
		return id;
	}

	// overloading output operator 
	std::ostream& operator<<(std::ostream& os, const Student &t) {
		os << t.id << ", " << t.first_name << " " << t.last_name;
		return os;
	}

	// Roster class default constructor 
	Roster::Roster() : rosterarray(nullptr), size(0), current(-1), capacity(0) {}

	Roster::~Roster() {
		delete[] rosterarray;
	}

	// state your pre-/post-conditions
	// Pre-condition: The ID being inserted should not already exist in the roster, and input format should be valid
	// Post-condition: If the roster had capacity 0 or less than size, new memory will be allocated and given ID, first name, last name will be added to the roster and size incremented. 
	bool Roster::insert(T &rec) {
		if(rosterarray == nullptr) {
			rosterarray = new T[10];
			capacity = 10;
			size = 0;
		}
		if(size >= capacity) {
			try {
				T* temprostarray = new T[capacity + 10];
				for(int i = 0; i < size; i++) {
					temprostarray[i] = rosterarray[i];
				}
				delete[] rosterarray;
				rosterarray = temprostarray;
				capacity+=10;
			} catch (const bad_alloc& e) {
				cout << "Memory could not be allocated" << e.what() << endl;
			}

		}
		for(int i = 0; i < size; i++) {
        if (rosterarray[i].getID() == rec.getID()) {
            cout << "Duplicate ID" << endl;
            return false;
        }
    	}
		cout << "Inserting" << endl;
		rosterarray[size] = rec;
		size++;
		cout << "Size of roster: " << size << endl;
		return true;
	}


	// state your pre-/post-conditions
	// Pre-condition: ID being erased must be valid format, ID must exist in the roster to be deleted, and roster must not be empty 
	// Post-condition: ID will be erased and size of the roster will be decremented
	void Roster::erase(Student::ID_t id) {
		bool found = false;
		if(size == 0) {
			cout << "Roster is empty" << endl;
			return;
		}
		for(int i = 0; i < size; ++i) {
			if(rosterarray[i].getID() == id) {
				found = true;
				rosterarray[i] = rosterarray[size - 1];
				size--;
				cout << "Removed ID " << id << endl;
			}
		}
		if(!found) {cout << "ID: " << id << " not found" << endl;} 
	}

	// rudimentary iterator
	Roster::T* Roster::begin(void) {
		current = 0;
		return rosterarray;
	}

	Roster::T* Roster::end(void) {
		if(size == 0) { // empty roster 
			return nullptr; 
		}
		return rosterarray + size;
	}

	// The next element for interation
	Roster::T* Roster::next(void) {
		if(current < size - 1) {
			current++;
			return rosterarray + current;
		}
		else {
			return nullptr;
		}
	}
}
