#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <iostream>

using namespace std;

using namespace std;

class Person {
protected:
	int ID;
	string name;
	int age;
	string gender;
public:
	Person() {
		ID = 0;
		name = "";
		age = 0;
		gender = "";
	}

	Person(int id, string n, int a, string g) {
		ID = id;
		name = n;
		age = a;
		gender = g;
	}
	//abstract function
	virtual void display() = 0;

	int getID() const {
		return ID;
	}
	string getName() const {
		return name;
	}

	int getAge() const {
		return age;
	}

	string getGender() const {
		return gender;
	}
};

#endif