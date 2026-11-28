#ifndef FOOTBALLTEAM_H
#define FOOTBALLTEAM_H

#include <string>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Player;

class FootballTeam {
private:
	int registrationNumber;
	string TeamName;
	string Parish;
	int squadSize;
	string leagueStatus;
	int points;
	vector<Player*> players;
public:
	static vector<string> validParishes() {
		return { "Kingston", "St. Andrew", "St. Catherine", "Clarendon", "Manchester", 
		         "St. Elizabeth", "Westmoreland", "Hanover", "St. James", "Trelawny", 
		         "St. Ann", "St. Mary", "Portland", "St. Thomas" };
	}

	FootballTeam() {
		registrationNumber = 0;
		TeamName = "";
		Parish = "";
		squadSize = 0;
		leagueStatus = "";
		points = 0;
	}
	FootballTeam(int regNo, string n, string par, int squad) {
		registrationNumber = regNo;
		TeamName = n;
		Parish = par;
		squadSize = squad;
		leagueStatus = "Active";
		points = 0;
	}

	//overloaded constructor
	FootballTeam(int regNo, string n, string par, int squad, string status) {
		registrationNumber = regNo;
		TeamName = n;
		Parish = par;
		squadSize = squad;
		leagueStatus = status;
		points = 0;
	}

	int getRegNumber() const { 
		return registrationNumber; 
	}

	int getRegistrationNumber() const { 
		return registrationNumber; 
	}

	string getTeamName() const {
		return TeamName;
	}

	string getName() const {
		return TeamName;
	}

	string getParish() const { 
		return Parish; 
	}

	int getSquadSize() const { 
		return squadSize; 
	}

	string getLeagueStatus() const {
		return leagueStatus;
	}

	int getPoints() const {
		return points;
	}

	void setName(string n) {
		TeamName = n;
	}

	void setParish(string p) {
		Parish = p;
	}

	void setSquadSize(int s) {
		squadSize = s;
	}

void recordMatch(int goalsFor, int goalsAgainst) {
		if (goalsFor > goalsAgainst) {
			points += 3; // Win
		} else if (goalsFor == goalsAgainst) {
			points += 1; // Draw
		}
		// Loss adds 0 points
	}

	bool isJerseyTaken(int jerseyNumber) const;
	bool addPlayer(Player* player);

	void display() const {
		cout << "\nTeam: " << TeamName;
		cout << "\nTeam Registration: " << registrationNumber;
		cout << "\nParish: " << Parish;
		cout << "\nStatus: " << leagueStatus;
		cout << "\nPoints: " << points;
	}
};

#endif
