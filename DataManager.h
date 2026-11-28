// DataManager.h
// Joshua - saves all the data to files and loads it back when the program starts.
// We used both types of file handling:
//
// - Sequential text files. the fields are split with a | . Used for the commissioner, teams, players, coaches,
//   officials, spectators, stadiums, fixtures, tickets and shop sales. When saving the whole file gets rewritten from the start.
//
// - A random access binary file for the shop products. Every ProductRecord is the same size so product number N is
//   always at byte (N - 1) * sizeof(ProductRecord). We also fill the file with 100 blank records first,
//   then use seekp to each product to write it.
//
// We have some objects pointing to other objects (like a fixture points to its teams).
// We save the ID of each object so when loading we look the ID up again to get the c++ pointer back.
//
// vectors: a vector (from #include <vector>) is basically like an array but it can grow.
// With an array you have to say the size at the start, but with a vector you just use push_back() to add something to the end and it makes
// room by itself. size() tells you how many things are in it. The league keeps all its teams, players, fixtures etc in vectors

#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <stdexcept>
#include "FootballLeague.h"
#include "Merchandise.h"
#include "FoodItem.h"
using namespace std;

class DataManager {
private:
    string commissionerFile;
    string teamsFile;
    string playersFile;
    string coachesFile;
    string officialsFile;
    string spectatorsFile;
    string stadiumsFile;
    string fixturesFile;
    string ticketsFile;
    string salesFile;
    string productsFile; // this is the random access file

    // splits a line like "101|Liguanea United|St Andrew" at each | and returns the pieces in a vector.
    // so fields[0] is "101", fields[1] is "Liguanea United", etc.
    vector<string> splitLine(string line) {
        vector<string> fields;
        string current = "";
        int length = line.length();
        for (int i = 0; i < length; i++) {
            if (line[i] == '|') {
                fields.push_back(current); // add the piece to the end of the vector
                current = "";
            } else {
                current = current + line[i]; // not a | so add the character to the current piece
            }
        }
        // the last piece doesnt have a | after it so add it here
        fields.push_back(current);
        return fields;
    }

    // throws an error if a line doesnt have the right number of fields
    void checkFieldCount(int found, int expected) {
        if (found != expected) {
            throw runtime_error("expected " + to_string(expected) + " fields but instead we got " + to_string(found));
        }
    }

    // prints a warning when a line in a file cant be loaded
    void warn(string fileName, int lineNumber, string reason) {
        cout << "  warningg: skipped line " << lineNumber << " of " << fileName << " reason is:" << reason << endl;
    }



    //SAVING OF SEQUENTIAL FILES

    // writes each string in the vector as one line in the file. ios::out means whatever was in the file before gets deleted and written over
    void writeLines(string fileName, vector<string> lines) {
        ofstream outFile(fileName.c_str(), ios::out);
        if (outFile.fail()) {
            throw runtime_error("cannot open " + fileName + " for writing");
        }
        int count = lines.size();
        for (int i = 0; i < count; i++) {
            outFile << lines[i] << endl;
        }
        outFile.close();
    }

    void saveCommissioner(FootballLeague& league) {
        vector<string> lines;
        // id 0 means no commissioner has been set yet so theres nothing to save
        if (league.getCommissioner().getIdNumber() != 0) {
            lines.push_back(league.getCommissioner().toRecord());
        }
        writeLines(commissionerFile, lines);
    }

    void saveTeams(FootballLeague& league) {
        vector<string> lines;
        vector<FootballTeam*> teams = league.getTeams();
        int count = teams.size();
        for (int i = 0; i < count; i++) {
            lines.push_back(teams[i]->toRecord());
        }
        writeLines(teamsFile, lines);
    }

    // This method saves the players, coaches, officials and spectators. 
    // These are all different classes but they all inherit from Person, so I can point to each of them with a Person pointer
    // and just call toRecord(). Because toRecord() is virtual. (polymorphism)
    void savePeople(FootballLeague& league) {
        Person* person;
        vector<string> lines;

        vector<Player*> players = league.getPlayers();
        int playersCount = players.size();
        for (int i = 0; i < playersCount; i++) {
            person = players[i];
            lines.push_back(person->toRecord());
        }
        writeLines(playersFile, lines);

        lines.clear(); // empty the vector so it can be used for the next file
        vector<Coach*> coaches = league.getCoaches();
        int coachesCount = coaches.size();
        for (int i = 0; i < coachesCount; i++) {
            person = coaches[i];
            lines.push_back(person->toRecord());
        }
        writeLines(coachesFile, lines);

        lines.clear();
        vector<MatchOfficial*> officials = league.getOfficials();
        int officialsCount = officials.size();
        for (int i = 0; i < officialsCount; i++) {
            person = officials[i];
            lines.push_back(person->toRecord());
        }
        writeLines(officialsFile, lines);

        lines.clear();
        vector<Spectator*> spectators = league.getSpectators();
        int spectatorsCount = spectators.size();
        for (int i = 0; i < spectatorsCount; i++) {
            person = spectators[i];
            lines.push_back(person->toRecord());
        }
        writeLines(spectatorsFile, lines);
    }

