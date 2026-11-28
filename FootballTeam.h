#ifndef FOOTBALLTEAM_H
#define FOOTBALLTEAM_H

#include <string>
#include <iostream>
#include <vector>
#include <algorithm>

#include "Player.h"
#include "Coach.h"
#include "Exceptions.h"
#include "Validator.h"

using namespace std;

class FootballTeam {
private:
	int registrationNumber;
	string TeamName;
	string Parish;
	int squadSize;
	string leagueStatus;
	int points;
	// league record (updated by recordMatch)
	int played = 0;
	int won = 0;
	int drawn = 0;
	int lost = 0;
	int goalsFor = 0;
	int goalsAgainst = 0;
	vector<Player*> players;
	vector<Coach*> coaches;
public:
	static vector<string> validParishes() {
		return { "Kingston", "St. Andrew", "St. Catherine", "Clarendon", "Manchester", 
		         "St. Elizabeth", "Westmoreland", "Hanover", "St. James", "Trelawny", 
		         "St. Ann", "St. Mary", "Portland", "St. Thomas" };
	}

	static vector<string> validStatuses() {
		return { "Pending", "Active", "Suspended" };
	}

	FootballTeam() {
		registrationNumber = 0;
		TeamName = "";
		Parish = "";
		squadSize = 0;
		leagueStatus = "";
		points = 0;
	}
	// A new team starts as "Pending" until the commissioner approves it.
	FootballTeam(int regNo, string n, string par, int squad) {
		registrationNumber = regNo;
		TeamName = n;
		Parish = par;
		squadSize = squad;
		leagueStatus = "Pending";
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

	int getPlayed() const { return played; }
	int getWon() const { return won; }
	int getDrawn() const { return drawn; }
	int getLost() const { return lost; }
	int getGoalsFor() const { return goalsFor; }
	int getGoalsAgainst() const { return goalsAgainst; }
	int getGoalDifference() const { return goalsFor - goalsAgainst; }

	const vector<Player*>& getPlayers() const { return players; }
	const vector<Coach*>& getCoaches() const { return coaches; }

	void setName(string n) {
		TeamName = n;
	}

	void setParish(string p) {
		Parish = p;
	}

	void setSquadSize(int s) {
		if (s < 1) {
			throw InvalidDataException("Squad size must be at least 1.");
		}
		if (s < (int)players.size()) {
			throw InvalidDataException("Squad size cannot be less than the " + to_string(players.size()) +
				" players already on the team.");
		}
		squadSize = s;
	}

	void setLeagueStatus(string status) {
		Validator::requireOneOf(status, validStatuses(), "League status");
		leagueStatus = status;
	}

	bool isEligibleForFixtures() const {
		return leagueStatus == "Active";
	}

	void restoreStandings(int p, int w, int d, int l, int gf, int ga, int pts) {
		if (p < 0 || w < 0 || d < 0 || l < 0 || gf < 0 || ga < 0 || pts < 0) {
			throw NegativeValueException("Standings values cannot be negative.");
		}
		played = p;
		won = w;
		drawn = d;
		lost = l;
		goalsFor = gf;
		goalsAgainst = ga;
		points = pts;
	}

	void recordMatch(int goalsScored, int goalsConceded) {
		played++;
		goalsFor += goalsScored;
		goalsAgainst += goalsConceded;
		if (goalsScored > goalsConceded) {
			won++;
			points += 3; // Win
		} else if (goalsScored == goalsConceded) {
			drawn++;
			points += 1; // Draw
		} else {
			lost++;      // Loss adds 0 points
		}
	}

	bool isJerseyTaken(int jerseyNumber, int excludePlayerId = 0) const {
		for (size_t i = 0; i < players.size(); i++) {
			if (players[i]->getJerseyNumber() == jerseyNumber && players[i]->getIdNumber() != excludePlayerId) {
				return true;
			}
		}
		return false;
	}

	bool addPlayer(Player* player) {
		if ((int)players.size() >= squadSize) {
			throw InvalidDataException(TeamName + "'s squad is full (" + to_string(squadSize) + " players).");
		}
		if (isJerseyTaken(player->getJerseyNumber(), player->getIdNumber())) {
			throw DuplicateRecordException("jersey number " + to_string(player->getJerseyNumber()) +
				" is already taken in " + TeamName + "'s squad.");
		}
		player->setTeamRegNo(registrationNumber);
		players.push_back(player);
		return true;
	}

	void removePlayer(int playerId) {
		for (size_t i = 0; i < players.size(); i++) {
			if (players[i]->getIdNumber() == playerId) {
				players[i]->setTeamRegNo(0);
				players.erase(players.begin() + i);
				return;
			}
		}
		throw RecordNotFoundException("player " + to_string(playerId) + " is not on " + TeamName + ".");
	}

	bool addCoach(Coach* coach) {
		for (size_t i = 0; i < coaches.size(); i++) {
			if (coaches[i]->getIdNumber() == coach->getIdNumber()) {
				throw DuplicateRecordException("coach " + to_string(coach->getIdNumber()) + " is already on " + TeamName + ".");
			}
		}
		coach->setTeamRegNo(registrationNumber);
		coach->setTeamAssignment(TeamName);
		coaches.push_back(coach);
		return true;
	}

	void removeCoach(int coachId) {
		for (size_t i = 0; i < coaches.size(); i++) {
			if (coaches[i]->getIdNumber() == coachId) {
				coaches[i]->setTeamRegNo(0);
				coaches[i]->setTeamAssignment("");
				coaches.erase(coaches.begin() + i);
				return;
			}
		}
		throw RecordNotFoundException("coach " + to_string(coachId) + " is not on " + TeamName + ".");
	}

	// One line for the team file: reg|name|parish|squad|status|played|won|drawn|lost|gf|ga|points
	string toRecord() const {
		return to_string(registrationNumber) + "|" + TeamName + "|" + Parish + "|" + to_string(squadSize) + "|" +
			leagueStatus + "|" + to_string(played) + "|" + to_string(won) + "|" + to_string(drawn) + "|" +
			to_string(lost) + "|" + to_string(goalsFor) + "|" + to_string(goalsAgainst) + "|" + to_string(points);
	}

	void display() const {
		cout << "\nTeam: " << TeamName;
		cout << "\nTeam Registration: " << registrationNumber;
		cout << "\nParish: " << Parish;
		cout << "\nStatus: " << leagueStatus;
		cout << "\nPoints: " << points;
	}

	// Shows the team with its players and coaches.
	void displaySquad() const {
		display();
		cout << "\nSquad: " << players.size() << " of " << squadSize << " players\n";
		if (players.empty()) {
			cout << "No players on this team.\n";
		}
		for (size_t i = 0; i < players.size(); i++) {
			players[i]->display();
			cout << endl;
		}
		if (coaches.empty()) {
			cout << "No coaches on this team.\n";
		}
		for (size_t i = 0; i < coaches.size(); i++) {
			coaches[i]->display();
			cout << endl;
		}
	}
};

#endif
