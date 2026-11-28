#ifndef PLAYER_H
#define PLAYER_H

#include "Person.h"
#include "Exceptions.h"
#include "Validator.h"
#include <iostream>
#include <vector>

using namespace std;

class Player: public Person {
private:
	string position;
	int jerseyNumber;
	int goals;
	string playingStatus;
	int teamRegNo; // registration number of the team the player is on (0 = no team)
public:
	static const int MIN_AGE = 16; // league minimum age (BR6)

	static vector<string> validPositions() {
		return { "Goalkeeper", "Defender", "Midfielder", "Forward" };
	}

	static vector<string> validStatuses() {
		return { "Active", "Injured", "Suspended" };
	}

	Player() : Person() {
		position = "";
		jerseyNumber = 0;
		goals = 0;
		playingStatus = "";
		teamRegNo = 0;
	}

	Player(int id, string n, int a, char g, string pos, int jersey) : Person(id, n, a, g) {
		if (a < MIN_AGE) {
			throw UnderagePlayerException(a, MIN_AGE);
		}
		position = "";
		jerseyNumber = 0;
		goals = 0;
		playingStatus = "Active";
		teamRegNo = 0;
		setPosition(pos);
		setJerseyNumber(jersey);
	}

	Player(int id, string n, int a, string g, string pos, int jerseynum, int goal, string status) : Person(id, n, a, g) {
		position = pos;
		jerseyNumber = jerseynum;
		goals = goal;
		playingStatus = status;
		teamRegNo = 0;
	}

	string getPosition() const { 
		return position; 
	}
	int getJerseyNumber() const { 
		return jerseyNumber; 
	}
	int getGoals() const { 
		return goals; 
	}
	string getPlayingStatus() const { 
		return playingStatus; 
	}
	int getTeamRegNo() const {
		return teamRegNo;
	}

	void setPosition(string pos) {
		Validator::requireOneOf(pos, validPositions(), "Position");
		position = pos;
	}
	void setJerseyNumber(int jersey) {
		if (jersey < 1 || jersey > 99) {
			throw InvalidDataException("Jersey number must be between 1 and 99.");
		}
		jerseyNumber = jersey;
	}
	void setPlayingStatus(string status) {
		Validator::requireOneOf(status, validStatuses(), "Playing status");
		playingStatus = status;
	}
	void setGoals(int g) {
		if (g < 0) {
			throw NegativeValueException("Goals cannot be negative.");
		}
		goals = g;
	}
	void addGoals(int g) {
		if (g < 0) {
			throw NegativeValueException("Goals cannot be negative.");
		}
		goals += g;
	}
	void setTeamRegNo(int regNo) {
		teamRegNo = regNo;
	}

	string getRole() const override {
		return "Player";
	}

	string toRecord() const override {
		return baseRecord() + "|" + position + "|" + to_string(jerseyNumber) + "|" + to_string(goals) + "|" +
			playingStatus + "|" + to_string(teamRegNo);
	}

	void display() const override {
		cout << "\nPlayer Information: \n";
		cout << "\nPlayer ID: " << ID;
		cout << "\nName: " << name;
		cout << "\nPosition: " << position;
		cout << "\nJersey Number: " << jerseyNumber;
		cout << "\nPlaying Status: " << playingStatus;
		cout << "\nGoals: " << goals;
	}
};

#endif
