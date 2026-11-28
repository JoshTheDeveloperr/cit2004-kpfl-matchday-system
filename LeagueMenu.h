#ifndef LEAGUEMENU_H
#define LEAGUEMENU_H

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include "Person.h"
#include "Player.h"
#include "Coach.h"
#include "FootballTeam.H"
#include "LeagueCommissioner.h"
#include "FootballLeague.h"
#include "DataManager.h"
#include "ReportGenerator.h"
#include "SampleData.h"
#include "InputHelper.h"
#include "Merchandise.h"
#include "FoodItem.h"
using namespace std;

class LeagueMenu {
private:
    FootballLeague& league;
    DataManager& data;

    static void showError(const string& message) {
        cout << "*** " << message << endl;
    }

    static void title(const string& text) {
        cout << endl << "---- " << text << " ----" << endl;
    }

    //Squad Menu
static void searchTeam(FootballTeam teams[], int size, string searchName) {
        bool found = false;
        for (int i = 0; i < size; i++) {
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
    }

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
    }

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

        FootballTeam team1(1001, "Barbican", "Kingston", 22, "Active");
        cout << "\nTest T01: Team Registration - " << team1.getTeamName() << " registered successfully.\n";

        Player p1(201, "Markel Johnson", 21, "Male", "Forward", 13, 3, "Active");
        cout << "\nTest T02: Player Registration - " << p1.getName() << " registered successfully.\n";

        Coach c1(301, "John Smith", 45, "Male", "Pro License", "Head Coach", "Barbican");
        cout << "\nTest T03: Coach Registration - " << c1.getName() << " registered successfully.\n";

        FootballTeam leagueTeams[2] = { team1, FootballTeam(1002, "Waterhouse", "Kingston", 20, "Active") };
        cout << "\nTest T04: Searching Team Facility: ";
        searchTeam(leagueTeams, 2, "Waterhouse");
        cout << "Test T04: Team Search completed Successfully.\n";

        cout << "\nTest T05: Team Status Validation: ";
        if (team1.getLeagueStatus() == "Active") {
            cout << "\nTeam " << team1.getTeamName() << " status is correctly tracked as: " << team1.getLeagueStatus() << ".\n";
        } else {
            cout << "\nTeam status check failed.\n";
        }

        cout << "\nTest T06: Polymorphic Display using Person Pointers: \n";
        Person* ptr;
        ptr = &p1;
        ptr->display();

        ptr = &c1;
        ptr->display();
        cout << "Test T06: Polymorphism Displayed Successfully.\n";

