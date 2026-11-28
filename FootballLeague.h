// FootballLeague.h
// Coordinates the whole competition: teams, personnel, stadiums, fixtures,
// results, standings, ticket sales and the stadium shop.
// The league is the registry that creates and owns every team, person,
// stadium, fixture and ticket (composition), and deletes them in its
// destructor. It also contains the League Commissioner and the stadium shop
// as member objects (composition).
//  Yoanna Johnson
//using to_string() to convert int to string

#ifndef FOOTBALLLEAGUE_H
#define FOOTBALLLEAGUE_H

#include <iostream>
#include <string>
#include <vector>
#include "Exceptions.h"
#include "Person.h"
#include "Player.h"
#include "Coach.h"
#include "MatchOfficial.h"
#include "Spectator.h"
#include "LeagueCommissioner.h"
#include "FootballTeam.h"
#include "Stadium.h"
#include "Fixture.h"
#include "Ticket.h"
#include "StadiumShop.h"
#include "TaxCalculator.h"
using namespace std;

class FootballLeague {
private:
    string leagueName;
    LeagueCommissioner commissioner;   // composition
    StadiumShop shop;                  // composition
    vector<FootballTeam*> teams;
    vector<Player*> players;
    vector<Coach*> coaches;
    vector<MatchOfficial*> officials;
    vector<Spectator*> spectators;
    vector<Stadium*> stadiums;
    vector<Fixture*> fixtures;
    vector<Ticket*> tickets;
    int nextFixtureId;
    int nextTicketNumber;

public:
    FootballLeague(string name): leagueName(name), commissioner(), shop("KPFL Stadium Shop"),
          nextFixtureId(1), nextTicketNumber(1) {}

    ~FootballLeague() {
        clearAll(); //
    }

    // Deletes every object the league owns (used before loading sample data)
    void clearAll() {
        for (size_t i = 0; i < tickets.size(); i++) delete tickets[i];
        for (size_t i = 0; i < fixtures.size(); i++) delete fixtures[i];
        for (size_t i = 0; i < teams.size(); i++) delete teams[i];
        for (size_t i = 0; i < players.size(); i++) delete players[i];
        for (size_t i = 0; i < coaches.size(); i++) delete coaches[i];
        for (size_t i = 0; i < officials.size(); i++) delete officials[i];
        for (size_t i = 0; i < spectators.size(); i++) delete spectators[i];
        for (size_t i = 0; i < stadiums.size(); i++) delete stadiums[i];
        tickets.clear();
        fixtures.clear();
        teams.clear();
        players.clear();
        coaches.clear();
        officials.clear();
        spectators.clear();
        stadiums.clear();
        shop.clearInventory();
        shop.clearSales();
        commissioner = LeagueCommissioner();
        nextFixtureId = 1;
        nextTicketNumber = 1;
    }

    //  Accessors 
    string getLeagueName() const { return leagueName; }
    LeagueCommissioner& getCommissioner() { return commissioner; }
    const LeagueCommissioner& getCommissioner() const { return commissioner; }
    StadiumShop& getShop() { return shop; }
    const StadiumShop& getShop() const { return shop; }
    const vector<FootballTeam*>& getTeams() const { return teams; }
    const vector<Player*>& getPlayers() const { return players; }
    const vector<Coach*>& getCoaches() const { return coaches; }
    const vector<MatchOfficial*>& getOfficials() const { return officials; }
    const vector<Spectator*>& getSpectators() const { return spectators; }
    const vector<Stadium*>& getStadiums() const { return stadiums; }
    const vector<Fixture*>& getFixtures() const { return fixtures; }
    const vector<Ticket*>& getTickets() const { return tickets; }
    int getNextFixtureId() const { return nextFixtureId; }
    int getNextTicketNumber() const { return nextTicketNumber; }

    void setCommissioner(const LeagueCommissioner& c) { commissioner = c; }

