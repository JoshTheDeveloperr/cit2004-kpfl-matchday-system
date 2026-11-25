// ReportGenerator.h
// Joshua - this class has all the reports for the League Commissioner.
//
// 1. League standings (the league table)
// 2. Fixture schedule with the stadium and the officials for each match
// 3. Ticket sales and how full each stadium is
// 4. Shop sales summary with the GCT collected and any products that are running low
// 5. Squad list for one team
// 6. Top scorers
// 7. People directory - everybody in the league (this one uses polymorphism)

#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "FootballLeague.h"
using namespace std;

class ReportGenerator {
private:
    // this method prints the title at the top of each report
    static void heading(string title) {
        cout << endl << "==== " << title << " ====" << endl;
    }

    // This method makes a copy of the fixtures list and sorts it by date and time using a bubble sort.
    static vector<Fixture*> fixturesInDateOrder(FootballLeague& league) {
        vector<Fixture*> list = league.getFixtures();
        int count = list.size();
        for (int pass = 0; pass < count - 1; pass++) {
            for (int i = 0; i < count - 1 - pass; i++) {
                if (list[i + 1]->getKickOff() < list[i]->getKickOff()) {
                    // swap them around
                    Fixture* temp = list[i];
                    list[i] = list[i + 1];
                    list[i + 1] = temp;
                }
            }
        }
        return list;
    }

public:
    // Report 1 - the league table. a win is 3 points, a draw is 1 and a loss is 0
    static void standings(FootballLeague& league) {
        heading(league.getLeagueName() + " standings");
        vector<FootballTeam*> table = league.getStandings(); // the league already sorts these out for us
        int count = table.size();
        if (count == 0) {
            cout << "No teams registered." << endl;
            return;
        }

        // column headings. setw makes each column a set width so everything lines up (cool ikr)
        cout << left << setw(4) << "Pos" << setw(24) << "Team" << right << setw(4) << "P" << setw(4) << "W" << setw(4) << "D" << setw(4) << "L" << setw(5) << "GF"
             << setw(5) << "GA" << setw(5) << "GD" << setw(5) << "Pts" << "  Status" << endl;

        for (int i = 0; i < count; i++) {
            FootballTeam* t = table[i];
            cout << left << setw(4) << (i + 1) << setw(24) << t->getName() << right;
            cout << setw(4) << t->getPlayed() << setw(4) << t->getWon() << setw(4) << t->getDrawn();
            cout << setw(4) << t->getLost() << setw(5) << t->getGoalsFor() << setw(5) << t->getGoalsAgainst();
            cout << setw(5) << t->getGoalDifference() << setw(5) << t->getPoints();
            cout << "  " << t->getLeagueStatus() << endl;
        }
        cout << "Ranked by points, then goal difference, then goals scored." << endl;
    }

    // Report 2 - every fixture in the date order
    static void fixtureSchedule(FootballLeague& league) {
        heading("Fixture schedule");
        vector<Fixture*> list = fixturesInDateOrder(league);
        int count = list.size();
        if (count == 0) {
            cout << "No fixtures scheduled." << endl;
            return;
        }

        for (int i = 0; i < count; i++) {
            Fixture* f = list[i];
            cout << "#" << f->getFixtureId() << "  " << f->getKickOff() << "  ";
            cout << f->getHomeTeam()->getName() << " vs " << f->getAwayTeam()->getName();
            cout << "  @ " << f->getStadium()->getName() << "  [" << f->getStatus() << "]";
            // show the score if the match was already played
            if (f->hasResult()) {
                cout << "  " << f->getResult().getHomeGoals() << "-" << f->getResult().getAwayGoals();
            }
            cout << endl;

            // then the officials go on the next line
            cout << "     Officials: ";
            vector<MatchOfficial*> officials = f->getOfficials();
            int numOfficials = officials.size();
            if (numOfficials == 0) {
                cout << "none assigned";
            }
            for (int j = 0; j < numOfficials; j++) {
                if (j > 0) {
                    cout << ", ";
                }
                cout << officials[j]->getName() << " (" << officials[j]->getOfficiatingRole() << ")";
            }
            cout << endl;
        }
    }