        LeagueCommissioner commish(401, "Marcus Garvey", 52, "Male", "Headquarters Kingston", 5);
        cout << "\nTest T07: League Commissioner Registration - " << commish.getName() << " completed successfully.\n";
        commish.approveTeamRegistration(team1);
    }

    void squadMenu() {
        FootballTeam teamList[100];
        Player playerList[100];
        Coach coachList[100];

        int teamCount = 0;
        int playerCount = 0;
        int coachCount = 0;

        loadData(teamList, teamCount, playerList, playerCount, coachList, coachCount);

        while (true) {
            title("Squad and Personnel Menu");
            cout << "1. Register New Team\n"
                 << "2. Register New Player\n"
                 << "3. Register New Coach\n"
                 << "4. View Team Roster\n"
                 << "5. Search for a Team/Player/Coach\n"
                 << "6. Run Tests\n"
                 << "0. Back\n";
            
            int choice = InputHelper::readMenuChoice(0, 6);
            if (choice == 0) return;

            try {
                if (choice == 1) {
                    if (teamCount < 100) {
                        int regNo = InputHelper::readInt("Registration Number: ");
                        string name = InputHelper::readLine("Team Name: ");
                        string parish = InputHelper::readLine("Parish: ");
                        int squad = InputHelper::readInt("Squad Size: ");
                        string status = InputHelper::readLine("League Status (Active/Suspended): ");

                        teamList[teamCount] = FootballTeam(regNo, name, parish, squad, status);
                        teamCount++;
                        saveData(teamList, teamCount, playerList, playerCount, coachList, coachCount);
                        cout << "Team '" << name << "' registered successfully!\n";
                    } else {
                        showError("Team list is full.");
                    }
                } else if (choice == 2) {
                    if (playerCount < 100) {
                        int id = InputHelper::readInt("Player ID: ");
                        string name = InputHelper::readLine("Name: ");
                        int age = InputHelper::readInt("Age: ");
                        string gender = InputHelper::readLine("Gender: ");
                        string position = InputHelper::readLine("Position: ");
                        int jersey = InputHelper::readInt("Jersey Number: ");
                        int goals = InputHelper::readInt("Goals: ");
                        string status = InputHelper::readLine("Playing Status (Active/Injured): ");

                        playerList[playerCount] = Player(id, name, age, gender, position, jersey, goals, status);
                        playerCount++;
                        saveData(teamList, teamCount, playerList, playerCount, coachList, coachCount);
                        cout << "Player '" << name << "' registered successfully!\n";
                    } else {
                        showError("Player storage is full.");
                    }
                } else if (choice == 3) {
                    if (coachCount < 100) {
                        int id = InputHelper::readInt("Coach ID: ");
                        string name = InputHelper::readLine("Name: ");
                        int age = InputHelper::readInt("Age: ");
                        string gender = InputHelper::readLine("Gender: ");
                        string qual = InputHelper::readLine("Qualification: ");
                        string role = InputHelper::readLine("Coaching Role: ");
                        string team = InputHelper::readLine("Team Assignment: ");

                        coachList[coachCount] = Coach(id, name, age, gender, qual, role, team);
                        coachCount++;
                        saveData(teamList, teamCount, playerList, playerCount, coachList, coachCount);
                        cout << "Coach '" << name << "' registered successfully.\n";
                    } else {
                        showError("Coach storage is full.");
                    }
                } else if (choice == 4) {
                    cout << "\n--- League Rosters ---\n";
                    cout << "\nTeams:";
                    if (teamCount == 0) cout << " No teams currently registered.\n";
                    for (int i = 0; i < teamCount; i++) teamList[i].display();

                    cout << "\nPlayers:";
                    if (playerCount == 0) cout << " No players currently registered.\n";
                    for (int i = 0; i < playerCount; i++) playerList[i].display();

                    cout << "\nCoaches:";
                    if (coachCount == 0) cout << " No coaches currently registered.\n";
                    for (int i = 0; i < coachCount; i++) coachList[i].display();
                } else if (choice == 5) {
                    cout << "\n1. Search Team\n2. Search Player\n3. Search Coach\n";
                    int sChoice = InputHelper::readMenuChoice(1, 3);
                    string target = InputHelper::readLine("Enter search name or ID: ");
                    if (sChoice == 1) searchTeam(teamList, teamCount, target);
                    else if (sChoice == 2) searchPlayer(playerList, playerCount, target);
                    else if (sChoice == 3) searchCoach(coachList, coachCount, target);
                } else if (choice == 6) {
                    runTests();
                }
            } catch (const exception& e) {
                showError(e.what());
            }
        }
    }

    //Ticket Menu

void ticketMenu() {
    while (true) {
        title("Ticket sales");
        cout << "1. Sell tickets for a fixture" << endl
             << "2. View seats remaining for a fixture" << endl
             << "3. Display all tickets sold" << endl
             << "0. Back" << endl;
        int choice = InputHelper::readMenuChoice(0, 3);
        if (choice == 0) return;
        try {
            if (choice == 1) {
                sellTickets();
            } else if (choice == 2) {
                Fixture* fixture = league.getFixture(InputHelper::readInt("Fixture ID: "));
                fixture->display();
                cout << "Seats remaining: " << fixture->getSeatsRemaining() << " of "
                     << fixture->getStadium()->getSeatingCapacity() << endl;
            } else if (choice == 3) {
                const vector<Ticket*>& tickets = league.getTickets();
                if (tickets.empty()) cout << "No tickets sold yet." << endl;
                for (size_t i = 0; i < tickets.size(); i++) tickets[i]->display();
            }
        } catch (LeagueException& e) {
            showError(e.what());
        }
    }
}

