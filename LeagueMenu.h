#ifndef LEAGUEMENU_H
#define LEAGUEMENU_H

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "FootballLeague.h"
#include "DataManager.h"
#include "ReportGenerator.h"
#include "SampleData.h"
#include "InputHelper.h"
#include "Merchandise.h"
#include "FoodItem.h"
using namespace std;

class LeagueMenu {
private:
    FootballLeague& league;   

    static void showError(const string& message) {
        cout << "*** " << message << endl;
    }

    static void title(const string& text) {
        cout << endl << "---- " << text << " ----" << endl;
    }



    //Ticket Menu

void ticketMenu() {
    while (true) {
        title("Ticket sales");
        cout << "1. Sell tickets for a fixture" << endl
             << "2. View seats remaining for a fixture" << endl
             << "3. Display all tickets sold" << endl
             << "0. Back" << endl;
        int choice = InputHelper::readMenuChoice(0, 3);
        if (choice == 0) return;
        try {
            if (choice == 1) {
                sellTickets();
            } else if (choice == 2) {
                Fixture* fixture = league.getFixture(InputHelper::readInt("Fixture ID: "));
                fixture->display();
                cout << "Seats remaining: " << fixture->getSeatsRemaining() << " of "
                     << fixture->getStadium()->getSeatingCapacity() << endl;
            } else if (choice == 3) {
                const vector<Ticket*>& tickets = league.getTickets();
                if (tickets.empty()) cout << "No tickets sold yet." << endl;
                for (size_t i = 0; i < tickets.size(); i++) tickets[i]->display();
            }
        } catch (LeagueException& e) {
            showError(e.what());
        }
    }
}

void sellTickets() {
    Fixture* fixture = league.getFixture(InputHelper::readInt("Fixture ID: "));
    fixture->display();
    double basePrice = fixture->getStadium()->getTicketPrice();
    cout << fixed << setprecision(2) << "Seats remaining: " << fixture->getSeatsRemaining()
         << " | General $" << Ticket::priceFor("General", basePrice)
         << " | VIP $" << Ticket::priceFor("VIP", basePrice) << " (GCT included)" << endl;

    int spectatorId = InputHelper::readInt("Spectator ID number: ");
    Spectator* spectator = league.findSpectator(spectatorId);
    if (spectator == nullptr) {
        cout << "New spectator. Please enter their details." << endl;
        string name = InputHelper::readLine("Name: ");
        int age = InputHelper::readInt("Age: ");
        char gender = InputHelper::readGender("Gender (M/F): ");
        spectator = league.registerSpectator(spectatorId, name, age, gender);
    } else {
        cout << "Spectator: " << spectator->getName() << endl;
    }

    string category = InputHelper::readChoice("Ticket category", Ticket::ticketCategories());
    int quantity = InputHelper::readInt("Number of tickets: ");
    double priceTotal = league.quoteTickets(fixture->getFixtureId(), category, quantity);   // BR4, BR5
    double subtotal, gct, total;
    TaxCalculator::calculateBill(priceTotal, subtotal, gct, total);
    cout << fixed << setprecision(2) << "Subtotal $" << subtotal << " | GCT $" << gct
         << " | Total $" << total << endl;
    double payment = InputHelper::readDouble("Amount paid ($): ");
    double change = league.sellTickets(fixture->getFixtureId(), spectator->getIdNumber(),
                                       category, quantity, payment);   // BR7
    cout << quantity << " " << category << " ticket(s) issued to " << spectator->getName()
         << ". Change: $" << fixed << setprecision(2) << change << endl;
    cout << "Seats remaining: " << fixture->getSeatsRemaining() << endl;
}



    // Stadium Shop

