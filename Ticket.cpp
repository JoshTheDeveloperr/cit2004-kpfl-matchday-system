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
using namespace std;

class Ticket {
private:
    int ticketNumber;
    Fixture* fixture;        
    Spectator* spectator;    
    string category;
    double price;

public:
    static vector<string> ticketCategories() {
        return {"General", "VIP"};
    }

    static double categoryBaseRate(const string& cat) {
        if (cat == "VIP") {
            return 2.0;
        }
        return 1.0;
    }

    
    static double priceFor(const string& cat, double stadiumPrice) {
        Validator::requireOneOf(cat, ticketCategories(), "Ticket category");
        return TaxCalculator::roundMoney(stadiumPrice * categoryBaseRate(cat));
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
        Validator::requireOneOf(cat, ticketCategories(), "Ticket category");
        if (p <= 0) {
            throw InvalidDataException("Ticket price must be greater than zero.");
        }
        ticketNumber = number;
        category = cat;
        price = p;
    }

    int getTicketNumber() const { return ticketNumber; }
    Fixture* getFixture() const { return fixture; }
    Spectator* getSpectator() const { return spectator; }
    string getCategory() const { return category; }
    double getPrice() const { return price; }

    void display() const {
        cout << "Ticket " << ticketNumber << " | Fixture " << fixture->getFixtureId() << " ("
             << fixture->getHomeTeam()->getName() << " vs " << fixture->getAwayTeam()->getName()
             << ") | " << category << " | $" << fixed << setprecision(2) << price
             << " | Spectator " << spectator->getName() << endl;
    }

    string toRecord() const {
        ostringstream priceText;
        priceText << fixed << setprecision(2) << price;
        return to_string(ticketNumber) + "|" + to_string(fixture->getFixtureId()) + "|" +
               to_string(spectator->getIdNumber()) + "|" + category + "|" + priceText.str();
    }
};

#endif
