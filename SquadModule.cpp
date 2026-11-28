//Squad Module

#include <iostream>
#include <string>
#include <fstream>
#include <stdexcept>

#include "Person.h"
#include "Player.h"
#include "Coach.h"
#include "FootballTeam.h"
#include "LeagueCommissioner.h"

using namespace std;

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

static void searchPlayer(Player players[], int size, string searchKey) {
	bool found = false;
	for (int i = 0; i < size; i++) {
		if (players[i].getName() == searchKey || to_string(players[i].getID()) == searchKey) {
			cout << "\nPlayer Found!\n";
			players[i].display();
			found = true;
			break;
		}
	}
	if (!found) { cout << "Player matching '" << searchKey << "' not found.\n"; }
};

static void searchCoach(Coach coaches[], int size, string searchKey) {
	bool found = false;
	for (int i = 0; i < size; i++) {
		if (coaches[i].getName() == searchKey || to_string(coaches[i].getID()) == searchKey) {
			cout << "\nCoach Found!\n";
			coaches[i].display();
			found = true;
			break;
		}
	}
	if (!found) { cout << "Coach matching '" << searchKey << "' not found.\n"; }
}

static void saveData(FootballTeam teams[], int tCount, Player players[], int pCount, Coach coaches[], int cCount) {
	ofstream teamFile("teams_data.txt");
	if (teamFile) {
		teamFile << tCount << endl;
		for (int i = 0; i < tCount; i++) {
			teamFile << teams[i].getRegNumber() << " "
				<< teams[i].getTeamName() << " "
				<< teams[i].getParish() << " "
				<< teams[i].getSquadSize() << " "
				<< teams[i].getLeagueStatus() << endl;
		}
		teamFile.close();
	}

	ofstream playerFile("players_data.txt");
	if (playerFile) {
		playerFile << pCount << endl;
		for (int i = 0; i < pCount; i++) {
			playerFile << players[i].getID() << " "
				<< players[i].getName() << " "
				<< players[i].getAge() << " "
				<< players[i].getGender() << " "
				<< players[i].getPosition() << " "
				<< players[i].getJerseyNumber() << " "
				<< players[i].getGoals() << " "
				<< players[i].getPlayingStatus() << endl;
		}
		playerFile.close();
	}

	ofstream coachFile("coaches_data.txt");
	if (coachFile) {
		coachFile << cCount << endl;
		for (int i = 0; i < cCount; i++) {
			coachFile << coaches[i].getID() << " "
				<< coaches[i].getName() << " "
				<< coaches[i].getAge() << " "
				<< coaches[i].getGender() << " "
				<< coaches[i].getQualification() << " "
				<< coaches[i].getCoachingRole() << " "
				<< coaches[i].getTeamAssignment() << endl;
		}
		coachFile.close();
	}
	cout << "\n[System]: Data successfully saved to files!\n";
}

static void loadData(FootballTeam teams[], int& tCount, Player players[], int& pCount, Coach coaches[], int& cCount) {
	ifstream teamFile("teams_data.txt");
	if (teamFile) {
		teamFile >> tCount;
		for (int i = 0; i < tCount; i++) {
			int regNo, squad;
			string name, parish, status;
			teamFile >> regNo >> name >> parish >> squad >> status;
			teams[i] = FootballTeam(regNo, name, parish, squad, status);
		}
		teamFile.close();
	}

	ifstream playerFile("players_data.txt");
	if (playerFile) {
		playerFile >> pCount;
		for (int i = 0; i < pCount; i++) {
			int id, age, jersey, goals;
			string name, gender, pos, status;
			playerFile >> id >> name >> age >> gender >> pos >> jersey >> goals >> status;
			players[i] = Player(id, name, age, gender, pos, jersey, goals, status);
		}
		playerFile.close();
	}

	ifstream coachFile("coaches_data.txt");
	if (coachFile) {
		coachFile >> cCount;
		for (int i = 0; i < cCount; i++) {
			int id, age;
			string name, gender, qual, role, team;
			coachFile >> id >> name >> age >> gender >> qual >> role >> team;
			coaches[i] = Coach(id, name, age, gender, qual, role, team);
		}
		coachFile.close();
	}
}

