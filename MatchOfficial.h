//Done by: Michael McNamee 2508109

#ifndef MATCHOFFICIAL_H
#define MATCHOFFICIAL_H

#include <iostream>
#include <string>
#include <vector> // To store data within an array without any manual modifications.

#include "Person.h"
#include "Exceptions.h"

using namespace std;

class MatchOfficial : public Person {

private:

    string officiatingRole;
    string rank;
    bool available;

public:

    static vector <string> validRoles()
    {
        return { "Referee", "Assistant Referee", "Fourth Official" };
    }

    static vector<string> validRanks()
    {
        return { "FIFA", "National", "Regional" };
    }

    //The Default Constructor creates an official with default values (Referee, Regional rank, available).
    MatchOfficial()
        : Person(), officiatingRole("Referee"), rank("Regional"), available(true)
    {}

    //The role and rank start with default values, then the setters check and store the real ones in the Primary Constructor.
    MatchOfficial(int id, string n, int a, char g, string role, string r)
        : Person(id, n, a, g), officiatingRole("Referee"), rank("Regional"), available(true)
    {
        //ALL OFFICIALS MUST BE ADULTS!
        if (a < 18)
        {
            throw InvalidDataException("Match officials must be at least 18 years old.");
        }
        setOfficiatingRole(role);
        setRank(r);
    }

    //Accessors
    string getOfficiatingRole() const
    {
        return officiatingRole;
    }

    string getRank() const
    {
        return rank;
    }

    bool isAvailable() const
    {
        return available;
    }

    
    //Mutators
    
    //The role and rank must be one of the allowed values, otherwise an exception is thrown.
    void setOfficiatingRole(string role)
    {
        Validator::requireOneOf(role, validRoles(), "Officiating role");
        officiatingRole = role;
    }

    void setRank(string r)
    {
        Validator::requireOneOf(r, validRanks(), "Rank");
        rank = r;
    }

    void setAvailable(bool a)
    {
        available = a;
    }

    //These overriden methods replace the versions in Person so that an official behaves as a Match Official.
    string getRole() const override
    {
        return "Match Official";
    }

    void display() const override
    {
        displayBasic();
        cout << " | " << officiatingRole << " | " << rank << " rank | "
            << (available ? "Available" : "Unavailable") << endl;
    }

    // Converts the official into one line of text for saving to a file.
    string toRecord() const override
    {
        return baseRecord() + "|" + officiatingRole + "|" + rank + "|" +
            (available ? "1" : "0");
    }
};

#endif