    void shopMenu() {
    StadiumShop& shop = league.getShop();
    while (true) {
        title("Stadium shop");
        cout << "1. Add a product" << endl
             << "2. Restock a product" << endl
             << "3. Change a product's price" << endl
             << "4. View inventory" << endl
             << "5. Start a new transaction" << endl
             << "6. Look up a product in the products file (random access)" << endl
             << "0. Back" << endl;
        int choice = InputHelper::readMenuChoice(0, 6);
        if (choice == 0) return;
        try {
            if (choice == 1) {
                addProduct();
            } else if (choice == 2) {
                int code = InputHelper::readInt("Product code: ");
                int quantity = InputHelper::readInt("Quantity delivered: ");
                shop.restock(code, quantity);
                shop.getProduct(code)->display();
            } else if (choice == 3) {
                int code = InputHelper::readInt("Product code: ");
                double price = InputHelper::readDouble("New price, GCT included ($): ");
                shop.updatePrice(code, price);
                shop.getProduct(code)->display();
            } else if (choice == 4) {
                shop.displayInventory();
            } else if (choice == 5) {
                runTransaction();
            } else if (choice == 6) {
                int code = InputHelper::readInt("Product code (1 to 100): ");
                ProductRecord record;
                if (data.retrieveProductRecord(code, record)) {
                    string type;
                    if (record.type == 'M') {
                        type = "Merchandise";
                    } else if (record.category == 'B') {
                        type = "Beverage";
                    } else {
                        type = "Food";
                    }
                    cout << "Code " << record.code << " | " << record.name << " | Type "
                         << type << " | $"
                         << fixed << setprecision(2) << record.price << " | Stock " << record.stock << endl;
                } else {
                    cout << "Slot " << code << " of the products file is empty." << endl;
                }
            }
        } catch (const LeagueException& e) {
            showError(e.what());
        } catch (const runtime_error& e) {
            showError(string("File error: ") + e.what());
        }
    }
}

void addProduct() {
    int code = InputHelper::readInt("Product code (1 to 100): ");
    if (league.getShop().findProduct(code) != nullptr) {
        throw DuplicateRecordException("The product code " + to_string(code) + " is already in use.");
    }
    cout << "1. Merchandise" << endl << "2. Food or beverage" << endl;
    int kind = InputHelper::readMenuChoice(1, 2);
    string name = InputHelper::readLine("Product name: ");
    double price = InputHelper::readDouble("Price, GCT included ($): ");
    int stock = InputHelper::readInt("Opening stock: ");
    Product* product;
    if (kind == 1) {
        string category = InputHelper::readChoice("Category", Merchandise::merchCategories());
        string size = InputHelper::readChoice("Size", Merchandise::merchSizes());
        product = new Merchandise(code, name, price, stock, category, size);
    } else {
        bool beverage = InputHelper::readYesNo("Is it a beverage? (Y/N): ");
        char category;
        if (beverage) {
            category = 'B';
        } else {
            category = 'F';
        }
        string serving = InputHelper::readLine("Serving size (for example 500 ml): ");
        product = new FoodItem(code, name, price, stock, category, serving);
    }
    league.getShop().addProduct(product);   
    cout << "Product added: ";
    product->display();
}

void runTransaction() {
    StadiumShop& shop = league.getShop();
    shop.cancelTransaction();   // ensures that the cart starts empty
    while (true) {
        cout << endl << "Basket:" << endl;
        if (shop.cartIsEmpty()) {
            cout << "  (empty)" << endl;
        }
        for (const CustCart& item : shop.getCart()) {
            cout << "  " << item.product->getName() << " x" << item.quantity << endl;
        }
        double subtotal, gct, total;
        shop.calculateCartBill(subtotal, gct, total);
        cout << fixed << setprecision(2) << "  Subtotal $" << subtotal << " | GCT $" << gct
             << " | Total $" << total << endl;
        cout << "1. Add an item" << endl << "2. Pay and complete the sale" << endl
             << "0. Cancel the transaction" << endl;
        int choice = InputHelper::readMenuChoice(0, 2);
        if (choice == 0) {
            shop.cancelTransaction();
            cout << "Transaction cancelled. No stock was changed." << endl;
            return;
        }
        try {
            if (choice == 1) {
                int code = InputHelper::readInt("Product code: ");
                int quantity = InputHelper::readInt("Quantity: ");
                shop.addToCart(code, quantity);
            } else {
                double payment = InputHelper::readDouble("Amount paid ($): ");
                double change = shop.checkout(payment);
                cout << "Sale complete. Change due: $" << fixed << setprecision(2) << change << endl;
                return;
            }
        } catch (const LeagueException& e) {
            showError(e.what());
        }
    }
}