    // This method saves the stadiums, fixtures and tickets.
    void saveStadiumsFixturesAndTickets(FootballLeague& league) {
        vector<string> lines;
        vector<Stadium*> stadiums = league.getStadiums();
        int stadiumsCount = stadiums.size();
        for (int i = 0; i < stadiumsCount; i++) {
            lines.push_back(stadiums[i]->toRecord());
        }
        writeLines(stadiumsFile, lines);

        lines.clear();
        vector<Fixture*> fixtures = league.getFixtures();
        int fixturesCount = fixtures.size();
        for (int i = 0; i < fixturesCount; i++) {
            lines.push_back(fixtures[i]->toRecord());
        }
        writeLines(fixturesFile, lines);

        lines.clear();
        vector<Ticket*> tickets = league.getTickets();
        int ticketsCount = tickets.size();
        for (int i = 0; i < ticketsCount; i++) {
            lines.push_back(tickets[i]->toRecord());
        }
        writeLines(ticketsFile, lines);
    }

    // This method saves the shop sales. 
    void saveSales(FootballLeague& league) {
        ofstream outFile(salesFile.c_str(), ios::out);
        if (outFile.fail()) {
            throw runtime_error("cannot open " + salesFile + " for writing");
        }
        vector<SalesRecord> sales = league.getShop().getSales();
        int count = sales.size();
        outFile << fixed << setprecision(2); // money is to 2 decimal places
        for (int i = 0; i < count; i++) {
            outFile << sales[i].receiptNumber << "|" << sales[i].itemsSold << "|";
            outFile << sales[i].subtotal << "|" << sales[i].gct << "|" << sales[i].total << "|";
            outFile << sales[i].amountPaid << "|" << sales[i].change << endl;
        }
        outFile.close();
    }

    //the random access products file
    void saveProducts(FootballLeague& league) {
        ofstream raFile(productsFile.c_str(), ios::out | ios::binary);
        if (raFile.fail()) {
            throw runtime_error("cannot create " + productsFile);
        }

        // step 1 - initialise the file with 100 blank records
        // a code of 0 is how we know a record is empty for later when we read it back
        ProductRecord blank;
        blank.code = 0;
        blank.type = ' ';
        blank.price = 0.0;
        blank.stock = 0;
        blank.category = ' ';
        // i blank out the char arrays too
        for (int i = 0; i < 50; i++) {
            blank.name[i] = '\0';
        }
        for (int i = 0; i < 20; i++) {
            blank.merchCat[i] = '\0';
        }
        for (int i = 0; i < 12; i++) {
            blank.merchSize[i] = '\0';
        }
        for (int slot = 1; slot <= Product::MAX_PRODUCTS; slot++) {
            raFile.seekp((slot - 1) * sizeof(ProductRecord));
            raFile.write(reinterpret_cast<const char*>(&blank), sizeof(ProductRecord));
        }

        // step 2 - i write each product into its own slot using its product code
        vector<Product*> inventory = league.getShop().getInventory();
        int count = inventory.size();
        for (int i = 0; i < count; i++) {
            ProductRecord record;
            // toRecord is virtual so Merchandise/FoodItem will fill in the correct  fields for their type of product
            inventory[i]->toRecord(record);
            raFile.seekp((record.code - 1) * sizeof(ProductRecord));
            raFile.write(reinterpret_cast<const char*>(&record), sizeof(ProductRecord));
        }
        raFile.close();
    }

