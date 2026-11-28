#ifndef TICKET_H
#define TICKET_H
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include "Fixture.h"
#include "Spectator.h"
#include "TaxCalculator.h"
#include "Validator.h"
using namespace std;

class Ticket {
private:
    int ticketNumber;
    Fixture* fixture;
    Spectator* spectator;
    string category;
    double price;

public:
 // Returns the available ticket categories
    static vector<string> ticketCategories() {
        return {"General", "VIP"};
    }
// General tickets is the normal base price and VIP is 2 times 
    static double categoryBaseRate(const string& cat) {
        if (cat == "VIP") {
            return 2.0;
        }
        return 1.0;
    }
 // Calculates the ticket price based on the category and stadium price
    static double priceFor(const string& cat, double stadiumPrice) {
        // Ensures that the selected category is valid
        Validator::requireOneOf(cat, ticketCategories(), "Ticket category");
        // Multiplies the stadium price by the category rate
        return TaxCalculator::money(stadiumPrice * categoryBaseRate(cat));
    }

    // Primary constructor
    Ticket(int number, Fixture* f, Spectator* s, string cat, double p)
        : ticketNumber(0), fixture(f), spectator(s), category("General"), price(0.0) {
        if (number <= 0) {
            throw InvalidDataException("Ticket number must be a positive whole number.");
        }
        if (f == nullptr || s == nullptr) {
            throw InvalidDataException("A ticket needs a fixture and a spectator.");
        }
        // Checks that the ticket category is either General or VIP
        Validator::requireOneOf(cat, ticketCategories(), "Ticket category");
        if (p <= 0) {
            throw InvalidDataException("Ticket price must be greater than zero.");
        }
        // Assigns the validated values to the ticket attributes
        ticketNumber = number;
        category = cat;
        price = p;
    }

 // Getter methods that provide access to the ticket information
    int getTicketNumber() const { return ticketNumber; }
    Fixture* getFixture() const { return fixture; }
    Spectator* getSpectator() const { return spectator; }
    string getCategory() const { return category; }
    double getPrice() const { return price; }

//Displays the ticket information 
    void display() const {
        cout << "Ticket " << ticketNumber << " | Fixture " << fixture->getFixtureId() << " ("
             << fixture->getHomeTeam()->getName() << " vs " << fixture->getAwayTeam()->getName()
             << ") | " << category << " | $" << fixed << setprecision(2) << price
             << " | Spectator " << spectator->getName() << endl;
    }
//Stores information to file 
    string toRecord() const {
        ostringstream priceText;
        priceText << fixed << setprecision(2) << price;
        return to_string(ticketNumber) + "|" + to_string(fixture->getFixtureId()) + "|" +
               to_string(spectator->getIdNumber()) + "|" + category + "|" + priceText.str();
    }
};

#endif
