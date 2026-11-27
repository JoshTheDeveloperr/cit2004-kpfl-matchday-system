#ifndef PRODUCT_H
#define PRODUCT_H
#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include "Exceptions.h"
#include "Validator.h"
using namespace std;

//Stores the products to the file 
struct ProductRecord {
    int    code;
    char   name[50];
    double price;
    int    stock;
    char   type;           // 'M' = Merchandise, 'F' = FoodItem
    char   category;       // FoodItem: 'F' = food, 'B' = beverage
    char   merchCat[20];   // Merchandise category, or FoodItem serving size
    char   merchSize[12];  // Merchandise size
};

class Product {
private:
    int productCode;
    string name;
    double price;
    int qtyInStock;

    //This 
protected:
    static void copyText(char* destination, const string& source, size_t size) {
        strncpy(destination, source.c_str(), size - 1);
        destination[size - 1] = '\0';
    }

    void fillRecords(ProductRecord& record) const {
        memset(&record, 0, sizeof(ProductRecord));
        record.code = productCode;
        copyText(record.name, name, sizeof(record.name));
        record.price = price;
        record.stock = qtyInStock;
    }

public:
    static const int MAX_PRODUCTS = 100;

    Product(int code, string n, double p, int quantity)
        : productCode(1), name(""), price(1.0), qtyInStock(0) {
        setProductCode(code);
        setProductName(n);
        setPrice(p);
        setQtyInStock(quantity);
    }
    virtual ~Product() {}

    int getProductCode() const { return productCode; }
    string getName() const { return name; }
    double getPrice() const { return price; }
    int getQtyInStock() const { return qtyInStock; }

    void setProductCode(int code) {
        if (code < 1 || code > MAX_PRODUCTS) {
            throw InvalidDataException("Product code must be between 1 and " + to_string(MAX_PRODUCTS) + ".");
        }
        productCode = code;
    }

    void setProductName(string n) {
        Validator::requireText(n, "Product name");
        if (n.size() > 49) {
            throw InvalidDataException("Product name must not be greater than 49 characters.");
        }
        name = n;
    }

    void setPrice(double p) {
        if (p <= 0) {
            throw InvalidDataException("Price must be greater than zero.");
        }
        price = p;
    }

    void setQtyInStock(int quantity) {
        if (quantity < 0) {
            throw NegativeValueException("The stock quantity can't be negative.");
        }
        qtyInStock = quantity;
    }

    void reduceStock(int quantity) {
        if (quantity <= 0) {
            throw NegativeValueException("quantity must be at least 1 (entered " +
                                         to_string(quantity) + ").");
        }
        if (quantity > qtyInStock) {
            throw InsufficientStockException(name, quantity, qtyInStock);
        }
        qtyInStock -= quantity;
    }

    void addStock(int quantity) {
        if (quantity <= 0) {
            throw NegativeValueException("restock quantity must be at least 1 (entered " +
                                         to_string(quantity) + ").");
        }
        qtyInStock += quantity;
    }

    // virtual methods
    virtual string getType() const = 0;
    virtual string getDetails() const = 0;

    // Each subclass writes its own fixed-size file record
    virtual void toRecord(ProductRecord& record) const = 0;

    virtual void display() const {
        cout << "Code " << productCode << " | " << name
             << " | " << getType() << " | " << getDetails()
             << " | $" << fixed << setprecision(2) << price
             << " | Stock " << qtyInStock << endl;
    }
};

#endif