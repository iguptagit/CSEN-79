/*
CSEN 79 Lab 3: Student Roster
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

namespace csen79 {
	// student class default constructor 
	Student::Student() : id(0), first_name(""), last_name("") {};

	// student class parameterized constructor 
	Student::Student(ID_t n, std::string fn, std::string ln) : id(n), first_name(fn), last_name(ln) {}

	// overloading output operator 
	std::ostream& operator<<(std::ostream& os, const Student &t) {
		os << t.id << ", " << t.first_name << " " << t.last_name;
		return os;
	}

	// Roster class default constructor 
	Roster::Roster() : size(0), current(0) {}

	id_t Student::getID() {
		return id;
	}

	// state your pre-/post-conditions
	// Pre-condition: Size of the roster must be less than the capacity, the ID being inserted should not already exist in the roster, and input format should be valid
	// Post-condition: Given ID, first name, last name will be added to the roster and size incremented 
	bool Roster::insert(T &rec) {
		if (size >= CAPACITY) {
        cout << "Roster is full" << endl;
        return false;
    	}
		for (auto a = begin(); a < end(); a = next()) {
        if (a->getID() == rec.getID()) {
            cout << "Duplicate ID" << endl;
            return false;
        }
    	}
		studentdata[size] = rec; 
		cout << "Inserting" << endl;
		size++;
		cout << "Size of roster: " << size << endl;
		return true;
	}


	// state your pre-/post-conditions
	// Pre-condition: ID being erased must be valid format, ID must exist in the roster to be deleted, and roster must not be empty 
	// Post-condition: ID will be erased and size of the roster will be decremented
	void Roster::erase(Student::ID_t id) {
		bool found = false;
		if(size > 0) {
			for(auto a = begin(); a < end(); a = next()) {
				if(a->getID() == id) {
					found = true;
					for (auto b = a+1; b < end(); b = next()) {
						*(b-1) = *b;
					}
					cout << "Erased: " << endl;
					size--;
					break;
				}
			}
			if(!found) cout << "ID not found" << endl;
		}
		else {
			cout << "Roster is empty" << endl;
			return;
		}
	}

	// rudimentary iterator
	Roster::T* Roster::begin(void) {
		current = 0;
		return &studentdata[0];
	}

	Roster::T* Roster::end(void) {
		if(size == 0) {
			return nullptr;
		}
		return &studentdata[size];
	}

	// The next element for interation
	Roster::T* Roster::next(void) {
		if(current < size) {
			return &studentdata[++current];
		}
		cout << "Current > size. Cannot get next";
		return nullptr;
	}
}
