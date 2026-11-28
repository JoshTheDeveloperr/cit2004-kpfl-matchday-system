// Done by: Michael McNamee 2508109

#ifndef FIXTURE_H
#define FIXTURE_H

#include <algorithm>
#include <iostream>
#include <string>
#include <vector> // To store data within an array without any manual modifications.

#include "FootballTeam.h"
#include "Validator.h"
#include "Stadium.h"
#include "MatchOfficial.h"
#include "MatchResult.h"
#include "Exceptions.h"

using namespace std;

class Fixture {

private:

    int fixtureId;
    FootballTeam* homeTeam;
    FootballTeam* awayTeam;
    Stadium* stadium;
    string date;                        
    string time;
    string status;
    vector <MatchOfficial*> officials;
    MatchResult result;
    bool resultRecorded;
    int ticketsSold;

public:

    //Setting the maximum number of officials.
    static int maxOfficials()
    {
        return 4;
    }

    // The Primary Constructor for the Fixture class, which initializes the fixture with the provided parameters to define the business/fixture rules.
    Fixture(int id, FootballTeam* home, FootballTeam* away, Stadium* venue, string d, string t): fixtureId(id), homeTeam(home), awayTeam(away), stadium(venue),
        status("Scheduled"), resultRecorded(false), ticketsSold(0) {

        if (id <= 0)
        {
            throw InvalidDataException("Fixture ID must be a positive whole number.");
        }
        if (home == nullptr || away == nullptr || venue == nullptr)
        {
            throw InvalidDataException("A fixture needs two teams and a stadium.");
        }
        if (home == away)
        {
            throw InvalidDataException("A team cannot play against itself.");
        }
        setDate(d);
        setTime(t);
    }

    // Accessors.
    int getFixtureId() const
    {
        return fixtureId;
    }

    FootballTeam* getHomeTeam() const
    {
        return homeTeam;
    }

    FootballTeam* getAwayTeam() const
    {
        return awayTeam;
    }

    Stadium* getStadium() const
    {
        return stadium;
    }

    string getDate() const
    {
        return date;
    }

    string getTime() const
    {
        return time;
    }

    string getStatus() const
    {
        return status;
    }

    bool isCompleted() const
    {
        return status == "Completed";
    }

    bool hasResult() const
    {
        return resultRecorded;
    }

    const MatchResult& getResult() const
    {
        return result;
    }

    const vector<MatchOfficial*>& getOfficials() const
    {
        return officials;
    }

    int getTicketsSold() const
    {
        return ticketsSold;
    }

    int getSeatsRemaining() const
    {
        return stadium->getSeatingCapacity() - ticketsSold;
    }

    // Sorts in date order, for example "2026-11-28 15:00"
    string getKickOff() const
    {
        return date + " " + time;
    }

    // Mutators.
    void setDate(string d)
    {
        if (!Validator::isValidDate(d))
        {
            throw InvalidDataException("Date must be a real date in the form YYYY-MM-DD.");
        }
        date = d;
    }

    void setTime(string t)
    {
        if (!Validator::isValidTime(t))
        {
            throw InvalidDataException("Time must be in 24-hour HH:MM form, for example 15:30.");
        }
        time = t;
    }

    // clashesWith() and involvesTeam() help the league avoid double-booking.
    bool clashesWith(const string& d, const string& t) const
    {
        return date == d && time == t;
    }

    bool involvesTeam(const FootballTeam* team) const
    {
        return homeTeam == team || awayTeam == team;
    }

    bool hasOfficial(const MatchOfficial* official) const
    {
        return find(officials.begin(), officials.end(), official) != officials.end();
    }

    // assignOfficial() adds an official only if the fixture is not completed, the official is not already assigned, and the maximum of 4 is not exceeded.
    void assignOfficial(MatchOfficial* official)
    {
        if (isCompleted())
        {
            throw InvalidDataException("Officials cannot be assigned to a completed fixture.");
        }
        if (hasOfficial(official))
        {
            throw DuplicateRecordException(
                official->getName() + " is already assigned to this fixture.");
        }
        if ((int)officials.size() >= maxOfficials())
        {
            throw InvalidDataException(
                "A fixture can have at most " + to_string(maxOfficials()) + " officials.");
        }
        officials.push_back(official);
    }

