#ifndef LEAGUECOMMISSIONER_H
#define LEAGUECOMMISSIONER_H

#include "Person.h"
#include "FootballTeam.h"
#include "Fixture.h"
#include <iostream>

using namespace std;

class LeagueCommissioner : public Person {
private:
	string officeLocation;
	int clearanceLevel;
public:
	LeagueCommissioner() : Person() {
		officeLocation = "";
		clearanceLevel = 0;
	}

	LeagueCommissioner(int id, string n, int a, char g, string office, int clearance) : Person(id, n, a, g) {
		officeLocation = office;
		clearanceLevel = clearance;
	}

	// Short constructor: no office location
	LeagueCommissioner(int id, string n, int a, char g, int clearance) : Person(id, n, a, g) {
		officeLocation = "";
		clearanceLevel = clearance;
	}

	// Gender given as text
	LeagueCommissioner(int id, string n, int a, string g, string office, int clearance) : Person(id, n, a, g) {
		officeLocation = office;
		clearanceLevel = clearance;
	}

	// Approving a team makes it Active so it can be put in fixtures
	void approveTeam(FootballTeam& team) {
		team.setLeagueStatus("Active");
	}

	void suspendTeam(FootballTeam& team) {
		team.setLeagueStatus("Suspended");
	}

	string getRole() const override {
		return "League Commissioner";
	}

	string toRecord() const override {
		return baseRecord() + "|" + officeLocation + "|" + to_string(clearanceLevel);
	}

	void display() const override {
		cout << "\nLeague Commissioner Information: ";
		cout << "\nCommissioner ID: " << ID;
		cout << "\nName: " << name;
		cout << "\nAge: " << age;
		cout << "\nGender: " << gender;
		cout << "\nOffice Location: " << officeLocation;
		cout << "\nClearance Level: " << clearanceLevel;
	}

	
	bool inspectFixture(const Fixture& fixture) const {
		bool ready = true;
		cout << "Inspection of fixture " << fixture.getFixtureId() << " by Commissioner "
			 << getName() << ":" << endl;
		bool teamsOk = fixture.getHomeTeam()->isEligibleForFixtures() &&
					   fixture.getAwayTeam()->isEligibleForFixtures();
		cout << "  Both teams eligible: " << (teamsOk ? "PASS" : "ATTENTION") << endl;
		ready = ready && teamsOk;
		bool fieldOk = fixture.getStadium()->isPlayable();
		cout << "  Field condition (" << fixture.getStadium()->getFieldCondition()
			 << ") is playable: " << (fieldOk ? "PASS" : "ATTENTION") << endl;
		ready = ready && fieldOk;
		bool hasReferee = false;
		const vector<MatchOfficial*>& officials = fixture.getOfficials();
		for (size_t i = 0; i < officials.size(); i++) {
			if (officials[i]->getOfficiatingRole() == "Referee") {
				hasReferee = true;
			}
		}
		cout << "  A referee is assigned: " << (hasReferee ? "PASS" : "ATTENTION") << endl;
		ready = ready && hasReferee;
		cout << "  Result: " << (ready ? "READY TO PLAY" : "NOT READY") << endl;
		return ready;
	}

	void approveTeamRegistration(FootballTeam& team) {
		cout << "\n[Commissioner Action]: Reviewing registration for " << team.getTeamName() << ":";
		if (team.getLeagueStatus() == "Suspended") {
			cout << "\nApproval Denied: Team is currently suspended!";
		}
		else {
			cout << "\nApproval Granted: " << team.getTeamName() << " is officially cleared for the league!";
		}
	}
};

static void searchTeam(FootballTeam teams[], int size, string searchName) {
	bool found = false;
	for (int i = 0; i < size; i++) {
		//This converts depending on whether the user enters an ID number or a Team name
		//therefore allowing the search feature to work whether a user enters '1001' or 'Barbican' for example
		if (teams[i].getTeamName() == searchName || to_string(teams[i].getRegNumber()) == searchName) {
			cout << "\nTeam Found!\n";
			teams[i].display();
			found = true;
			break;
		}
	}
	if (!found) {
		cout << "Team '" << searchName << "' not found in records.\n";
	}
};

#endif