    // this method reads all 100 slots and puts the products back in the shop
    int loadProducts(FootballLeague& league) {
        ifstream raFile(productsFile.c_str(), ios::in | ios::binary);
        if (!raFile) {
            return 0; // no file yet, so no products
        }

        int loaded = 0;
        for (int slot = 1; slot <= Product::MAX_PRODUCTS; slot++) {
            ProductRecord record;
            raFile.seekg((slot - 1) * sizeof(ProductRecord));
            raFile.read(reinterpret_cast<char*>(&record), sizeof(ProductRecord));
            if (raFile.fail()) {
                break; // file ended early
            }
            if (record.code == 0) {
                continue; // empty slot, skip it
            }

            try {
                // the type letter tells us which kind of product to make
                if (record.type == 'M') {
                    league.getShop().addProduct(new Merchandise(record.code, record.name, record.price, record.stock, record.merchCat, record.merchSize));
                    loaded++;
                } else if (record.type == 'F') {
                    league.getShop().addProduct(new FoodItem(record.code, record.name, record.price, record.stock, record.category, record.foodServing));
                    loaded++;
                } else {
                    throw runtime_error("unknown product type");
                }
            } catch (exception& e) {
                warn(productsFile, slot, e.what());
            }
        }
        raFile.close();
        return loaded;
    }

public:
    DataManager() {
        commissionerFile = "kpfl_commissioner.txt";
        teamsFile = "kpfl_teams.txt";
        playersFile = "kpfl_players.txt";
        coachesFile = "kpfl_coaches.txt";
        officialsFile = "kpfl_officials.txt";
        spectatorsFile = "kpfl_spectators.txt";
        stadiumsFile = "kpfl_stadiums.txt";
        fixturesFile = "kpfl_fixtures.txt";
        ticketsFile = "kpfl_tickets.txt";
        salesFile = "kpfl_sales.txt";
        productsFile = "kpfl_products.dat";
    }

    string getProductsFile() {
        return productsFile;
    }

    // this gets ONE product from the random access file using seekg.
    // It jumps right to that product's slot without reading the others.
    // then returns false if that slot is empty
    bool retrieveProductRecord(int code, ProductRecord& record) {
        if (code < 1 || code > Product::MAX_PRODUCTS) {
            throw InvalidDataException("Product code must be between 1 and " + to_string(Product::MAX_PRODUCTS) + ".");
        }
        ifstream raFile(productsFile.c_str(), ios::in | ios::binary);
        if (!raFile) {
            throw runtime_error("cannot open " + productsFile + "; save the data first");
        }
        raFile.seekg((code - 1) * sizeof(ProductRecord));
        raFile.read(reinterpret_cast<char*>(&record), sizeof(ProductRecord));
        raFile.close();

        if (record.code == 0) {
            return false;
        }
        return true;
    }

    // this method saves everything and it then returns true if it worked 
    bool saveAll(FootballLeague& league) {
        try {
            saveCommissioner(league);
            saveTeams(league);
            savePeople(league);
            saveStadiumsFixturesAndTickets(league);
            saveSales(league);
            saveProducts(league);
        } catch (runtime_error& e) {
            cerr << "Error, data could not be saved: " << e.what() << endl;
            return false;
        }

        cout << "Data saved: " << league.getTeams().size() << " teams, ";
        cout << league.getPlayers().size() << " players, " << league.getCoaches().size() << " coaches, ";
        cout << league.getOfficials().size() << " officials, " << league.getStadiums().size() << " stadiums, ";
        cout << league.getFixtures().size() << " fixtures, " << league.getTickets().size() << " tickets, ";
        cout << league.getShop().getInventory().size() << " products." << endl;
        return true;
    }