    // Records or corrects the score. Allowed until the fixture is completed.
    void recordResult(int homeGoals, int awayGoals)
    {
        if (isCompleted())
        {
            throw InvalidDataException(
                "Fixture " + to_string(fixtureId) + " is already completed; its result is final.");
        }
        result = MatchResult(homeGoals, awayGoals, ticketsSold);   // may throw (BR5)
        resultRecorded = true;
    }

    // Completes the fixture and updates both teams' standings
    void complete()
    {
        if (isCompleted())
        {
            throw InvalidDataException(
                "Fixture " + to_string(fixtureId) + " is already completed.");
        }
        if (!resultRecorded)
        {
            throw ResultNotRecordedException(fixtureId);
        }
        result.setAttendance(ticketsSold);
        homeTeam->recordMatch(result.getHomeGoals(), result.getAwayGoals());
        awayTeam->recordMatch(result.getAwayGoals(), result.getHomeGoals());
        status = "Completed";
    }

    // Tickets sold cannot exceed the seating capacity.
    void checkTicketsAvailable(int quantity) const
    {
        if (quantity <= 0) {
            throw NegativeValueException("ticket quantity must be at least 1.");
        }
        if (isCompleted()) {
            throw InvalidDataException("Tickets cannot be sold for a completed fixture.");
        }

        if (quantity > getSeatsRemaining()) {
            throw CapacityExceededException(quantity, getSeatsRemaining());
        }
    }

    void addTicketsSold(int quantity)
    {
        checkTicketsAvailable(quantity);
        ticketsSold += quantity;
    }

    // Used when loading saved data.
    void restoreState(string savedStatus, int sold, bool hasSavedResult, int homeGoals,
        int awayGoals, int attendance)
    {
        if (savedStatus != "Scheduled" && savedStatus != "Completed")
        {
            throw InvalidDataException("Unknown fixture status: " + savedStatus);
        }
        if (sold < 0 || sold > stadium->getSeatingCapacity())
        {
            throw InvalidDataException("Saved tickets sold is outside the stadium's capacity.");
        }
        ticketsSold = sold;
        resultRecorded = hasSavedResult;
        if (hasSavedResult)
        {
            result = MatchResult(homeGoals, awayGoals, attendance);
        }
        status = savedStatus;
    }

    void display() const {
        cout << "Fixture " << fixtureId << " | " << date << " " << time << " | " << homeTeam->getName() << " vs " << awayTeam->getName() << " | " << stadium->getName() << " | " << status;
        if (resultRecorded) {

            cout << " | Score " << result.getHomeGoals() << "-" << result.getAwayGoals();
        }

        cout << " | Officials " << officials.size() << " | Tickets " << ticketsSold
            << "/" << stadium->getSeatingCapacity() << endl;
    }

    /* Converts the fixture into one line of text for saving to a file.
       Fields are separated by "|" and the officials' IDs are joined with commas.*/
    string toRecord() const
    {
        string officialIds;
        for (size_t i = 0; i < officials.size(); i++)
        {
            if (i > 0)
            {
                officialIds += ",";
            }
            officialIds += to_string(officials[i]->getIdNumber());
        }
        return to_string(fixtureId) + "|" + to_string(homeTeam->getRegistrationNumber()) + "|" + to_string(awayTeam->getRegistrationNumber()) + "|" + to_string(stadium->getStadiumId()) + "|" + date + "|" + time + "|" + status + "|" +
            to_string(ticketsSold) + "|" + (resultRecorded ? "1" : "0") + "|" +
            to_string(result.getHomeGoals()) + "|" +
            to_string(result.getAwayGoals()) + "|" +
            to_string(result.getAttendance()) + "|" + officialIds;
    }
};

#endif