    // Every person in the league, held as Person pointers.
    // Used to demonstrate polymorphism: display() runs each subclass's version.
    vector<const Person*> getAllPeople() const {
        vector<const Person*> people;
        if (commissioner.getIdNumber() != 0) { // only add the commissioner if they have been registered
            people.push_back(&commissioner);
        }
        for (size_t i = 0; i < players.size(); i++) people.push_back(players[i]); //This adds every player pointer to the person pointer vector.
        for (size_t i = 0; i < coaches.size(); i++) people.push_back(coaches[i]);//This adds every coach pointer to the person pointer vector.
        for (size_t i = 0; i < officials.size(); i++) people.push_back(officials[i]);//This adds every match official pointer to the person pointer vector.
        for (size_t i = 0; i < spectators.size(); i++) people.push_back(spectators[i]);//This adds every spectator pointer to the person pointer vector.
        return people;
    }

    // ID numbers are unique across every kind of person
    // Returns true if the ID is already in use by any person in the league.
    bool isPersonIdTaken(int id) const {
        if (commissioner.getIdNumber() == id) return true;
        for (size_t i = 0; i < players.size(); i++) if (players[i]->getIdNumber() == id) return true;
        for (size_t i = 0; i < coaches.size(); i++) if (coaches[i]->getIdNumber() == id) return true;
        for (size_t i = 0; i < officials.size(); i++) if (officials[i]->getIdNumber() == id) return true;
        for (size_t i = 0; i < spectators.size(); i++) if (spectators[i]->getIdNumber() == id) return true;
        return false;
    }
    // Throws DuplicateRecordException if the ID is already in use by any person in the league.
    void requireNewPersonId(int id) const { 
        if (isPersonIdTaken(id)) {
            throw DuplicateRecordException("ID number " + to_string(id) + " is already in use.");
        }
    }

    // Teams 
    //==================================================================
    //THESE FUNCTIONS ARE USED TO FIND AND GET TEAMS BASED ON THEIR REGISTRATION NUMBER.
    //===================================================================
    //This function searches for a football team in the league based on its registration number. 
    //It iterates through the list of teams and checks if any team's registration number matches the provided regNo. 
    //If a match is found, it returns a pointer to that FootballTeam object; otherwise, it returns nullptr, 
    //indicating that no team with the specified registration number exists in the league.
    FootballTeam* findTeam(int regNo) const { 
        //This loop goes through each team in the teams vector, 
        //checking if the registration number of the current team matches the provided regNo.
        for (size_t i = 0; i < teams.size(); i++) {
            if (teams[i]->getRegistrationNumber() == regNo) {
                return teams[i];
            }
        }
        return nullptr;// If no team with the specified registration number is found, return nullptr.
    }
    //This funtion searches for a football team in the league based on its registration number.
    //If a team with the specified registration number is found, it returns a pointer to that FootballTeam object. 
    //If no team is found, it throws a RecordNotFoundException with a message indicating that no team with the given registration number exists.
    FootballTeam* getTeam(int regNo) const {
        FootballTeam* team = findTeam(regNo);
        if (team == nullptr) {
            throw RecordNotFoundException("no team with registration number " + to_string(regNo) + ".");
        }
        return team;
    }
    
    
    //This searches for teams using part of their name.
    // It returns npos if the serch test was not found in the team name.
    vector<FootballTeam*> searchTeamsByName(const string& text) {
        vector<FootballTeam*> matches;
            for (int count = 0; count < teams.size(); count++) {
                if (teams[count]->getName().find(text) != string::npos) {
                    matches.push_back(teams[count]);
        }
    }

    return matches;
}
    // Registers a new team and adds it to the league. Throws DuplicateRecordException if the regNo is already in use.
    FootballTeam* registerTeam(int regNo, string name, string parish, int squadSize) {
        if (findTeam(regNo) != nullptr) {
            throw DuplicateRecordException("registration number " + to_string(regNo) +
                                           " is already in use.");
        }
        FootballTeam* team = new FootballTeam(regNo, name, parish, squadSize);//This creates a new football team object if the regno is available.
        teams.push_back(team);//This adds the newly created football team object to the teams vector, which is a collection of all registered teams in the league.
        return team;
    }

