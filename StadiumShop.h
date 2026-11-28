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
              // Compares product addresses to identify if it's the same product
            if (item.product == product) {
                return &item;
            }
        }
        return nullptr;
    }
// Prints a receipt with the completed transaction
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
// Constructor initializes the shop name and starts receipt numbering at 1
    StadiumShop(string name) : shopName(name), nextReceiptNumber(1) {}

    ~StadiumShop() {
        for (Product* product : inventory) {
            delete product;
        }
    }
// Getter methods 
    const vector<Product*>& getInventory() const { return inventory; }
    const vector<SalesRecord>& getSales() const { return sales; }
    const vector<CustCart>& getCart() const { return cart; }

    // Clears the sales history and restarts receipt numbering
    void clearSales() {
        sales.clear();
        nextReceiptNumber = 1;
    }

    // Inventory 
// Searches for a product using its product code
    Product* findProduct(int code) const {
        for (Product* product : inventory) {
            if (product->getProductCode() == code) {
                return product;
            }
        }
        return nullptr;
    }
// Retrieves a product and throws an exception if the requested product does not exist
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
// Increases the stock 
    void restock(int code, int quantity) {
        getProduct(code)->addStock(quantity);
    }
// Changes the selling price
    void updatePrice(int code, double price) {
        getProduct(code)->setPrice(price);
    }
// Displays all products stored in the inventory
    void displayInventory() const {
        // Displays message if no products are available
        if (inventory.empty()) {
            cout << "The shop has no products yet." << endl;
            return;
        }
         // Calls the virtual display() method for each product
        for (Product* product : inventory) {
            product->display();   
        }
    }

    // Transactions 

    // Starts a new transaction by clearing any leftover items in the cart
    void startTransaction() { cart.clear(); }

     // Cancels the transaction by clearing out all items 
    void cancelTransaction() { cart.clear(); }

 // Checks if the shopping cart has no items
    bool cartIsEmpty() const { return cart.empty(); }

    //Adds a product to the cart 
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
        if (totalWanted > product->getQtyInStock()) {
            throw InsufficientStockException(product->getName(), totalWanted,
                                             product->getQtyInStock());
        }

        if (existingItem != nullptr) {
            existingItem->quantity += quantity;           // if it already exists in the cart it the quantity increases 
        } else {
            cart.push_back({product, quantity});          // if its a new item it adds it to the cart
        }
    }
// Removes every product from the inventory and frees its memory
void clearInventory() {
    cart.clear();   // the cart holds pointers to these products, so it is emptied first
    for (Product* product : inventory) {
        delete product;
    }
    inventory.clear();
}
    // Calculates the total of all products in the shopping cart
    double getCartPriceTotal() const {
        double sum = 0.0;
        for (const CustCart& item : cart) {
            sum += item.product->getPrice() * item.quantity;
        }
        return sum;
    }
// Calculates the subtotal, GCT and total for the shopping cart
    void calculateCartBill(double& subtotal, double& gct, double& total) const {
        TaxCalculator::calculateBill(getCartPriceTotal(), subtotal, gct, total);
    }


    double checkout(double payment, bool showReceipt = true) {
        if (cart.empty()) {
            throw InvalidDataException("The basket is empty.");
        }

        double subtotal, gct, total;
        calculateCartBill(subtotal, gct, total);
        if (!TaxCalculator::fullPayment(payment, total)) {
            throw InsufficientPaymentException("The payment: $" + moneyText(payment) +
                                               " is less than the total: $ " + moneyText(total) + ".");
        }

         // Creates a new sales record for the completed transaction
        SalesRecord sale;
        sale.receiptNumber = nextReceiptNumber++;
        // Starts the total number of items sold at zero
        sale.itemsSold = 0;
        // Processes each item in the shopping cart
        for (const CustCart& item : cart) {
            item.product->reduceStock(item.quantity); // Removes the purchased quantity from the product's stock
            sale.itemsSold += item.quantity;      //Adds it to the total items sold 
        }
         // Stores the calculated details in the sales record
        sale.subtotal = subtotal;
        sale.gct = gct;
        sale.total = total;
        sale.amountPaid = TaxCalculator::money(payment);
        sale.change = TaxCalculator::calculateChange(payment, total);

        //Adds the completed sale to the record 
        sales.push_back(sale);
        //Prints receipt for customer 
        if (showReceipt) {
            printReceipt(sale);
        }
        //Clears cart after sale 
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

    // Alias used by DataManager when loading saved sales
    void restoreSale(const SalesRecord& sale) {
        stadiumSales(sale);
    }

    static string moneyText(double amount) {
        ostringstream text;
        text << fixed << setprecision(2) << amount;
        return text.str();
    }
};

#endif