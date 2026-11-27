#ifndef COACH_H
#define COACH_H

#include "Person.h"
#include <iostream>

using namespace std;

class Coach : public Person {
private:
	string qualification;
	string coachingRole;
	string teamAssignment;
public:
	Coach() : Person() {
		qualification = "";
		coachingRole = "";
		teamAssignment = "";
	}

	Coach(int id, string n, int a, string g, string qual, string role, string team) : Person(id, n, a, g) {
		qualification = qual;
		coachingRole = role;
		teamAssignment = team;
	}

	string getQualification() const { 
		return qualification; 
	}
	string getCoachingRole() const { 
		return coachingRole; 
	}
	string getTeamAssignment() const { 
		return teamAssignment; 
	}

	void display() override {
		cout << "\nCoach Infomration: \n";
		cout << "\nCoach ID: " << ID;
		cout << "\nName: " << name;
		cout << "\nAge: " << age;
		cout << "\nGender: " << gender;
		cout << "\nQualification: " << qualification;
		cout << "\nCoaching Role: " << coachingRole;
		cout << "\nTeam Assignment: " << teamAssignment;
	}
};

#endif