    // this mehotd loads everything back from the files.
    // If a file is missing then it is just empty, so the first time the program runs it starts with an empty league instead of crashing.
    // If one line is messed up then we skip it with a warning and then continue.
    // Important: the teams, stadiums and officials have to load before players, coaches and fixtures because those depend/point to them.
    void loadAll(FootballLeague& league) {
        league.clearAll();
        string line;
        vector<string> f; // the fields from one line
        int lineNumber;

        // commissioner
        ifstream commFile(commissionerFile.c_str(), ios::in);
        if (commFile) {
            getline(commFile, line);
            if (line != "") {
                try {
                    f = splitLine(line);
                    checkFieldCount(f.size(), 6);
                    league.setCommissioner(LeagueCommissioner(stoi(f[0]), f[1], stoi(f[2]), f[3][0], f[4], stoi(f[5])));
                } catch (exception& e) {
                    warn(commissionerFile, 1, e.what());
                }
            }
            commFile.close();
        }

        // teams
        ifstream inTeams(teamsFile.c_str(), ios::in);
        lineNumber = 0;
        while (inTeams && getline(inTeams, line)) {
            lineNumber++;
            if (line == "") {
                continue;
            }
            FootballTeam* team = NULL;
            try {
                f = splitLine(line);
                checkFieldCount(f.size(), 12);
                team = new FootballTeam(stoi(f[0]), f[1], f[2], stoi(f[3]));
                team->setLeagueStatus(f[4]);
                // played, won, drawn, lost, goals for, goals against, points
                team->restoreStandings(stoi(f[5]), stoi(f[6]), stoi(f[7]), stoi(f[8]), stoi(f[9]), stoi(f[10]), stoi(f[11]));
                league.addLoadedTeam(team);
            } catch (exception& e) {
                delete team; // the team didnt get added 
                warn(teamsFile, lineNumber, e.what());
            }
        }
        inTeams.close();

        // stadums
        ifstream inStadiums(stadiumsFile.c_str(), ios::in);
        lineNumber = 0;
        while (inStadiums && getline(inStadiums, line)) {
            lineNumber++;
            if (line == "") {
                continue;
            }
            try {
                f = splitLine(line);
                checkFieldCount(f.size(), 6);
                league.addLoadedStadium(new Stadium(stoi(f[0]), f[1], f[2], stoi(f[3]), f[4], stod(f[5])));
            } catch (exception& e) {
                warn(stadiumsFile, lineNumber, e.what());
            }
        }
        inStadiums.close();

        // match oficials
        ifstream inOfficials(officialsFile.c_str(), ios::in);
        lineNumber = 0;
        while (inOfficials && getline(inOfficials, line)) {
            lineNumber++;
            if (line == "") {
                continue;
            }
            try {
                f = splitLine(line);
                checkFieldCount(f.size(), 7);
                MatchOfficial* official = new MatchOfficial(stoi(f[0]), f[1], stoi(f[2]), f[3][0], f[4], f[5]);
                // available is saved as 1 or 0
                if (f[6] == "1") {
                    official->setAvailable(true);
                } else {
                    official->setAvailable(false);
                }
                league.addLoadedOfficial(official);
            } catch (exception& e) {
                warn(officialsFile, lineNumber, e.what());
            }
        }
        inOfficials.close();

        // players
        ifstream inPlayers(playersFile.c_str(), ios::in);
        lineNumber = 0;
        while (inPlayers && getline(inPlayers, line)) {
            lineNumber++;
            if (line == "") {
                continue;
            }
            Player* player = NULL;
            bool inLeague = false;
            try {
                f = splitLine(line);
                checkFieldCount(f.size(), 9);
                player = new Player(stoi(f[0]), f[1], stoi(f[2]), f[3][0], f[4], stoi(f[5]));
                player->setGoals(stoi(f[6]));
                player->setPlayingStatus(f[7]);
                league.addLoadedPlayer(player);
                inLeague = true;

                // team 0 means the player isnt on a team
                int teamRegNo = stoi(f[8]);
                if (teamRegNo != 0) {
                    FootballTeam* team = league.findTeam(teamRegNo);
                    if (team == NULL) {
                        warn(playersFile, lineNumber, "team " + to_string(teamRegNo) + " not found; player left unattached");
                    } else {
                        team->addPlayer(player);
                    }
                }
            } catch (exception& e) {
                // only delete it if the league doesnt have it yet
                if (inLeague == false) {
                    delete player;
                }
                warn(playersFile, lineNumber, e.what());
            }
        }
        inPlayers.close();

        // coachees
        ifstream inCoaches(coachesFile.c_str(), ios::in);
        lineNumber = 0;
        while (inCoaches && getline(inCoaches, line)) {
            lineNumber++;
            if (line == "") {
                continue;
            }
            try {
                f = splitLine(line);
                checkFieldCount(f.size(), 7);
                Coach* coach = new Coach(stoi(f[0]), f[1], stoi(f[2]), f[3][0], f[4], f[5]);
                league.addLoadedCoach(coach);

                int teamRegNo = stoi(f[6]);
                if (teamRegNo != 0) {
                    FootballTeam* team = league.findTeam(teamRegNo);
                    if (team == NULL) {
                        warn(coachesFile, lineNumber, "team " + to_string(teamRegNo) + " not found; coach left unassigned");
                    } else {
                        team->addCoach(coach);
                    }
                }
            } catch (exception& e) {
                warn(coachesFile, lineNumber, e.what());
            }
        }
        inCoaches.close();

        // spectatorss
        ifstream inSpectators(spectatorsFile.c_str(), ios::in);
        lineNumber = 0;
        while (inSpectators && getline(inSpectators, line)) {
            lineNumber++;
            if (line == "") {
                continue;
            }
            try {
                f = splitLine(line);
                checkFieldCount(f.size(), 6);
                Spectator* spectator = new Spectator(stoi(f[0]), f[1], stoi(f[2]), f[3][0]);
                spectator->restoreTotals(stoi(f[4]), stod(f[5]));
                league.addLoadedSpectator(spectator);
            } catch (exception& e) {
                warn(spectatorsFile, lineNumber, e.what());
            }
        }
        inSpectators.close();

        // fixtures
        ifstream inFixtures(fixturesFile.c_str(), ios::in);
        lineNumber = 0;
        while (inFixtures && getline(inFixtures, line)) {
            lineNumber++;
            if (line == "") {
                continue;
            }
            Fixture* fixture = NULL;
            try {
                f = splitLine(line);
                checkFieldCount(f.size(), 13);

                // look up the IDs to get the pointers back
                FootballTeam* home = league.getTeam(stoi(f[1]));
                FootballTeam* away = league.getTeam(stoi(f[2]));
                Stadium* stadium = league.getStadium(stoi(f[3]));
                fixture = new Fixture(stoi(f[0]), home, away, stadium, f[4], f[5]);

                // the official IDs are saved together like 3001,3002,3003 so I have to split them at the commas.
                // then officials have to be added before restoreState because you can only assign officials while the fixture is still Scheduled)
                string ids = f[12];
                string idText = "";
                int length = ids.length();
                for (int i = 0; i <= length; i++) {
                    if (i == length || ids[i] == ',') {
                        if (idText != "") {
                            fixture->assignOfficial(league.getOfficial(stoi(idText)));
                        }
                        idText = "";
                    } else {
                        idText = idText + ids[i];
                    }
                }

                // status, tickets sold, has result (1 or 0), home goals, away goals, attendance
                bool hasResult = false;
                if (f[8] == "1") {
                    hasResult = true;
                }
                fixture->restoreState(f[6], stoi(f[7]), hasResult, stoi(f[9]), stoi(f[10]), stoi(f[11]));
                league.addLoadedFixture(fixture);
            } catch (exception& e) {
                delete fixture;
                warn(fixturesFile, lineNumber, e.what());
            }
        }
        inFixtures.close();

        // tickets
        ifstream inTickets(ticketsFile.c_str(), ios::in);
        lineNumber = 0;
        while (inTickets && getline(inTickets, line)) {
            lineNumber++;
            if (line == "") {
                continue;
            }
            try {
                f = splitLine(line);
                checkFieldCount(f.size(), 5);
                Fixture* fixture = league.getFixture(stoi(f[1]));
                Spectator* spectator = league.findSpectator(stoi(f[2]));
                if (spectator == NULL) {
                    throw runtime_error("spectator " + f[2] + " not found");
                }
                league.addLoadedTicket(new Ticket(stoi(f[0]), fixture, spectator, f[3], stod(f[4])));
            } catch (exception& e) {
                warn(ticketsFile, lineNumber, e.what());
            }
        }
        inTickets.close();

        // shop sales
        ifstream inSales(salesFile.c_str(), ios::in);
        lineNumber = 0;
        while (inSales && getline(inSales, line)) {
            lineNumber++;
            if (line == "") {
                continue;
            }
            try {
                f = splitLine(line);
                checkFieldCount(f.size(), 7);
                SalesRecord sale;
                sale.receiptNumber = stoi(f[0]);
                sale.itemsSold = stoi(f[1]);
                sale.subtotal = stod(f[2]);
                sale.gct = stod(f[3]);
                sale.total = stod(f[4]);
                sale.amountPaid = stod(f[5]);
                sale.change = stod(f[6]);
                league.getShop().restoreSale(sale);
            } catch (exception& e) {
                warn(salesFile, lineNumber, e.what());
            }
        }
        inSales.close();

        // products from the random access file
        int productCount = loadProducts(league);

        // this method call figures out which teams are at each stadium for its next fixture
        league.refreshStadiumCurrentFixtures();

        if (league.getTeams().size() == 0 && league.getStadiums().size() == 0 && productCount == 0) {
            cout << "No saved data found. Starting with an empty league." << endl;
            cout << "Tip: choose Data management > Load sample data to try the system." << endl;
        } else {
            cout << "Loaded " << league.getTeams().size() << " teams, " << league.getPlayers().size() << " players, ";
            cout << league.getCoaches().size() << " coaches, " << league.getOfficials().size() << " officials, ";
            cout << league.getStadiums().size() << " stadiums, " << league.getFixtures().size() << " fixtures, ";
            cout << league.getTickets().size() << " tickets and " << productCount << " products." << endl;
        }
    }
};

#endif