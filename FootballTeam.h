#ifndef FOOTBALLTEAM_H
#define FOOTBALLTEAM_H

#include <string>
#include <iostream>

using namespace std;

class FootballTeam {
private:
	int registrationNumber;
	string TeamName;
	string Parish;
	int squadSize;
	string leagueStatus;
	int points;
public:
	FootballTeam() {
		registrationNumber = 0;
		TeamName = "";
		Parish = "";
		squadSize = 0;
		leagueStatus = "";
		points = 0;
	}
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

void recordMatch(int matchPoints) {
		points += matchPoints;
	}

	void display() const {
		cout << "\nTeam: " << TeamName;
		cout << "\nTeam Registration: " << registrationNumber;
		cout << "\nParish: " << Parish;
		cout << "\nStatus: " << leagueStatus;
		cout << "\nPoints: " << points;
	}
};

#endif