    //This is to update the details of an existing football team in the league. 
    //It takes the registration number of the team to be updated, along with 
    //the new name, parish, and squad size. The function first retrieves the team using getTeam(regNo). 
    //Then, it validates the new values (name, parish, and squad size) before updating the team's attributes. 
    //If any validation fails, an exception is thrown, and no changes are made to the team.
    void updateTeam(int regNo, string name, string parish, int squadSize) {
        FootballTeam* team = getTeam(regNo);
        // Check every value before changing anything, so a bad value changes nothing
        Validator::requireText(name, "Team name");
        Validator::requireOneOf(parish, FootballTeam::validParishes(), "Parish");
        team->setSquadSize(squadSize);   // checks the range and the current squad
        team->setName(name);
        team->setParish(parish);
    }
    
    
    //=========================================================================================================
    //These functions manage the registration, assignment, updating and release of players and coaches.
    

    Player* findPlayer(int id) const { //This loops through the player vector and searches for the id, if the id id found it returns that pointer to the players
        for (size_t i = 0; i < players.size(); i++) {
            if (players[i]->getIdNumber() == id) {
                return players[i];
            }
        }
        return nullptr;// returns this if not found
    }

    Player* getPlayer(int id) const {// This throws the exception if the player is not found.
        Player* player = findPlayer(id);
        if (player == nullptr) {
            throw RecordNotFoundException("no player with ID number " + to_string(id) + ".");
        }
        return player;
    }

    Coach* findCoach(int id) const { //This loops through the coach vector and searches for the id, if the id id found it returns that pointer to the coaches
        for (size_t i = 0; i < coaches.size(); i++) {
            if (coaches[i]->getIdNumber() == id) {
                return coaches[i];
            }
        }
        return nullptr;// returns this if not found
    }

    Coach* getCoach(int id) const { // This throws the exception if the coach is not found.
        Coach* coach = findCoach(id);
        if (coach == nullptr) {
            throw RecordNotFoundException("no coach with ID number " + to_string(id) + ".");
        }
        return coach;
    }

    // Creates a player and adds them to a team's squad
    Player* addPlayer(int teamRegNo, int id, string name, int age, char gender,  string position, int jersey) {
        FootballTeam* team = getTeam(teamRegNo);// This retrieves the FootballTeam object corresponding to the provided teamRegNo. If no such team exists, it throws a RecordNotFoundException.
        requireNewPersonId(id);// This checks if the id is already in use by any person in the league. If it is, it throws a DuplicateRecordException.
        Player* player = new Player(id, name, age, gender, position, jersey);   // may throw BR6
        try {
            team->addPlayer(player);
        } catch (LeagueException&) {
            delete player;   // the squad rejected the player, so free the memory
            throw;           // and pass the same exception on to the caller
        }
        players.push_back(player);
        return player;
    }

    // Updates a player's details after checking that the new values are valid and that the jersey number is not already taken in the team.
    void updatePlayer(int id, string position, int jersey, string status) {
        Player* player = getPlayer(id);
        Validator::requireOneOf(position, Player::validPositions(), "Position");
        Validator::requireOneOf(status, Player::validStatuses(), "Playing status");
        if (jersey < 1 || jersey > 99) {
            throw InvalidDataException("Jersey number must be between 1 and 99.");
        }
        if (player->getTeamRegNo() != 0) {
            FootballTeam* team = getTeam(player->getTeamRegNo());
            if (team->isJerseyTaken(jersey, id)) {
                throw DuplicateRecordException("jersey number " + to_string(jersey) +
                                               " is already taken in " + team->getName() + "'s squad.");
            }
        }
        player->setPosition(position);
        player->setJerseyNumber(jersey);
        player->setPlayingStatus(status);
    }

    // Releases a player from their team; the player stays registered
    void releasePlayer(int teamRegNo, int playerId) {
        getTeam(teamRegNo)->removePlayer(playerId);
    }

