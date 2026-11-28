// Done by: Michael McNamee 2508109

#ifndef STADIUM_H
#define STADIUM_H

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#include "FootballTeam.h"
#include "Validator.h"
#include "Exceptions.h"

using namespace std;

class Stadium {
private:

    int stadiumId;
    string name;
    string location;
    int seatingCapacity;
    string fieldCondition;
    double ticketPrice;
    FootballTeam* currentHomeTeam;
    FootballTeam* currentAwayTeam;

public:

    //Returns the list of allowed field conditions.
    static vector<string> validConditions() {
        return { "Excellent", "Good", "Fair", "Unplayable" };
    }

    // The Primary constructor to define the parameters of the Stadium itself.
    Stadium(int id, string n, string loc, int capacity, string condition, double price) : stadiumId(0), name(""), location(""), seatingCapacity(1), fieldCondition("Good"),
        ticketPrice(0.0), currentHomeTeam(nullptr), currentAwayTeam(nullptr)
    {
        setStadiumId(id);
        setName(n);
        setLocation(loc);
        setSeatingCapacity(capacity);
        setFieldCondition(condition);
        setTicketPrice(price);
    }

    // Accessors
    int getStadiumId() const
    {
        return stadiumId;
    }

    string getName() const
    {
        return name;
    }

    string getLocation() const
    {
        return location;
    }

    int getSeatingCapacity() const
    {
        return seatingCapacity;
    }

    string getFieldCondition() const
    {
        return fieldCondition;
    }

    double getTicketPrice() const
    {
        return ticketPrice;
    }

    FootballTeam* getCurrentHomeTeam() const
    {
        return currentHomeTeam;
    }

    FootballTeam* getCurrentAwayTeam() const
    {
        return currentAwayTeam;
    }

    // A stadium whose field is unplayable cannot host a fixture.
    bool isPlayable() const
    {
        return fieldCondition != "Unplayable";
    }

    // Mutators
    void setStadiumId(int id)
    {
        if (id <= 0)
        {
            throw InvalidDataException("Stadium ID must be a positive whole number.");
        }
        stadiumId = id;
    }

    void setName(string n)
    {
        Validator::requireText(n, "Stadium name");
        name = n;
    }

    void setLocation(string loc)
    {
        Validator::requireText(loc, "Location");
        location = loc;
    }

    void setSeatingCapacity(int capacity)
    {
        if (capacity <= 0)
        {
            throw InvalidDataException("Seating capacity must be greater than zero.");
        }
        seatingCapacity = capacity;
    }

    void setFieldCondition(string condition)
    {
        Validator::requireOneOf(condition, validConditions(), "Field condition");
        fieldCondition = condition;
    }

    void setTicketPrice(double price)
    {
        if (price <= 0)
        {
            throw InvalidDataException("Ticket price must be greater than zero.");
        }
        ticketPrice = price;
    }

    //Records the teams in the fixture that is using the stadium.
    void setCurrentFixtureTeams(FootballTeam* home, FootballTeam* away)
    {
        currentHomeTeam = home;
        currentAwayTeam = away;
    }

    // Used when the fixture is finished, so the stadium has no current fixture.
    void clearCurrentFixture()
    {
        currentHomeTeam = nullptr;
        currentAwayTeam = nullptr;
    }

    // Prints the stadium's details on one line: id, name, location, capacity, field condition and ticket price (2 decimal places).
    void display() const
    {
        cout << "Stadium " << stadiumId << " | " << name << " | " << location << " | Capacity " << seatingCapacity << " | Field " << fieldCondition
            << " | Ticket $" << fixed << setprecision(2) << ticketPrice
            << " | Current fixture: ";
        if (currentHomeTeam != nullptr && currentAwayTeam != nullptr)
        {
            cout << currentHomeTeam->getName() << " vs " << currentAwayTeam->getName();
        }
        else
        {
            cout << "none scheduled";
        }
        cout << endl;
    }

    /*Converts the stadium into one line of text for saving to a file.
     Fields are separated by "|".*/
    string toRecord() const
    {
        ostringstream out;
        out << stadiumId << "|" << name << "|" << location << "|" << seatingCapacity << "|" << fieldCondition << "|" << fixed << setprecision(2) << ticketPrice;
        return out.str();
    }
};

#endif