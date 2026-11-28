#ifndef COACH_H
#define COACH_H

#include "Person.h"
#include "Exceptions.h"
#include "Validator.h"
#include <iostream>
#include <vector>

using namespace std;

class Coach : public Person {
private:
	string qualification;
	string coachingRole;
	string teamAssignment;
	int teamRegNo; // registration number of the team the coach is on (0 = no team)
public:
	static vector<string> validRoles() {
		return { "Head Coach", "Assistant Coach", "Goalkeeping Coach", "Fitness Coach" };
	}

	Coach() : Person() {
		qualification = "";
		coachingRole = "";
		teamAssignment = "";
		teamRegNo = 0;
	}

	Coach(int id, string n, int a, char g, string qual, string role) : Person(id, n, a, g) {
		qualification = "";
		coachingRole = "";
		teamAssignment = "";
		teamRegNo = 0;
		setQualification(qual);
		setCoachingRole(role);
	}

	// Older constructor (gender as text, team name given)
	Coach(int id, string n, int a, string g, string qual, string role, string team) : Person(id, n, a, g) {
		qualification = qual;
		coachingRole = role;
		teamAssignment = team;
		teamRegNo = 0;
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
	int getTeamRegNo() const {
		return teamRegNo;
	}

	void setQualification(string qual) {
		Validator::requireText(qual, "Qualification");
		qualification = qual;
	}
	void setCoachingRole(string role) {
		Validator::requireOneOf(role, validRoles(), "Coaching role");
		coachingRole = role;
	}
	void setTeamAssignment(string team) {
		teamAssignment = team;
	}
	void setTeamRegNo(int regNo) {
		teamRegNo = regNo;
	}

	string getRole() const override {
		return "Coach";
	}

	string toRecord() const override {
		return baseRecord() + "|" + qualification + "|" + coachingRole + "|" + to_string(teamRegNo);
	}

	void display() const override {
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
