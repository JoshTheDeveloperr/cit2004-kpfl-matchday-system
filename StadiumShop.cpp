#ifndef STADIUMSHOP_H
#define STADIUMSHOP_H

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include "Product.h"
#include "TaxCalculator.h"
using namespace std;

// The customer's cart
struct CustCart {
    Product* product;
    int quantity;
};

// Stores the records of Sales 
struct SalesRecord {
    int receiptNumber;
    int itemsSold;
    double subtotal;
    double gct;
    double total;
    double amountPaid;
    double change;
};

class StadiumShop {
private:
    string shopName;
    vector<Product*> inventory;   
    vector<CustCart> cart;
    vector<SalesRecord> sales;
    int nextReceiptNumber;

    // Returns the cart item for this product, or nullptr if it isn't in the cart
    CustCart* findCartItem(Product* product) {
        for (CustCart& item : cart) {
            if (item.product == product) {
                return &item;
            }
        }
        return nullptr;
    }

    void printReceipt(const SalesRecord& sale) const {
        cout << endl << "--- " << shopName << " | Receipt #" << sale.receiptNumber << " ---" << endl;
        for (const CustCart& item : cart) {
            cout << item.product->getName() << " x" << item.quantity << endl;
        }
        cout << fixed << setprecision(2);
        cout << "Subtotal: $" << sale.subtotal << endl;
        cout << "GCT:      $" << sale.gct << endl;
        cout << "Total:    $" << sale.total << endl;
        cout << "Paid:     $" << sale.amountPaid << endl;
        cout << "Change:   $" << sale.change << endl;
    }

public:
    StadiumShop(string name) : shopName(name), nextReceiptNumber(1) {}

    ~StadiumShop() {
        for (Product* product : inventory) {
            delete product;
        }
    }

    const vector<Product*>& getInventory() const { return inventory; }
    const vector<SalesRecord>& getSales() const { return sales; }
    const vector<CustCart>& getCart() const { return cart; }

    // Empties the sales history and restarts receipt numbering
    void clearSales() {
        sales.clear();
        nextReceiptNumber = 1;
    }

    // Inventory 

    Product* findProduct(int code) const {
        for (Product* product : inventory) {
            if (product->getProductCode() == code) {
                return product;
            }
        }
        return nullptr;
    }

    Product* getProduct(int code) const {
        Product* product = findProduct(code);
        if (product == nullptr) {
            throw RecordNotFoundException("There is no product with code " + to_string(code) + ".");
        }
        return product;
    }

    // It adds products to inventory and delete duplicated products whilst throwing an exception 
    void addProduct(Product* product) {
        if (product == nullptr) {
            throw InvalidDataException("Cannot add a null product.");
        }
        if (findProduct(product->getProductCode()) != nullptr) {
            int code = product->getProductCode();
            delete product;
            throw DuplicateRecordException("The product code " + to_string(code) + " is already in use.");
        }
        inventory.push_back(product);
    }

    void restock(int code, int quantity) {
        getProduct(code)->addStock(quantity);
    }

    void updatePrice(int code, double price) {
        getProduct(code)->setPrice(price);
    }

    void displayInventory() const {
        if (inventory.empty()) {
            cout << "The shop has no products yet." << endl;
            return;
        }
        for (Product* product : inventory) {
            product->display();   
        }
    }

    // Transactions 

    void cancelTransaction() { cart.clear(); }

    bool cartIsEmpty() const { return cart.empty(); }

    
    void addToCart(int code, int quantity) {
        Product* product = getProduct(code);
        if (quantity <= 0) {
            throw InvalidDataException("There must be at least one quantity (entered " +
                                       to_string(quantity) + ").");
        }

        CustCart* existingItem = findCartItem(product);   // nullptr if not in the cart yet
        int totalWanted = quantity;
        if (existingItem != nullptr) {
            totalWanted += existingItem->quantity;        // counts what's already in the cart
        }
        if (totalWanted > product->getQuantityInStock()) {
            throw InsufficientStockException(product->getName(), totalWanted,
                                             product->getQuantityInStock());
        }

        if (existingItem != nullptr) {
            existingItem->quantity += quantity;           // if it already exists in the cart it the quantity increases 
        } else {
            cart.push_back({product, quantity});          // if its a new item it adds it to the cart
        }
    }

    double getCartPriceTotal() const {
        double sum = 0.0;
        for (const CustCart& item : cart) {
            sum += item.product->getPrice() * item.quantity;
        }
        return sum;
    }

    void calculateCartBill(double& subtotal, double& gct, double& total) const {
        TaxCalculator::calculateBill(getCartPriceTotal(), subtotal, gct, total);
    }


    double checkout(double payment) {
        if (cart.empty()) {
            throw InvalidDataException("The basket is empty.");
        }

        double subtotal, gct, total;
        calculateCartBill(subtotal, gct, total);
        if (!TaxCalculator::fullPayment(payment, total)) {
            throw InsufficientPaymentException("The payment: $" + moneyText(payment) +
                                               " is less than the total: $ " + moneyText(total) + ".");
        }

        SalesRecord sale;
        sale.receiptNumber = nextReceiptNumber++;
        sale.itemsSold = 0;
        for (const CustCart& item : cart) {
            item.product->reduceStock(item.quantity);
            sale.itemsSold += item.quantity;
        }
        sale.subtotal = subtotal;
        sale.gct = gct;
        sale.total = total;
        sale.amountPaid = TaxCalculator::money(payment);
        sale.change = TaxCalculator::calculateChange(payment, total);

        sales.push_back(sale);
        printReceipt(sale);
        cart.clear();
        return sale.change;
    }

    // Used when loading saved sales it adds the previous sales to the record and ensures the receipts are in the correct order 
    void stadiumSales(const SalesRecord& sale) {
        sales.push_back(sale);
        if (sale.receiptNumber >= nextReceiptNumber) {
            nextReceiptNumber = sale.receiptNumber + 1;
        }
    }

    static string moneyText(double amount) {
        ostringstream text;
        text << fixed << setprecision(2) << amount;
        return text.str();
    }
};

#endif