/*
CSEN 79 Lab 3: Student Roster
Name: Ishika Gupta
Program Description: This program declares the classes for the roster - Student and Roster class. 
School ID: 7700006186
Contact: igupta@scu.edu
*/

#ifndef ROSTER_H
#define ROSTER_H

using namespace std;

// class declaration for roster
namespace csen79 {
	class Student {
	public:
		using ID_t = unsigned int;	// really should be a 7-digit unsigned int
		Student();
		Student(ID_t n, std::string fn, std::string ln);
		ID_t getID();
	friend std::ostream& operator<<(std::ostream& os, const Student &);
	private:
		ID_t id;
		string first_name, last_name;
	};

	class Roster {
	public:
		using T = Student;
		static const int CAPACITY=30;

		int getSize() {
			return Roster::size;
		}

		Roster();

		bool insert(T &);
		void erase(Student::ID_t);

		T* begin(void);
		T* end(void);
		T* next(void);
	private:
		T studentdata[CAPACITY];
		int size; 
		int current;
		int insert_index;
	};
}
#endif // ROSTER_H