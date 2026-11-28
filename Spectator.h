#ifndef SPECTATOR_H
#define SPECTATOR_H

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include "Person.h"
using namespace std;

class Spectator : public Person {
private:
    int ticketsPurchased;
    double amountSpent;

public:
    // Default constructor
    Spectator() : Person(), ticketsPurchased(0), amountSpent(0.0) {}

    // Primary constructor
    Spectator(int id, string name, int age, char gender)
        : Person(id, name, age, gender), ticketsPurchased(0), amountSpent(0.0) {}

    // Accessors
    int getTicketsPurchased() const { return ticketsPurchased; }
    double getAmountSpent() const { return amountSpent; }

    // Records a completed ticket purchase
    void recordPurchase(int quantity, double amount) {
        if (quantity < 0 || amount < 0) {
            throw NegativeValueException("Purchase can't be a negative quantity or amount.");
        }
        ticketsPurchased += quantity;
        amountSpent += amount;
    }

    // Loads the ticket total
    void ticketTotals(int tickets, double amount) {
        if (tickets < 0 || amount < 0) {
            throw NegativeValueException("Spectator totals cannot be negative.");
        }
        ticketsPurchased = tickets;
        amountSpent = amount;
    }

    // Puts the saved totals back when loading from file
    void restoreTotals(int tickets, double amount) {
        ticketTotals(tickets, amount);
    }

    // Overridden methods
    string getRole() const override { return "Spectator"; }

    void display() const override {
        displayBasic();
        cout << " | Tickets bought " << ticketsPurchased << " | Spent $"
             << fixed << setprecision(2) << amountSpent << endl;
    }

    
    string toRecord() const override {
        ostringstream amountText;
        amountText << fixed << setprecision(2) << amountSpent;
        return baseRecord() + "|" + to_string(ticketsPurchased) + "|" + amountText.str();
    }
};

#endif