static void runTests() {

	cout << "\nTests T01 to T06\n";

	//Test T01: Team Registration
	FootballTeam team1(1001, "Barbican", "Kingston", 22, "Active");
	cout << "\nTest T01: Team Registration - " << team1.getTeamName() << " registered successfully.\n";

	//Test T02: Player Registration
	Player p1(201, "Markel Johnson", 21, "Male", "Forward", 13, 3, "Active");
	cout << "\nTest T02: Player Registration - " << p1.getName() << " registered successfully.\n";

	//Test T03: Coach Registration
	Coach c1(301, "John Smith", 45, "Male", "Pro License", "Head Coach", "Barbican");
	cout << "\nTest T03: Coach Registration - " << c1.getName() << " registered successfully.\n";

	//Test T04: Searching Team by Name or ID
	FootballTeam leagueTeams[2] = { team1, FootballTeam(1002, "Waterhouse", "Kingston", 20, "Active") };
	cout << "\nTest T04: Searching Team Facility: ";
	searchTeam(leagueTeams, 2, "Waterhouse");
	cout << "Test T04: Team Search completed Successfully.\n";

	//Test T05: Validating that Team status is correctly tracked
	cout << "\nTest T05: Team Status Validation: ";
	if (team1.getLeagueStatus() == "Active") {
		cout << "\nTeam " << team1.getTeamName() << " status is correctly tracked as: " << team1.getLeagueStatus() << ".\n";
	}
	else {
		cout << "\nTeam status check failed.\n";
	}

	//Test T06: Invoking polynorphic display() calls through Person Pointers
	cout << "\nTest T06: Polymorphic Display using Person Pointers: \n";
	Person* ptr;


	ptr = &p1;
	ptr->display();

	ptr = &c1;
	ptr->display();

	cout << "Test T06: Polymorphism Displayed Successfully.\n";

	// Test T07: League Commissioner Approval Test
	LeagueCommissioner commish(401, "Marcus Garvey", 52, "Male", "Headquarters Kingston", 5);
	cout << "\nTest T07: League Commissioner Registration - " << commish.getName() << " completed successfully.\n";

	// Testing commissioner team approval business rule
	commish.approveTeamRegistration(team1);
}