void sellTickets() {
    Fixture* fixture = league.getFixture(InputHelper::readInt("Fixture ID: "));
    fixture->display();
    double basePrice = fixture->getStadium()->getTicketPrice();
    cout << fixed << setprecision(2) << "Seats remaining: " << fixture->getSeatsRemaining()
         << " | General $" << Ticket::priceFor("General", basePrice)
         << " | VIP $" << Ticket::priceFor("VIP", basePrice) << " (GCT included)" << endl;

    int spectatorId = InputHelper::readInt("Spectator ID number: ");
    Spectator* spectator = league.findSpectator(spectatorId);
    if (spectator == nullptr) {
        cout << "New spectator. Please enter their details." << endl;
        string name = InputHelper::readLine("Name: ");
        int age = InputHelper::readInt("Age: ");
        char gender = InputHelper::readGender("Gender (M/F): ");
        spectator = league.registerSpectator(spectatorId, name, age, gender);
    } else {
        cout << "Spectator: " << spectator->getName() << endl;
    }

    string category = InputHelper::readChoice("Ticket category", Ticket::ticketCategories());
    int quantity = InputHelper::readInt("Number of tickets: ");
    double priceTotal = league.quoteTickets(fixture->getFixtureId(), category, quantity);   // BR4, BR5
    double subtotal, gct, total;
    TaxCalculator::calculateBill(priceTotal, subtotal, gct, total);
    cout << fixed << setprecision(2) << "Subtotal $" << subtotal << " | GCT $" << gct
         << " | Total $" << total << endl;
    double payment = InputHelper::readDouble("Amount paid ($): ");
    double change = league.sellTickets(fixture->getFixtureId(), spectator->getIdNumber(),
                                       category, quantity, payment);   // BR7
    cout << quantity << " " << category << " ticket(s) issued to " << spectator->getName()
         << ". Change: $" << fixed << setprecision(2) << change << endl;
    cout << "Seats remaining: " << fixture->getSeatsRemaining() << endl;
}



    // Stadium Shop

    void shopMenu() {
    StadiumShop& shop = league.getShop();
    while (true) {
        title("Stadium shop");
        cout << "1. Add a product" << endl
             << "2. Restock a product" << endl
             << "3. Change a product's price" << endl
             << "4. View inventory" << endl
             << "5. Start a new transaction" << endl
             << "6. Look up a product in the products file (random access)" << endl
             << "0. Back" << endl;
        int choice = InputHelper::readMenuChoice(0, 6);
        if (choice == 0) return;
        try {
            if (choice == 1) {
                addProduct();
            } else if (choice == 2) {
                int code = InputHelper::readInt("Product code: ");
                int quantity = InputHelper::readInt("Quantity delivered: ");
                shop.restock(code, quantity);
                shop.getProduct(code)->display();
            } else if (choice == 3) {
                int code = InputHelper::readInt("Product code: ");
                double price = InputHelper::readDouble("New price, GCT included ($): ");
                shop.updatePrice(code, price);
                shop.getProduct(code)->display();
            } else if (choice == 4) {
                shop.displayInventory();
            } else if (choice == 5) {
                runTransaction();
            } else if (choice == 6) {
                int code = InputHelper::readInt("Product code (1 to 100): ");
                ProductRecord record;
                if (data.retrieveProductRecord(code, record)) {
                    string type;
                    if (record.type == 'M') {
                        type = "Merchandise";
                    } else if (record.category == 'B') {
                        type = "Beverage";
                    } else {
                        type = "Food";
                    }
                    cout << "Code " << record.code << " | " << record.name << " | Type "
                         << type << " | $"
                         << fixed << setprecision(2) << record.price << " | Stock " << record.stock << endl;
                } else {
                    cout << "Slot " << code << " of the products file is empty." << endl;
                }
            }
        } catch (const LeagueException& e) {
            showError(e.what());
        } catch (const runtime_error& e) {
            showError(string("File error: ") + e.what());
        }
    }
}

