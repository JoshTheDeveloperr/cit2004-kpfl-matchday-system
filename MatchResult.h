//MatchResults OOp project 
//Yoanna Johnson
// Stores the scores, attendance and outcome of a football match.
// A MatchResult exists inside its Fixture through composition.
//  Match scores cannot be negative.


#ifndef MATCHRESULT_H
#define MATCHRESULT_H

#include <string>
#include "Exceptions.h"
using namespace std;

class MatchResult {
private:
    int homeGoals;
    int awayGoals;
    int attendance;

public:
    // Default constructor: initializes all values to zero.
    MatchResult() {
        homeGoals = 0;
        awayGoals = 0;
        attendance = 0;
    }

    // Primary constructor: adhering to the project requirements, that match scores and quantites can not be negative, this constructor will throw an exception if the values are negative.
    MatchResult(int home, int away, int crowd) {

        if (home < 0 || away < 0) { // this check ensures that the match scores are not negative or it willl throw an exception
            throw NegativeValueException("Match scores cannot be negative.");
        }
        else {
            homeGoals = home;// this sets the homeGoals to the value of home if it is not negative
            awayGoals = away;// this sets the awayGoals to the value of away if it is not negative
        }

        if (crowd < 0) { // this check ensures that the attendance is not negative or it will throw an exception
            throw NegativeValueException("Attendance cannot be negative.");
        }
        else {
            attendance = crowd;// this sets the attendance to the value of crowd if it is not negative
        }
    }

    // Accessors
    int getHomeGoals() const
    { 
        return homeGoals; 
    }
    int getAwayGoals() const
    { 
        return awayGoals; 
    }
    int getAttendance() const
    { 
        return attendance; 
    }

    // Updates the scores after checking that neither is negative.
    //This is a method that sets the scores of the match, it takes in two parameters, home and away, which represent the scores of the home and away teams respectively. It checks if either score is negative, and if so, throws a NegativeValueException with a message indicating that match scores cannot be negative. If both scores are valid (non-negative), it updates the homeGoals and awayGoals member variables with the provided values.
    void setScores(int home, int away) {
        if (home < 0 || away < 0) {
            throw NegativeValueException("Match scores cannot be negative (entered home " +
                                         to_string(home) + ", away " + to_string(away) + ").");
        }

        homeGoals = home;
        awayGoals = away;
    }

    // Updates attendance after checking that it is not negative.
    //This is a method that sets the attendance of the match. It takes in one parameter, crowd, which represents the number of attendees. It checks if the attendance value is negative, and if so, throws a NegativeValueException with a message indicating that attendance cannot be negative. If the attendance value is valid (non-negative), it updates the attendance member variable with the provided value.
    void setAttendance(int crowd) {
        if (crowd < 0) {
            throw NegativeValueException("Attendance cannot be negative.");
        }

        attendance = crowd;
    }

    // Returns result of the match as a string: "Home Win", "Away Win", or "Draw"
    //This is a method that determines the outcome of the match based on the scores of the home and away teams. It compares the homeGoals and awayGoals member variables to determine the result. If the home team has more goals than the away team, it returns "Home Win". If the away team has more goals than the home team, it returns "Away Win". If both teams have the same number of goals, it returns "Draw".
    string getOutcome() const {
        if (homeGoals > awayGoals) {
            return "Home Win";
        }
        else if (awayGoals > homeGoals) {
            return "Away Win";
        }
        else {
            return "Draw";
        }
    }

    // Returns a description of the match, including the winner or draw.
    string describe(const string& homeName, const string& awayName) const {
        string result = homeName + " " + to_string(homeGoals) + "-" +
                      to_string(awayGoals) + " " + awayName; //This line constructs a string that describes the match by concatenating the home team name, home team goals, away team goals, and away team name. It uses the to_string function to convert the integer values of homeGoals and awayGoals to strings for concatenation.

        string outcome = getOutcome();//This line calls the getOutcome() method to determine the outcome of the match and stores it in the outcome variable.

        if (outcome == "Home Win") {
            result += " (winner: " + homeName + ")";
        }
        else if (outcome == "Away Win") {
            result += " (winner: " + awayName + ")";
        }
        else {
            result += " (draw)";
        }

        return result;
    }
};

#endif