static void displaySquadMenu() {
	FootballTeam teamList[100];
	Player playerList[100];
	Coach coachList[100];

	int teamCount = 0;
	int playerCount = 0;
	int coachCount = 0;
	int choice;

	//loads any data saved from files when this function is executed
	loadData(teamList, teamCount, playerList, playerCount, coachList, coachCount);

	do {
		cout << "\n Squad Menu: \n";
		cout << "Choose the number correspending with your choice:\n";
		cout << "1. Register New Team\n";
		cout << "2. Register New Player\n";
		cout << "3. Register New Coach\n";
		cout << "4. View Team Roster\n";
		cout << "5. Search for a Team\n";
		cout << "6. Run Tests\n";
		cout << "7. Return to Main Menu\n";
		cout << "Enter choice: ";
		cin >> choice;

		switch (choice) {
		case 1:
			if (teamCount < 100) {
				int regNo, squad;
				string name, parish, status;

				cout << "\nEnter Team Details: ";
				cout << "\n\nEnter Registration Number: ";
				cin >> regNo;
				cout << "\nEnter Team Name: ";
				cin >> name;
				cout << "\nEnter Parish: ";
				cin >> parish;
				cout << "\nEnter Squad Size: ";
				cin >> squad;
				cout << "\nEnter League Status (Active/Suspended): ";
				cin >> status;

				// Creates the team and store it in the array then adds to the count of registered teams
				teamList[teamCount] = FootballTeam(regNo, name, parish, squad, status);
				teamCount++;

				saveData(teamList, teamCount, playerList, playerCount, coachList, coachCount);

				cout << "Team '" << name << "' registered successfully!\n";
			}
			else {
				cout << "Team list is full. No more teams can be stored.\n";
			}
			break;
		case 2:
			if (playerCount < 100) {
				int id, age, jersey, goals;
				string name, gender, position, status;

				cout << "\nEnter Player Details: \n";
				cout << "Player ID: "; 
				cin >> id;
				cout << "Name: "; 
				cin >> name;
				cout << "Age: "; 
				cin >> age;
				cout << "Gender: "; 
				cin >> gender;
				cout << "Position: "; 
				cin >> position;
				cout << "Jersey Number: "; 
				cin >> jersey;
				cout << "Goals: "; 
				cin >> goals;
				cout << "Playing Status (Active/Injured): "; 
				cin >> status;

				playerList[playerCount] = Player(id, name, age, gender, position, jersey, goals, status);
				playerCount++;

				saveData(teamList, teamCount, playerList, playerCount, coachList, coachCount);

				cout << "Player '" << name << "' registered successfully!\n";
			}
			else {
				cout << "Player storage is full. No more players can be stored.\n";
			}
			break;
		case 3: {
			if (coachCount < 100) {
				int id, age;
				string name, gender, qual, role, team;

				cout << "\nEnter Coach Details: \n";
				cout << "Coach ID: "; 
				cin >> id;
				cout << "Name: "; 
				cin >> name;
				cout << "Age: "; 
				cin >> age;
				cout << "Gender: "; 
				cin >> gender;
				cout << "Qualification: "; 
				cin >> qual;
				cout << "Coaching Role: "; 
				cin >> role;
				cout << "Team Assignment: "; 
				cin >> team;

				coachList[coachCount] = Coach(id, name, age, gender, qual, role, team);
				coachCount++;

				saveData(teamList, teamCount, playerList, playerCount, coachList, coachCount);

				cout << "Coach '" << name << "' registered successfully.\n";
			}
			else { 
				cout << "Coach storage is full. No more coaches can be stored.\n"; }
			break;
		}
		case 4: {
			cout << "League Rosters\n";

			cout << "\nTeams: ";
			if (teamCount == 0) 
				cout << " No teams currently registered.";

			for (int i = 0; i < teamCount; i++) {
				teamList[i].display(); 
			}

			cout << "\nPlayers: ";
			if (playerCount == 0) 
				cout << " No players currently registered.";

			for (int i = 0; i < playerCount; i++) {
				playerList[i].display(); 
			}

			cout << "\nCoaches: ";
			if (coachCount == 0) 
				cout << " No coaches currently registered.";

			for (int i = 0; i < coachCount; i++) {
				coachList[i].display(); 
			}
			break;
		}
		case 5: {
			int searchChoice;
			cout << "\nSearch Menu:\n";
			cout << "1. Search for a Team\n";
			cout << "2. Search for a Player\n";
			cout << "3. Search for a Coach\n";
			cout << "Enter the number corresponding to your search type (1-3): ";
			cin >> searchChoice;

			string searchTarget;

			switch (searchChoice) {
			case 1:
				if (teamCount == 0) { 
					cout << "No teams currently saved.\n"; 
				}
				else {
					cout << "Enter Team Name or Registration number: "; 
					cin >> searchTarget;
					searchTeam(teamList, teamCount, searchTarget);
				}
				break;
			case 2:
				if (playerCount == 0) { 
					cout << "No players currently saved.\n"; 
				}
				else {
					cout << "Enter Player Name or ID: "; 
					cin >> searchTarget;
					searchPlayer(playerList, playerCount, searchTarget);
				}
				break;
			case 3:
				if (coachCount == 0) { 
					cout << "No coaches currently saved.\n"; }
				else {
					cout << "Enter Coach Name or ID: "; 
					cin >> searchTarget;
					searchCoach(coachList, coachCount, searchTarget);
				}
				break;
			default:
				cout << "Invalid search option selected.\n";
			}
			break;
		}
		case 6:
			runTests();
			break;
		case 7:
			cout << "Exiting squad menu.\n";
			break;
		default:
			cout << "Invalid choice. Please enter a choice from 1 to 7.\n";
		}
	} while (choice != 7);
};

int main()
{
	cout << "Jamaican Football League Starting Squad and Personnel\n";

	displaySquadMenu();

	return 0;
}