    void creditGoals(int playerId, int goals) {
        getPlayer(playerId)->addGoals(goals);
    }
    // Creates a coach and adds them to a team's coaching staff
    Coach* addCoach(int teamRegNo, int id, string name, int age, char gender,
                    string qualification, string role) {
        FootballTeam* team = getTeam(teamRegNo);
        requireNewPersonId(id);
        Coach* coach = new Coach(id, name, age, gender, qualification, role);
        try {
            team->addCoach(coach);
        } catch (LeagueException&) {
            delete coach;
            throw;
        }
        coaches.push_back(coach);
        return coach;
    }

    void updateCoach(int id, string qualification, string role) {
        Coach* coach = getCoach(id);
        Validator::requireText(qualification, "Qualification");
        Validator::requireOneOf(role, Coach::validRoles(), "Coaching role");
        coach->setQualification(qualification);
        coach->setCoachingRole(role);
    }

    void releaseCoach(int teamRegNo, int coachId) { //This function releases a coach from their team by calling the removeCoach method of the FootballTeam class. It takes the registration number of the team and the ID of the coach to be released as parameters. The getTeam method is used to retrieve the FootballTeam object corresponding to the provided teamRegNo, and then the removeCoach method is called on that team object to remove the coach with the specified coachId from the team's coaching staff.
        getTeam(teamRegNo)->removeCoach(coachId);
    }
   
    //=====================================================================================
    // These functions manage the registration, assignment, updating and release of stadiums and match officials.
    

    Stadium* findStadium(int id) const {//This loops through the stadium vector and searches for the id, if the id id found it returns that pointer to the stadiums
        for (size_t i = 0; i < stadiums.size(); i++) {
            if (stadiums[i]->getStadiumId() == id) {
                return stadiums[i];
            }
        }
        return nullptr;
    }

    Stadium* getStadium(int id) const {
        Stadium* stadium = findStadium(id);
        if (stadium == nullptr) {
            throw RecordNotFoundException("no stadium with ID " + to_string(id) + ".");
        }
        return stadium;
    }

    Stadium* registerStadium(int id, string name, string location, int capacity, string condition, double price) {
        if (findStadium(id) != nullptr) {
            throw DuplicateRecordException("stadium ID " + to_string(id) + " is already in use.");
        }
        Stadium* stadium = new Stadium(id, name, location, capacity, condition, price);//This creates a new Stadium object with the provided parameters, including the stadium's ID, name, location, seating capacity, field condition, and ticket price.
        stadiums.push_back(stadium);
        return stadium;
    }

    void updateStadium(int id, int capacity, string condition, double price) { //This function updates the details of an existing stadium in the league. It takes the stadium's ID, new seating capacity, field condition, and ticket price as parameters. The function first retrieves the Stadium object corresponding to the provided ID using getStadium(id). If no such stadium exists, it throws a RecordNotFoundException. It then checks if the new seating capacity is greater than zero; if not, it throws an InvalidDataException. Next, it iterates through all fixtures in the league to ensure that no fixture at this stadium has already sold more tickets than the new capacity; if any fixture violates this condition, it throws an InvalidDataException. The function also validates the field condition against a list of valid conditions using Validator::requireOneOf(). Finally, it checks if the ticket price is greater than zero; if not, it throws an InvalidDataException. If all validations pass, it updates the stadium's seating capacity, field condition, and ticket price with the new values.
        Stadium* stadium = getStadium(id);
        if (capacity <= 0) {
            throw InvalidDataException("Seating capacity must be greater than zero.");
        }
        for (size_t i = 0; i < fixtures.size(); i++) {
            if (fixtures[i]->getStadium() == stadium && !fixtures[i]->isCompleted() &&
                fixtures[i]->getTicketsSold() > capacity) {
                throw InvalidDataException("Fixture " + to_string(fixtures[i]->getFixtureId()) +
                  " has already sold " + to_string(fixtures[i]->getTicketsSold()) + " tickets, more than the new capacity.");
            }
        }
        Validator::requireOneOf(condition, Stadium::validConditions(), "Field condition"); 
        if (price <= 0) {
            throw InvalidDataException("Ticket price must be greater than zero.");
        }
        stadium->setSeatingCapacity(capacity);
        stadium->setFieldCondition(condition);
        stadium->setTicketPrice(price);
    }