    // Report 3 - tickets sold for each fixture compared to how many seats the stadium has
    static void ticketSales(FootballLeague& league) {
        heading("Ticket sales and attendance");
        vector<Fixture*> list = fixturesInDateOrder(league);
        int count = list.size();
        if (count == 0) {
            cout << "No fixtures scheduled." << endl;
            return;
        }

        cout << left << setw(5) << "ID" << setw(40) << "Fixture" << right << setw(9) << "Sold" << setw(10) << "Capacity" << setw(8) << "Full" << setw(14) << "Revenue" << endl;

        int totalSold = 0;
        double totalRevenue = 0.0;
        for (int i = 0; i < count; i++) {
            Fixture* f = list[i];
            double revenue = league.getTicketRevenue(f);
            int capacity = f->getStadium()->getSeatingCapacity();
            double percent = 100.0 * f->getTicketsSold() / capacity;

            string name = f->getHomeTeam()->getName() + " vs " + f->getAwayTeam()->getName();
            if (name.length() > 39) {
                name = name.substr(0, 39); // cut long names short so they dont mess up the table and make it ugly and stuff
            }

            cout << left << setw(5) << f->getFixtureId() << setw(40) << name << right;
            cout << setw(9) << f->getTicketsSold() << setw(10) << capacity;
            cout << setw(7) << fixed << setprecision(1) << percent << "%";
            cout << setw(5) << "$" << setw(9) << setprecision(2) << revenue << endl;

            totalSold = totalSold + f->getTicketsSold();
            totalRevenue = totalRevenue + revenue;
        }

        // ticket prices already include GCT so TaxCalculator splits the total back out into the subtotal and the GCT
        double subtotal, gct, total;
        TaxCalculator::calculateBill(totalRevenue, subtotal, gct, total);
        cout << "Total tickets sold: " << totalSold << endl;
        cout << fixed << setprecision(2);
        cout << "Ticket revenue: $" << total << " (before GCT $" << subtotal << ", GCT $" << gct << ")" << endl;
    }

    // Report 4 - this adds up all the shop sales and then lists any products that are low in stock
    static void shopSales(FootballLeague& league) {
        heading("Stadium shop sales summary");
        vector<SaleRecord> sales = league.getShop().getSales();
        int numSales = sales.size();

        int items = 0;
        double subtotal = 0.0;
        double gct = 0.0;
        double total = 0.0;
        for (int i = 0; i < numSales; i++) {
            items = items + sales[i].itemsSold;
            subtotal = subtotal + sales[i].subtotal;
            gct = gct + sales[i].gct;
            total = total + sales[i].total;
        }

        cout << "Transactions completed: " << numSales << endl;
        cout << "Items sold: " << items << endl;
        cout << fixed << setprecision(2);
        cout << "Sales before GCT: $" << subtotal << endl;
        cout << "GCT collected:    $" << gct << endl;
        cout << "Total takings:    $" << total << endl;

        // low stock means 10 or less left
        cout << "Low stock (10 or fewer left):" << endl;
        vector<Product*> inventory = league.getShop().getInventory();
        int numProducts = inventory.size();
        bool foundLowStock = false;
        for (int i = 0; i < numProducts; i++) {
            if (inventory[i]->getQuantityInStock() <= 10) {
                cout << "  ";
                inventory[i]->display();
                foundLowStock = true;
            }
        }
        if (foundLowStock == false) {
            cout << "  none" << endl;
        }
    }

    // Report 5 - one team's players and coaches
    static void teamSquad(FootballLeague& league, int regNo) {
        heading("Team squad list");
        league.getTeam(regNo)->displaySquad(); // getTeam throws an exception by itself if the team doesnt exist
    }

    // Report 6 - players with at least 1 goal, most goals first and i only show the top 10 scorers
    static void topScorers(FootballLeague& league) {
        heading("Top scorers");

        // first get everyone who has scored at least once
        vector<Player*> allPlayers = league.getPlayers();
        vector<Player*> list;
        int numPlayers = allPlayers.size();
        for (int i = 0; i < numPlayers; i++) {
            if (allPlayers[i]->getGoals() > 0) {
                list.push_back(allPlayers[i]);
            }
        }

        int count = list.size();
        if (count == 0) {
            cout << "No goals credited yet." << endl;
            return;
        }

        // bubble sort again so whoever has the most goals is at the top
        for (int pass = 0; pass < count - 1; pass++) {
            for (int i = 0; i < count - 1 - pass; i++) {
                if (list[i + 1]->getGoals() > list[i]->getGoals()) {
                    Player* temp = list[i];
                    list[i] = list[i + 1];
                    list[i + 1] = temp;
                }
            }
        }

        // only show the top 10
        if (count > 10) {
            count = 10;
        }
        for (int i = 0; i < count; i++) {
            string teamName = "unattached";
            FootballTeam* team = league.findTeam(list[i]->getTeamRegNo());
            if (team != NULL) {
                teamName = team->getName();
            }

            string goalWord = " goals";
            if (list[i]->getGoals() == 1) {
                goalWord = " goal";
            }

            cout << setw(2) << (i + 1) << ". " << left << setw(24) << list[i]->getName();
            cout << setw(24) << teamName << right << setw(3) << list[i]->getGoals() << goalWord << endl;
        }
    }

    // Report 7 - this lists every person in the league.
    // The vector holds Person pointers but each one is really a Player, Coach, MatchOfficial, Spectator or the Commissioner.
    // display() is virtual, so when I call it the version for whatever the object really is runs instead of Person's one. (polymorphism / dynamic binding)
    static void peopleDirectory(FootballLeague& league) {
        heading("People directory");
        vector<const Person*> people = league.getAllPeople();
        int count = people.size();
        if (count == 0) {
            cout << "No people registered." << endl;
            return;
        }
        for (int i = 0; i < count; i++) {
            people[i]->display();
        }
        cout << count << " people in total." << endl;
    }
};

#endif