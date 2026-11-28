// Exceptions.h
// Custom exceptions for the KPFL Match-Day Management System.
// Every business-rule violation has its own exception class. All of them
// inherit from LeagueException, which inherits from runtime_error. One catch block for LeagueException
// therefore handles every rule violation, while each class still names the
// exact rule that was broken.
// Coordinated by: Yoanna Johnson

#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>
using namespace std;

// Base class for every KPFL exception
class LeagueException : public runtime_error {
public:
    LeagueException(const string& message) : runtime_error(message) {}
};

// General validation failure (blank name, value out of range, bad date)
class InvalidDataException : public LeagueException {
public:
    InvalidDataException(const string& detail) : LeagueException("Invalid data: " + detail) {}
};

// An ID, registration number or jersey number is already in use
class DuplicateRecordException : public LeagueException {
public:
    DuplicateRecordException(const string& detail) : LeagueException("Duplicate record: " + detail) {}
};

// A search did not find the requested record
class RecordNotFoundException : public LeagueException {
public:
    RecordNotFoundException(const string& detail) : LeagueException("Not found: " + detail) {}
};

//  an unregistered or suspended team cannot be assigned to a fixture
class TeamNotEligibleException : public LeagueException {
public:
    TeamNotEligibleException(const string& teamName, const string& status)
        : LeagueException("BR1 violated: " + teamName + " is " + status + " and cannot be assigned to a fixture.") {}
};

//  a team cannot play two fixtures at the same date and time
// (also used when a stadium is already booked at that date and time)
class FixtureConflictException : public LeagueException {
public:
    FixtureConflictException(const string& detail)  : LeagueException("BR2 violated: " + detail) {}
};

//  a match official cannot be assigned to conflicting fixtures
class OfficialConflictException : public LeagueException {
public:
    OfficialConflictException(const string& detail)  : LeagueException("BR3 violated: " + detail) {}
};

//  ticket sales cannot exceed the stadium's seating capacity
class CapacityExceededException : public LeagueException {
public:
    CapacityExceededException(int requested, int remaining)
        : LeagueException("BR4 violated: " + to_string(requested) + " ticket(s) requested but only " + to_string(remaining) +
      " seat(s) remain.") {}
};

//  match scores and quantities cannot be negative
class NegativeValueException : public LeagueException {
public:
    NegativeValueException(const string& detail)
        : LeagueException("BR5 violated: " + detail) {}
};

// players must meet the league's minimum age
class UnderagePlayerException : public LeagueException {
public:
    UnderagePlayerException(int age, int minimumAge)
        : LeagueException("BR6 violated: players must be at least " +  to_string(minimumAge) + " years old (age entered: " +
          to_string(age) + ").") {}
};

//  a transaction cannot be completed when payment is insufficient
class InsufficientPaymentException : public LeagueException {
public:
    InsufficientPaymentException(const string& detail)  : LeagueException("BR7 violated: " + detail) {}
};

//  a fixture cannot be completed until a valid result is recorded
class ResultNotRecordedException : public LeagueException {
public:
    ResultNotRecordedException(int fixtureId)
        : LeagueException("BR8 violated: fixture " + to_string(fixtureId) +  " cannot be completed until its result has been recorded.") {}
};

// A shop purchase asks for more items than are in stock
class InsufficientStockException : public LeagueException {
public:
    InsufficientStockException(const string& productName, int requested, int available)
        : LeagueException("Not enough stock of " + productName + ": " +  to_string(requested) + " requested, " +  to_string(available) + " available.") {}
};

#endif
