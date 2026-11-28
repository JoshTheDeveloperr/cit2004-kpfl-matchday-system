#ifndef INPUTHELPER_H
#define INPUTHELPER_H

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <stdexcept>
using namespace std;

class InputHelper {
public:
    static string trim(const string& text) {
        size_t start = text.find_first_not_of(" \t\r\n");
        if (start == string::npos) {
            return "";
        }
        size_t end = text.find_last_not_of(" \t\r\n");
        return text.substr(start, end - start + 1);
    }

    
    static string readLine(const string& prompt) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            cout << endl << "Input ended. Exiting without saving." << endl;
            exit(0);
        }
        return trim(line);
    }

    static int readInt(const string& prompt) {
        while (true) {
            string text = readLine(prompt);
            try {
                size_t used = 0;
                int value = stoi(text, &used);
                if (used == text.size()) {
                    return value;
                }
            } catch (invalid_argument&) {
                // not a number: fall through to the message
            } catch (out_of_range&) {
                // too large for an int: fall through to the message
            }
            cout << "Please enter a whole number." << endl;
        }
    }

    static double readDouble(const string& prompt) {
        while (true) {
            string text = readLine(prompt);
            try {
                size_t used = 0;
                double value = stod(text, &used);
                if (used == text.size() && isfinite(value)) {
                    return value;
                }
            } catch (invalid_argument&) {
            } catch (out_of_range&) {
            }
            cout << "Please enter a number, for example 1500 or 1500.50." << endl;
        }
    }

    static int readMenuChoice(int lowest, int highest) {
        while (true) {
            int choice = readInt("Choose an option: ");
            if (choice >= lowest && choice <= highest) {
                return choice;
            }
            cout << "Please choose an option from the menu (" << lowest << " to " << highest << ")." << endl;
        }
    }

    // Shows a numbered list and returns the option picked
    static string readChoice(const string& label, const vector<string>& options) {
        cout << label << ":" << endl;
        for (size_t i = 0; i < options.size(); i++) {
            cout << "  " << (i + 1) << ". " << options[i] << endl;
        }
        int last = options.size();
        while (true) {
            int choice = readInt("Enter the number of your choice: ");
            if (choice >= 1 && choice <= last) {
                return options[choice - 1];
            }
            cout << "Please enter a number from 1 to " << last << "." << endl;
        }
    }

    static char readGender(const string& prompt) {
        while (true) {
            string text = readLine(prompt);
            if (text.size() == 1) {
                char g = toupper(text[0]);
                if (g == 'M' || g == 'F') {
                    return g;
                }
            }
            cout << "Please enter M or F." << endl;
        }
    }

    static bool readYesNo(const string& prompt) {
        while (true) {
            string text = readLine(prompt);
            if (text == "Y" || text == "y") return true;
            if (text == "N" || text == "n") return false;
            cout << "Please enter Y or N." << endl;
        }
    }
};

#endif
