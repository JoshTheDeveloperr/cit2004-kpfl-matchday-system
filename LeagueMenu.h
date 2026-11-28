// LeagueMenu.h
// Console interface for the Kingston Premier Football League (KPFL) system.
// Every menu action runs inside a try/catch block so invalid input or broken
// business rules print a clear message and return to the menu.

#ifndef LEAGUEMENU_H
#define LEAGUEMENU_H

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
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

    // ================= 1. Team management =================
    void teamMenu() {
        while (true) {
            title("Team management");
            cout << "1. Register a team" << endl
                 << "2. Update a team" << endl
                 << "3. Search for a team" << endl
                 << "4. Display all teams" << endl
                 << "5. Approve a team (Commissioner)" << endl
                 << "6. Suspend a team (Commissioner)" << endl
                 << "0. Back" << endl;
            int choice = InputHelper::readMenuChoice(0, 6);
            if (choice == 0) return;
            try {
                if (choice == 1) {
                    int regNo = InputHelper::readInt("Registration number: ");
                    string name = InputHelper::readLine("Team name: ");
                    string parish = InputHelper::readChoice("Parish", FootballTeam::validParishes());
                    int squad = InputHelper::readInt("Maximum squad size (11 to 30): ");
                    FootballTeam* team = league.registerTeam(regNo, name, parish, squad);
                    cout << "Team registered with status Pending. The Commissioner must approve it before it can play." << endl;
                    team->display();
                } else if (choice == 2) {
                    int regNo = InputHelper::readInt("Team registration number: ");
                    FootballTeam* team = league.getTeam(regNo);
                    team->display();
                    string name = InputHelper::readLine("New team name: ");
                    string parish = InputHelper::readChoice("New parish", FootballTeam::validParishes());
                    int squad = InputHelper::readInt("New maximum squad size (11 to 30): ");
                    league.updateTeam(regNo, name, parish, squad);
                    cout << "Team updated:" << endl;
                    team->display();
                } else if (choice == 3) {
                    cout << "1. Search by registration number" << endl
                         << "2. Search by team name" << endl;
                    int how = InputHelper::readMenuChoice(1, 2);
                    if (how == 1) {
                        league.getTeam(InputHelper::readInt("Registration number: "))->display();
                    } else {
                        vector<FootballTeam*> found =
                            league.searchTeamsByName(InputHelper::readLine("Name or part of a name: "));
                        if (found.empty()) {
                            cout << "No team found with that name." << endl;
                        }
                        for (size_t i = 0; i < found.size(); i++) {
                            found[i]->display();
                        }
                    }
                } else if (choice == 4) {
                    const vector<FootballTeam*>& teams = league.getTeams();
                    if (teams.empty()) cout << "No teams registered." << endl;
                    for (size_t i = 0; i < teams.size(); i++) teams[i]->display();
                } else if (choice == 5) {
                    FootballTeam* team = league.getTeam(InputHelper::readInt("Team registration number: "));
                    league.getCommissioner().approveTeam(*team);
                    cout << team->getName() << " approved." << endl;
                    team->display();
                } else if (choice == 6) {
                    FootballTeam* team = league.getTeam(InputHelper::readInt("Team registration number: "));
                    league.getCommissioner().suspendTeam(*team);
                    cout << team->getName() << " suspended." << endl;
                    team->display();
                }
            } catch (LeagueException& e) {
                showError(e.what());
            }
        }
    }

    // ================= 2. Players and coaches =================
    void personnelMenu() {
        while (true) {
            title("Players and coaches");
            cout << "1. Add a new player to a team" << endl
                 << "2. Update a player" << endl
                 << "3. Release a player from a team" << endl
                 << "4. Add a new coach to a team" << endl
                 << "5. Update a coach" << endl
                 << "6. Release a coach from a team" << endl
                 << "7. Display a team's squad and staff" << endl
                 << "8. Display unattached players and coaches" << endl
                 << "0. Back" << endl;
            int choice = InputHelper::readMenuChoice(0, 8);
            if (choice == 0) return;
            try {
                if (choice == 1) {
                    int regNo = InputHelper::readInt("Team registration number: ");
                    league.getTeam(regNo);
                    int id = InputHelper::readInt("Player ID number: ");
                    string name = InputHelper::readLine("Name: ");
                    int age = InputHelper::readInt("Age: ");
                    char gender = InputHelper::readGender("Gender (M/F): ");
                    string position = InputHelper::readChoice("Position", Player::validPositions());
                    int jersey = InputHelper::readInt("Jersey number (1 to 99): ");
                    Player* player = league.addPlayer(regNo, id, name, age, gender, position, jersey);
                    cout << "Player added:" << endl;
                    player->display();
                } else if (choice == 2) {
                    Player* player = league.getPlayer(InputHelper::readInt("Player ID number: "));
                    player->display();
                    string position = InputHelper::readChoice("New position", Player::validPositions());
                    int jersey = InputHelper::readInt("New jersey number (1 to 99): ");
                    string status = InputHelper::readChoice("New playing status", Player::validStatuses());
                    league.updatePlayer(player->getIdNumber(), position, jersey, status);
                    cout << "Player updated:" << endl;
                    player->display();
                } else if (choice == 3) {
                    int regNo = InputHelper::readInt("Team registration number: ");
                    int id = InputHelper::readInt("Player ID number: ");
                    league.releasePlayer(regNo, id);
                    cout << "Player " << id << " released from team " << regNo << "." << endl;
                } else if (choice == 4) {
                    int regNo = InputHelper::readInt("Team registration number: ");
                    league.getTeam(regNo);
                    int id = InputHelper::readInt("Coach ID number: ");
                    string name = InputHelper::readLine("Name: ");
                    int age = InputHelper::readInt("Age: ");
                    char gender = InputHelper::readGender("Gender (M/F): ");
                    string qualification = InputHelper::readLine("Qualification: ");
                    string role = InputHelper::readChoice("Coaching role", Coach::validRoles());
                    Coach* coach = league.addCoach(regNo, id, name, age, gender, qualification, role);
                    cout << "Coach added:" << endl;
                    coach->display();
                } else if (choice == 5) {
                    Coach* coach = league.getCoach(InputHelper::readInt("Coach ID number: "));
                    coach->display();
                    string qualification = InputHelper::readLine("New qualification: ");
                    string role = InputHelper::readChoice("New coaching role", Coach::validRoles());
                    league.updateCoach(coach->getIdNumber(), qualification, role);
                    cout << "Coach updated:" << endl;
                    coach->display();
                } else if (choice == 6) {
                    int regNo = InputHelper::readInt("Team registration number: ");
                    int id = InputHelper::readInt("Coach ID number: ");
                    league.releaseCoach(regNo, id);
                    cout << "Coach " << id << " released from team " << regNo << "." << endl;
                } else if (choice == 7) {
                    league.getTeam(InputHelper::readInt("Team registration number: "))->displaySquad();
                } else if (choice == 8) {
                    bool any = false;
                    for (size_t i = 0; i < league.getPlayers().size(); i++) {
                        if (league.getPlayers()[i]->getTeamRegNo() == 0) {
                            league.getPlayers()[i]->display();
                            any = true;
                        }
                    }
                    for (size_t i = 0; i < league.getCoaches().size(); i++) {
                        if (league.getCoaches()[i]->getTeamRegNo() == 0) {
                            league.getCoaches()[i]->display();
                            any = true;
                        }
                    }
                    if (!any) cout << "Everyone is attached to a team." << endl;
                }
            } catch (LeagueException& e) {
                showError(e.what());
            }
        }
    }

    // ================= 3. Stadiums =================
    void stadiumMenu() {
        while (true) {
            title("Stadiums");
            cout << "1. Register a stadium" << endl
                 << "2. Update a stadium (capacity, field condition, ticket price)" << endl
                 << "3. Display all stadiums" << endl
                 << "0. Back" << endl;
            int choice = InputHelper::readMenuChoice(0, 3);
            if (choice == 0) return;
            try {
                if (choice == 1) {
                    int id = InputHelper::readInt("Stadium ID: ");
                    string name = InputHelper::readLine("Stadium name: ");
                    string location = InputHelper::readLine("Location: ");
                    int capacity = InputHelper::readInt("Seating capacity: ");
                    string condition = InputHelper::readChoice("Field condition", Stadium::validConditions());
                    double price = InputHelper::readDouble("Base ticket price, GCT included ($): ");
                    Stadium* stadium = league.registerStadium(id, name, location, capacity, condition, price);
                    cout << "Stadium registered:" << endl;
                    stadium->display();
                } else if (choice == 2) {
                    int id = InputHelper::readInt("Stadium ID: ");
                    Stadium* stadium = league.getStadium(id);
                    stadium->display();
                    int capacity = InputHelper::readInt("New seating capacity: ");
                    string condition = InputHelper::readChoice("New field condition", Stadium::validConditions());
                    double price = InputHelper::readDouble("New base ticket price, GCT included ($): ");
                    league.updateStadium(id, capacity, condition, price);
                    cout << "Stadium updated:" << endl;
                    stadium->display();
                } else if (choice == 3) {
                    const vector<Stadium*>& stadiums = league.getStadiums();
                    if (stadiums.empty()) cout << "No stadiums registered." << endl;
                    for (size_t i = 0; i < stadiums.size(); i++) stadiums[i]->display();
                }
            } catch (LeagueException& e) {
                showError(e.what());
            }
        }
    }

    // ================= 4. Fixtures and officials =================
    void fixtureMenu() {
        while (true) {
            title("Fixtures and officials");
            cout << "1. Register a match official" << endl
                 << "2. Change an official's availability" << endl
                 << "3. Display all match officials" << endl
                 << "4. Schedule a fixture" << endl
                 << "5. Assign an official to a fixture (Commissioner)" << endl
                 << "6. Display all fixtures" << endl
                 << "7. Inspect a fixture (Commissioner)" << endl
                 << "0. Back" << endl;
            int choice = InputHelper::readMenuChoice(0, 7);
            if (choice == 0) return;
            try {
                if (choice == 1) {
                    int id = InputHelper::readInt("Official ID number: ");
                    string name = InputHelper::readLine("Name: ");
                    int age = InputHelper::readInt("Age: ");
                    char gender = InputHelper::readGender("Gender (M/F): ");
                    string role = InputHelper::readChoice("Officiating role", MatchOfficial::validRoles());
                    string rank = InputHelper::readChoice("Rank", MatchOfficial::validRanks());
                    MatchOfficial* official = league.registerOfficial(id, name, age, gender, role, rank);
                    cout << "Official registered:" << endl;
                    official->display();
                } else if (choice == 2) {
                    MatchOfficial* official = league.getOfficial(InputHelper::readInt("Official ID number: "));
                    bool available = InputHelper::readYesNo("Is " + official->getName() + " available? (Y/N): ");
                    official->setAvailable(available);
                    official->display();
                } else if (choice == 3) {
                    const vector<MatchOfficial*>& officials = league.getOfficials();
                    if (officials.empty()) cout << "No officials registered." << endl;
                    for (size_t i = 0; i < officials.size(); i++) officials[i]->display();
                } else if (choice == 4) {
                    int home = InputHelper::readInt("Home team registration number: ");
                    int away = InputHelper::readInt("Away team registration number: ");
                    int stadiumId = InputHelper::readInt("Stadium ID: ");
                    string date = InputHelper::readLine("Date (YYYY-MM-DD): ");
                    string time = InputHelper::readLine("Kick-off time (HH:MM, 24-hour): ");
                    Fixture* fixture = league.createFixture(home, away, stadiumId, date, time);
                    cout << "Fixture created:" << endl;
                    fixture->display();
                } else if (choice == 5) {
                    int fixtureId = InputHelper::readInt("Fixture ID: ");
                    int officialId = InputHelper::readInt("Official ID number: ");
                    league.assignOfficial(fixtureId, officialId);
                    cout << "Official assigned:" << endl;
                    league.getFixture(fixtureId)->display();
                } else if (choice == 6) {
                    const vector<Fixture*>& fixtures = league.getFixtures();
                    if (fixtures.empty()) cout << "No fixtures scheduled." << endl;
                    for (size_t i = 0; i < fixtures.size(); i++) fixtures[i]->display();
                } else if (choice == 7) {
                    Fixture* fixture = league.getFixture(InputHelper::readInt("Fixture ID: "));
                    league.getCommissioner().inspectFixture(*fixture);
                }
            } catch (LeagueException& e) {
                showError(e.what());
            }
        }
    }

    // ================= 5. Results and standings =================
    void resultsMenu() {
        while (true) {
            title("Results and standings");
            cout << "1. Record or correct a result" << endl
                 << "2. Complete a fixture (updates the standings)" << endl
                 << "3. Credit goals to a player" << endl
                 << "4. View league standings" << endl
                 << "0. Back" << endl;
            int choice = InputHelper::readMenuChoice(0, 4);
            if (choice == 0) return;
            try {
                if (choice == 1) {
                    Fixture* fixture = league.getFixture(InputHelper::readInt("Fixture ID: "));
                    fixture->display();
                    int home = InputHelper::readInt(fixture->getHomeTeam()->getName() + " goals: ");
                    int away = InputHelper::readInt(fixture->getAwayTeam()->getName() + " goals: ");
                    league.recordResult(fixture->getFixtureId(), home, away);
                    cout << "Result recorded: "
                         << fixture->getResult().describe(fixture->getHomeTeam()->getName(),
                                                          fixture->getAwayTeam()->getName()) << endl;
                    cout << "Choose \"Complete a fixture\" to confirm it and update the standings." << endl;
                } else if (choice == 2) {
                    int fixtureId = InputHelper::readInt("Fixture ID: ");
                    league.completeFixture(fixtureId);
                    Fixture* fixture = league.getFixture(fixtureId);
                    cout << "Fixture " << fixtureId << " completed: "
                         << fixture->getResult().describe(fixture->getHomeTeam()->getName(),
                                                          fixture->getAwayTeam()->getName()) << endl;
                } else if (choice == 3) {
                    int playerId = InputHelper::readInt("Player ID number: ");
                    int goals = InputHelper::readInt("Goals to credit: ");
                    league.creditGoals(playerId, goals);
                    league.getPlayer(playerId)->display();
                } else if (choice == 4) {
                    ReportGenerator::standings(league);
                }
            } catch (LeagueException& e) {
                showError(e.what());
            }
        }
    }

    // ================= 6. Ticket sales =================
    void ticketMenu() {
        while (true) {
            title("Ticket sales");
            cout << "1. Sell tickets for a fixture" << endl
                 << "2. Display all tickets sold" << endl
                 << "3. Display all spectators" << endl
                 << "0. Back" << endl;
            int choice = InputHelper::readMenuChoice(0, 3);
            if (choice == 0) return;
            try {
                if (choice == 1) {
                    sellTickets();
                } else if (choice == 2) {
                    const vector<Ticket*>& tickets = league.getTickets();
                    if (tickets.empty()) cout << "No tickets sold yet." << endl;
                    for (size_t i = 0; i < tickets.size(); i++) tickets[i]->display();
                } else if (choice == 3) {
                    const vector<Spectator*>& spectators = league.getSpectators();
                    if (spectators.empty()) cout << "No spectators registered." << endl;
                    for (size_t i = 0; i < spectators.size(); i++) spectators[i]->display();
                }
            } catch (LeagueException& e) {
                showError(e.what());
            }
        }
    }

    void sellTickets() {
        Fixture* fixture = league.getFixture(InputHelper::readInt("Fixture ID: "));
        fixture->display();
        cout << "Base ticket price: $" << fixed << setprecision(2)
             << fixture->getStadium()->getTicketPrice()
             << " (VIP is twice the base price; prices include 15% GCT)." << endl;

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
        double priceTotal = league.quoteTickets(fixture->getFixtureId(), category, quantity);

        double subtotal, gct, total;
        TaxCalculator::calculateBill(priceTotal, subtotal, gct, total);
        cout << fixed << setprecision(2) << "Subtotal $" << subtotal << " | GCT $" << gct
             << " | Total $" << total << endl;

        double payment = InputHelper::readDouble("Amount paid ($): ");
        double change = league.sellTickets(fixture->getFixtureId(), spectator->getIdNumber(),
                                           category, quantity, payment);
        cout << quantity << " " << category << " ticket(s) issued to " << spectator->getName()
             << ". Change: $" << fixed << setprecision(2) << change << endl;
        cout << "Seats remaining: " << fixture->getSeatsRemaining() << endl;
    }

    // ================= 7. Stadium shop =================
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
                        cout << "Read directly from byte " << (code - 1) * sizeof(ProductRecord)
                             << " of " << data.getProductsFile() << ":" << endl;
                        cout << "Code " << record.code << " | " << record.name << " | Type "
                             << (record.type == 'M' ? "Merchandise" : "Food/Beverage") << " | $"
                             << fixed << setprecision(2) << record.price << " | Stock " << record.stock << endl;
                        cout << "(The file holds the last saved values.)" << endl;
                    } else {
                        cout << "Slot " << code << " of the products file is empty." << endl;
                    }
                }
            } catch (LeagueException& e) {
                showError(e.what());
            } catch (runtime_error& e) {
                showError(string("File error: ") + e.what());
            }
        }
    }

    void addProduct() {
        int code = InputHelper::readInt("Product code (1 to 100): ");
        if (league.getShop().findProduct(code) != nullptr) {
            throw DuplicateRecordException("product code " + to_string(code) + " is already in use.");
        }
        cout << "1. Merchandise" << endl << "2. Food or beverage" << endl;
        int kind = InputHelper::readMenuChoice(1, 2);
        string name = InputHelper::readLine("Product name: ");
        double price = InputHelper::readDouble("Price, GCT included ($): ");
        int stock = InputHelper::readInt("Starting stock: ");

        Product* product = nullptr;
        if (kind == 1) {
            string cat = InputHelper::readChoice("Category", Merchandise::merchCategories());
            string sz = InputHelper::readChoice("Size", Merchandise::merchSizes());
            product = new Merchandise(code, name, price, stock, cat, sz);
        } else {
            bool isBev = InputHelper::readYesNo("Is it a beverage? (Y/N): ");
            string serving = InputHelper::readLine("Serving size (for example 500 ml or 1 patty): ");
            product = new FoodItem(code, name, price, stock, isBev ? 'B' : 'F', serving);
        }
        try {
            league.getShop().addProduct(product);
        } catch (LeagueException&) {
            delete product;
            throw;
        }
        cout << "Product added:" << endl;
        product->display();
    }

    void runTransaction() {
        StadiumShop& shop = league.getShop();
        shop.cancelTransaction();
        while (true) {
            cout << endl << "Basket:" << endl;
            if (shop.cartIsEmpty()) {
                cout << "  (empty)" << endl;
            }
            const vector<CustCart>& cart = shop.getCart();
            for (size_t i = 0; i < cart.size(); i++) {
                cout << "  " << cart[i].product->getName() << " x" << cart[i].quantity << endl;
            }
            double subtotal, gct, total;
            shop.calculateCartBill(subtotal, gct, total);
            cout << fixed << setprecision(2) << "  Subtotal $" << subtotal << " | GCT $" << gct
                 << " | Total $" << total << endl;

            cout << "1. Add an item" << endl
                 << "2. Pay and complete the sale" << endl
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
            } catch (LeagueException& e) {
                showError(e.what());
            }
        }
    }

    // ================= 8. Reports =================
    void reportsMenu() {
        while (true) {
            title("Management reports");
            cout << "1. League standings" << endl
                 << "2. Fixture schedule" << endl
                 << "3. Ticket sales and attendance" << endl
                 << "4. Stadium shop sales summary" << endl
                 << "5. Team squad list" << endl
                 << "6. Top scorers" << endl
                 << "7. People directory" << endl
                 << "0. Back" << endl;
            int choice = InputHelper::readMenuChoice(0, 7);
            if (choice == 0) return;
            try {
                if (choice == 1) ReportGenerator::standings(league);
                else if (choice == 2) ReportGenerator::fixtureSchedule(league);
                else if (choice == 3) ReportGenerator::ticketSales(league);
                else if (choice == 4) ReportGenerator::shopSales(league);
                else if (choice == 5) ReportGenerator::teamSquad(league, InputHelper::readInt("Team registration number: "));
                else if (choice == 6) ReportGenerator::topScorers(league);
                else if (choice == 7) ReportGenerator::peopleDirectory(league);
            } catch (LeagueException& e) {
                showError(e.what());
            }
        }
    }

    // ================= 9. Data management =================
    void dataMenu() {
        while (true) {
            title("Data management");
            cout << "1. Save now" << endl
                 << "2. Reload from the saved files (unsaved changes are lost)" << endl
                 << "3. Load the sample data (replaces the current data)" << endl
                 << "0. Back" << endl;
            int choice = InputHelper::readMenuChoice(0, 3);
            if (choice == 0) return;
            try {
                if (choice == 1) {
                    data.saveAll(league);
                } else if (choice == 2) {
                    if (InputHelper::readYesNo("Discard unsaved changes and reload from files? (Y/N): ")) {
                        data.loadAll(league);
                    }
                } else if (choice == 3) {
                    if (InputHelper::readYesNo("Replace current data with sample data? (Y/N): ")) {
                        SampleData::load(league);
                    }
                }
            } catch (LeagueException& e) {
                showError(e.what());
            } catch (exception& e) {
                showError(string("Data error: ") + e.what());
            }
        }
    }