    // Records the teams of the stadium's next scheduled fixture
    void refreshStadiumCurrentFixtures() {
        for (size_t s = 0; s < stadiums.size(); s++) {
            Fixture* next = nullptr;
            for (size_t f = 0; f < fixtures.size(); f++) {
                if (fixtures[f]->getStadium() == stadiums[s] && !fixtures[f]->isCompleted()) {
                    if (next == nullptr || fixtures[f]->getKickOff() < next->getKickOff()) {
                        next = fixtures[f];
                    }
                }
            }
            if (next == nullptr) {
                stadiums[s]->clearCurrentFixture();
            } else {
                stadiums[s]->setCurrentFixtureTeams(next->getHomeTeam(), next->getAwayTeam());
            }
        }
    }

    //=========================================================================================================
    // These functions manage the registration, assignment, updating and release of stadiums and match officials.

    

    MatchOfficial* findOfficial(int id) const {//This loops through the match official vector and searches for the id, if the id id found it returns that pointer to the match officials
        for (size_t i = 0; i < officials.size(); i++) {
            if (officials[i]->getIdNumber() == id) {
                return officials[i];
            }
        }
        return nullptr;
    }

    MatchOfficial* getOfficial(int id) const { 
        MatchOfficial* official = findOfficial(id);
        if (official == nullptr) {
            throw RecordNotFoundException("no match official with ID number " + to_string(id) + ".");
        }
        return official;
    }

    MatchOfficial* registerOfficial(int id, string name, int age, char gender, string role, string rank) {
        requireNewPersonId(id);
        MatchOfficial* official = new MatchOfficial(id, name, age, gender, role, rank);
        officials.push_back(official);
        return official;
    }

    void setOfficialAvailability(int id, bool available) {
        getOfficial(id)->setAvailable(available);
    }

    // BR3: assigns an official only if they are available and free at that date and time
    void assignOfficial(int fixtureId, int officialId) {
        Fixture* fixture = getFixture(fixtureId);
        MatchOfficial* official = getOfficial(officialId);
        if (!official->isAvailable()) {
            throw OfficialConflictException(official->getName() + " is marked unavailable.");
        }
        for (size_t i = 0; i < fixtures.size(); i++) {
            if (fixtures[i] != fixture && fixtures[i]->hasOfficial(official) &&
                fixtures[i]->clashesWith(fixture->getDate(), fixture->getTime())) {
                throw OfficialConflictException(official->getName() + " is already assigned to fixture " +
                                                to_string(fixtures[i]->getFixtureId()) + " at " +
                                                fixture->getKickOff() + ".");
            }
        }
        fixture->assignOfficial(official);
    }
    //==========================================================================================================
    //Fixtures
    //These functions manage the registration, assignment, updating and release of fixtures.

    Fixture* findFixture(int id) const { //This loops through the fixture vector and searches for the id, if the id id found it returns that pointer to the fixtures
        for (size_t i = 0; i < fixtures.size(); i++) {
            if (fixtures[i]->getFixtureId() == id) {
                return fixtures[i];
            }
        }
        return nullptr;
    }

    Fixture* getFixture(int id) const { // This throws the exception if the fixture is not found.
        Fixture* fixture = findFixture(id);
        if (fixture == nullptr) {
            throw RecordNotFoundException("no fixture with ID " + to_string(id) + ".");
        }
        return fixture;
    }

