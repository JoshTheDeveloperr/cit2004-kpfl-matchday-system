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
	char gender;
public:
	Person() {
		ID = 0;
		name = "";
		age = 0;
		gender = ' ';
	}

	Person(int id, string n, int a, char g) {
		ID = id;
		name = n;
		age = a;
		gender = g;
	}

	// Same as above but gender is given as text (uses the first letter)
	Person(int id, string n, int a, string g) {
		ID = id;
		name = n;
		age = a;
		gender = g.empty() ? ' ' : g[0];
	}

	virtual ~Person() {}

	virtual void display() const = 0;
	virtual string getRole() const = 0;
	virtual string toRecord() const = 0;

	void displayBasic() const {
		cout << ID << " | " << name << " | " << age << " | " << gender;
	}

	string baseRecord() const {
		return to_string(ID) + "|" + name + "|" + to_string(age) + "|" + string(1, gender);
	}

	int getID() const {
		return ID;
	}

	int getIdNumber() const {
		return ID;
	}

	string getName() const {
		return name;
	}

	int getAge() const {
		return age;
	}

	char getGender() const {
		return gender;
	}
};

#endif
