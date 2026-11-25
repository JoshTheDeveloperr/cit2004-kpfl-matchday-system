// Validator.h
// Joshua - this class has all the checks used by the other classes before they set their attributes. if ther's an error then it throws an InvalidDataException

#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <string>
#include <vector>
#include "Exceptions.h"
using namespace std;

class Validator {
public:
    // checks a piece of text (like a name) is not blank and has no | in it. the | is not allowed because we use | to split up the fields in the text files
    static void requireText(string value, string fieldName) {
        bool hasLetter = false;
        int length = value.length();
        for (int i = 0; i < length; i++) {
            if (value[i] != ' ' && value[i] != '\t') {
                hasLetter = true;
            }
            if (value[i] == '|') {
                throw InvalidDataException(fieldName + " cannot contain the | character.");
            }
        }
        if (hasLetter == false) {
            throw InvalidDataException(fieldName + " cannot be blank.");
        }
    }

    // checkks the value is one of the options in the list (e.g. a parish or a position). the options come in a vector
    static void requireOneOf(string value, vector<string> allowed, string fieldName) {
        int count = allowed.size();
        for (int i = 0; i < count; i++) {
            if (allowed[i] == value) {
                return; // found it so its fine
            }
        }

        // not found, so make a list of the options for the error message
        string list = "";
        for (int i = 0; i < count; i++) {
            if (i > 0) {
                list = list + ", ";
            }
            list = list + allowed[i];
        }
        throw InvalidDataException(fieldName + " must be one of: " + list + ".");
    }

    // leap year rule because why not lol: divisible by 4 but not 100, unless its divisible by 400
    static bool isLeapYear(int year) {
        if (year % 400 == 0) {
            return true;
        }
        if (year % 100 == 0) {
            return false;
        }
        if (year % 4 == 0) {
            return true;
        }
        return false;
    }

    // true if every character in the text is a number 0-9
    static bool isAllDigits(string text) {
        int length = text.length();
        if (length == 0) {
            return false;
        }
        for (int i = 0; i < length; i++) {
            if (text[i] < '0' || text[i] > '9') {
                return false;
            }
        }
        return true;
    }

    // dates have to be typed as YYYY-MM-DD (e.g. 2026-11-28)
    static bool isValidDate(string date) {
        // check the length and that the dashes are in the right place first
        if (date.length() != 10) {
            return false;
        }
        if (date[4] != '-' || date[7] != '-') {
            return false;
        }

        // cut the date up into year, month and day
        string yearText = date.substr(0, 4);
        string monthText = date.substr(5, 2);
        string dayText = date.substr(8, 2);
        if (isAllDigits(yearText) == false || isAllDigits(monthText) == false || isAllDigits(dayText) == false) {
            return false;
        }

        int year = stoi(yearText);
        int month = stoi(monthText);
        int day = stoi(dayText);

        if (year < 2000 || year > 2100) {
            return false;
        }
        if (month < 1 || month > 12) {
            return false;
        }

        // figure  out how many days the month has
        int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        int maxDay = daysInMonth[month - 1];
        if (month == 2 && isLeapYear(year)) {
            maxDay = 29;
        }

        if (day < 1 || day > maxDay) {
            return false;
        }
        return true;
    }

    // times have to be 24 hour HH:MM (e.g. 15:00)
    static bool isValidTime(string time) {
        if (time.length() != 5) {
            return false;
        }
        if (time[2] != ':') {
            return false;
        }

        string hourText = time.substr(0, 2);
        string minuteText = time.substr(3, 2);
        if (isAllDigits(hourText) == false || isAllDigits(minuteText) == false) {
            return false;
        }

        int hour = stoi(hourText);
        int minute = stoi(minuteText);
        if (hour < 0 || hour > 23) {
            return false;
        }
        if (minute < 0 || minute > 59) {
            return false;
        }
        return true;
    }
};

#endif