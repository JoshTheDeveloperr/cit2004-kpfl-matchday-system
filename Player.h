#ifndef PLAYER_H
#define PLAYER_H

#include "Person.h"
#include <iostream>

using namespace std;

class Player: public Person {
private:
	string position;
	int jerseyNumber;
	int goals;
	string playingStatus;
public:
	Player() : Person() {
		position = "";
		jerseyNumber = 0;
		goals = 0;
		playingStatus = "";
	}

	Player(int id, string n, int a, string g, string pos, int jerseynum, int goal, string status) : Person(id, n, a, g) {
		position = pos;
		jerseyNumber = jerseynum;
		goals = goal;
		playingStatus = status;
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

	void display() override {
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