    // Creates a fixture after checking BR1, BR2 and the stadium
    Fixture* createFixture(int homeRegNo, int awayRegNo, int stadiumId, string date, string time) {
        FootballTeam* home = getTeam(homeRegNo);
        FootballTeam* away = getTeam(awayRegNo);
        Stadium* stadium = getStadium(stadiumId);
        if (home == away) { //This checkks if away and home are the same team and if they are it throws an exception.
            throw InvalidDataException("A team cannot play against itself.");
        }
        //  both teams must be registered and not suspended
        if (!home->isEligibleForFixtures()) { //This checks if the home team is eligible for fixtures
            throw TeamNotEligibleException(home->getName(), home->getLeagueStatus());
        }
        if (!away->isEligibleForFixtures()) { //This checks if the away team is eligible for fixtures
            throw TeamNotEligibleException(away->getName(), away->getLeagueStatus());
        }
        if (!stadium->isPlayable()) { //this checks if the stadium is playable and if it is not it throws an exception.
            throw InvalidDataException(stadium->getName() + "'s field is Unplayable.");
        }
        if (!Validator::isValidDate(date)) { //this checks if the date is valid and if it is not it throws an exception.
            throw InvalidDataException("Date must be a real date in the form YYYY-MM-DD.");
        }
        if (!Validator::isValidTime(time)) { //this checks if the time is valid and if it is not it throws an exception.
            throw InvalidDataException("Time must be in 24-hour HH:MM form, for example 15:30.");
        }
        // neither team may already play at this date and time,
        // and the stadium may not already be booked then
        for (size_t i = 0; i < fixtures.size(); i++) {
            if (fixtures[i]->clashesWith(date, time)) {
                if (fixtures[i]->involvesTeam(home)) {
                    throw FixtureConflictException(home->getName() + " already plays in fixture " + to_string(fixtures[i]->getFixtureId()) + " at " +
                       date + " " + time + ".");
                }
                if (fixtures[i]->involvesTeam(away)) {
                    throw FixtureConflictException(away->getName() + " already plays in fixture " + to_string(fixtures[i]->getFixtureId()) + " at " +
                       date + " " + time + ".");
                }
                if (fixtures[i]->getStadium() == stadium) {
                    throw FixtureConflictException(stadium->getName() + " is already booked for fixture " + to_string(fixtures[i]->getFixtureId()) + " at " +
                       date + " " + time + ".");
                }
            }
        }
        Fixture* fixture = new Fixture(nextFixtureId, home, away, stadium, date, time);
        fixtures.push_back(fixture);
        nextFixtureId++;
        refreshStadiumCurrentFixtures();
        return fixture;
    }
    //==============================================================================
    
   
    //This is recording the score for a particular fixture
    void recordResult(int fixtureId, int homeGoals, int awayGoals) {
        getFixture(fixtureId)->recordResult(homeGoals, awayGoals);
    }

    //Marks a fixture as completed, which means that the match has finished and the result has been recorded. 
    //It also refreshes the current fixtures for all stadiums to reflect any changes in the league's schedule.
    void completeFixture(int fixtureId) {
        getFixture(fixtureId)->complete();
        refreshStadiumCurrentFixtures();
    }

    // Does team a rank above team b? Points, then goal difference,
    // then goals scored, then name in alphabetical order.
    static bool ranksAbove(const FootballTeam* a, const FootballTeam* b) {
        if (a->getPoints() != b->getPoints()) return a->getPoints() > b->getPoints();
        if (a->getGoalDifference() != b->getGoalDifference())
            return a->getGoalDifference() > b->getGoalDifference();
        if (a->getGoalsFor() != b->getGoalsFor()) return a->getGoalsFor() > b->getGoalsFor();
        return a->getName() < b->getName();
    }

    // Returns the teams sorted into standings order (simple bubble sort)
    vector<FootballTeam*> getStandings() const {
        vector<FootballTeam*> table = teams;
        for (size_t pass = 0; pass + 1 < table.size(); pass++) {
            for (size_t i = 0; i + 1 < table.size() - pass; i++) {
                if (ranksAbove(table[i + 1], table[i])) {
                    FootballTeam* temp = table[i];
                    table[i] = table[i + 1];
                    table[i + 1] = temp;
                }
            }
        }
        return table;
    }
    //==========================================================================================
    