void addProduct() {
    int code = InputHelper::readInt("Product code (1 to 100): ");
    if (league.getShop().findProduct(code) != nullptr) {
        throw DuplicateRecordException("The product code " + to_string(code) + " is already in use.");
    }
    cout << "1. Merchandise" << endl << "2. Food or beverage" << endl;
    int kind = InputHelper::readMenuChoice(1, 2);
    string name = InputHelper::readLine("Product name: ");
    double price = InputHelper::readDouble("Price, GCT included ($): ");
    int stock = InputHelper::readInt("Opening stock: ");
    Product* product;
    if (kind == 1) {
        string category = InputHelper::readChoice("Category", Merchandise::merchCategories());
        string size = InputHelper::readChoice("Size", Merchandise::merchSizes());
        product = new Merchandise(code, name, price, stock, category, size);
    } else {
        bool beverage = InputHelper::readYesNo("Is it a beverage? (Y/N): ");
        char category;
        if (beverage) {
            category = 'B';
        } else {
            category = 'F';
        }
        string serving = InputHelper::readLine("Serving size (for example 500 ml): ");
        product = new FoodItem(code, name, price, stock, category, serving);
    }
    league.getShop().addProduct(product);   
    cout << "Product added: ";
    product->display();
}

void runTransaction() {
    StadiumShop& shop = league.getShop();
    shop.cancelTransaction();   // ensures that the cart starts empty
    while (true) {
        cout << endl << "Basket:" << endl;
        if (shop.cartIsEmpty()) {
            cout << "  (empty)" << endl;
        }
        for (const CustCart& item : shop.getCart()) {
            cout << "  " << item.product->getName() << " x" << item.quantity << endl;
        }
        double subtotal, gct, total;
        shop.calculateCartBill(subtotal, gct, total);
        cout << fixed << setprecision(2) << "  Subtotal $" << subtotal << " | GCT $" << gct
             << " | Total $" << total << endl;
        cout << "1. Add an item" << endl << "2. Pay and complete the sale" << endl
             << "0. Cancel the transaction" << endl;
        int choice = InputHelper::readMenuChoice(0, 2);
        if (choice == 0) {
            shop.cancelTransaction();
            cout << "Transaction cancelled. No stock was changed." << endl;
            return;
        }
        try {
            if (choice == 1) {
                int code = InputHelper::readInt("Product code: ");
                int quantity = InputHelper::readInt("Quantity: ");
                shop.addToCart(code, quantity);
            } else {
                double payment = InputHelper::readDouble("Amount paid ($): ");
                double change = shop.checkout(payment);
                cout << "Sale complete. Change due: $" << fixed << setprecision(2) << change << endl;
                return;
            }
        } catch (const LeagueException& e) {
            showError(e.what());
        }
    }
}
public:
    LeagueMenu(FootballLeague& l, DataManager& d) : league(l), data(d) {}

    void run() {
        while (true) {
            title("Kingston Premier Football League - Main Menu");
            cout << "1. Ticket sales" << endl
                 << "2. Stadium shop" << endl
                 << "3. Squad and personnel menu" << endl
                 << "0. Exit" << endl;
            int choice = InputHelper::readMenuChoice(0, 3);
            if (choice == 0) {
                cout << "Exiting system. Goodbye!" << endl;
                return;
            }
            try {
                if (choice == 1) {
                    ticketMenu();
                } else if (choice == 2) {
                    shopMenu();
                } else if (choice == 3) {
                    squadMenu();
                }
            } catch (const LeagueException& e) {
                showError(e.what());
            } catch (const exception& e) {
                showError(e.what());
            }
        }
    }
};

#endif