public:
    LeagueMenu(FootballLeague& l, DataManager& d) : league(l), data(d) {}

    void run() {
        while (true) {
            title("Kingston Premier Football League - Main Menu");
            cout << "1. Team management" << endl
                 << "2. Players and coaches" << endl
                 << "3. Stadiums" << endl
                 << "4. Fixtures and officials" << endl
                 << "5. Results and standings" << endl
                 << "6. Ticket sales" << endl
                 << "7. Stadium shop" << endl
                 << "8. Reports" << endl
                 << "9. Data management" << endl
                 << "0. Save and exit" << endl;
            int choice = InputHelper::readMenuChoice(0, 9);
            try {
                if (choice == 0) {
                    data.saveAll(league);
                    cout << "Goodbye!" << endl;
                    return;
                } else if (choice == 1) teamMenu();
                else if (choice == 2) personnelMenu();
                else if (choice == 3) stadiumMenu();
                else if (choice == 4) fixtureMenu();
                else if (choice == 5) resultsMenu();
                else if (choice == 6) ticketMenu();
                else if (choice == 7) shopMenu();
                else if (choice == 8) reportsMenu();
                else if (choice == 9) dataMenu();
            } catch (exception& e) {
                showError(string("Unexpected error: ") + e.what());
            }
        }
    }
};

#endif