    //This is searching for a spectator in the league based on their ID number. 
    //It iterates through the list of spectators and checks if any spectator's ID number matches the provided id. 
    //If a match is found, it returns a pointer to that Spectator object; otherwise, it returns nullptr, 
    //indicating that no spectator with the specified ID exists in the league.
    Spectator* findSpectator(int id) const {
        for (size_t i = 0; i < spectators.size(); i++) {
            if (spectators[i]->getIdNumber() == id) {
                return spectators[i];
            }
        }
        return nullptr;
    }

    Spectator* registerSpectator(int id, string name, int age, char gender) {
        requireNewPersonId(id);
        Spectator* spectator = new Spectator(id, name, age, gender);
        spectators.push_back(spectator);
        return spectator;
    }

    // Price of a ticket order before payment. 
    double quoteTickets(int fixtureId, string category, int quantity) const {
        Fixture* fixture = getFixture(fixtureId);
        fixture->checkTicketsAvailable(quantity);
        double unitPrice = Ticket::priceFor(category, fixture->getStadium()->getTicketPrice());
        return TaxCalculator::roundMoney(unitPrice * quantity);
    }

    // Sells tickets
    // Returns the change due.
    double sellTickets(int fixtureId, int spectatorId, string category, int quantity, double payment) {
        Fixture* fixture = getFixture(fixtureId);
        Spectator* spectator = findSpectator(spectatorId);
        if (spectator == nullptr) {
            throw RecordNotFoundException("no spectator with ID number " + to_string(spectatorId) + ".");
        }
        double priceTotal = quoteTickets(fixtureId, category, quantity);
        double subtotal, gct, total;
        TaxCalculator::calculateBill(priceTotal, subtotal, gct, total);
        if (!TaxCalculator::paymentCovers(payment, total)) {
            throw InsufficientPaymentException("payment of $" + StadiumShop::moneyText(payment) +
                                               " is less than the total of $" +
                                               StadiumShop::moneyText(total) + ".");
        }
        double unitPrice = Ticket::priceFor(category, fixture->getStadium()->getTicketPrice());
        fixture->addTicketsSold(quantity);
        for (int i = 0; i < quantity; i++) {
            tickets.push_back(new Ticket(nextTicketNumber, fixture, spectator, category, unitPrice));
            nextTicketNumber++;
        }
        spectator->recordPurchase(quantity, total);
        return TaxCalculator::calculateChange(payment, total);
    }

    double getTicketRevenue(const Fixture* fixture) const {
        double revenue = 0.0;
        for (size_t i = 0; i < tickets.size(); i++) {
            if (tickets[i]->getFixture() == fixture) {
                revenue += tickets[i]->getPrice();
            }
        }
        return revenue;
    }
    //===============================================================================================
    // These functions are used when loading saved data back into the league.
    // The fixture and ticket functions also update their respective ID counters
    // to ensure that newly created fixtures and tickets receive unique numbers.
    // The toLowerCase() function converts a string to lowercase to make
    // text comparisons easier and consistent.
    void addLoadedTeam(FootballTeam* t) { teams.push_back(t); }
    void addLoadedPlayer(Player* p) { players.push_back(p); }
    void addLoadedCoach(Coach* c) { coaches.push_back(c); }
    void addLoadedOfficial(MatchOfficial* o) { officials.push_back(o); }
    void addLoadedSpectator(Spectator* s) { spectators.push_back(s); }
    void addLoadedStadium(Stadium* s) { stadiums.push_back(s); }
    void addLoadedFixture(Fixture* f) {
        fixtures.push_back(f);
        if (f->getFixtureId() >= nextFixtureId) nextFixtureId = f->getFixtureId() + 1;
    }
    void addLoadedTicket(Ticket* t) {
        tickets.push_back(t);
        if (t->getTicketNumber() >= nextTicketNumber) nextTicketNumber = t->getTicketNumber() + 1;
    }

    static string toLowerCase(string text) {
        for (size_t i = 0; i < text.size(); i++) {
            text[i] = tolower(text[i]);
        }
        return text;
    }
};

#endif
