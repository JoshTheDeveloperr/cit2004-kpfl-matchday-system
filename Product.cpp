#ifndef PRODUCT_H
#define PRODUCT_H
#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include "Exceptions.h"
#include "Validator.h"
using namespace std;

struct ProductRecord {
    int    code;
    char   name[50];
    double price;
    int    stock;
    char   type;         //Type of item
    char   category;     // FoodItem: 'F' = food, 'B' = beverage
    char   merchCat[20];    // Merchandise category, or FoodItem serving size
    char   merchSize[12];    // Merch size 
};

class Product {
private:
	int productCode;
	String productName;
	double taxedPrice;
	int qtyInStock;
protected:
 static void copyText(char* destination, const string& source, size_t size) {
        strncpy(destination, source.c_str(), size - 1);
        destination[size - 1] = '\0';
    }

void fillRecords (ProductRecords& record) const {
        memset(&record, 0, sizeof(ProductRecords));
        record.code = productCode;
        copyText(record.name, name, sizeof(record.name));
        record.taxedprice = taxedprice;
        record.stock = qtyInStock;
    }

public: 
	static const int MAX_PRODUCTS = 100;

Product(int code, string n, double p, int quantity)
        : productCode(1), name(""), price(1.0), quantityInStock(0) {
        setProductCode(code);
        setProductName(n);
        setPrice(p);
        setQtyInStock(quantity);
    }
virtual ~Product(){}

int getProductCode() const { return productCode; }
    string getName() const { return name; }
    double getPrice() const { return price; }
    int getQtyInStock() const { return qtyInStock; }

setProductCode(int code){
if (code < 1 || code> Product::MAX_PRODUCTS){
	throw InvalidDataException("Product code must be between 1 and " + to_string(MAX_PRODUCTS) + ".");
}
productCode = code;
}

setProductName (string n){
validator::requireText(n,"Product name");
if(n.size()>49){
throw InvalidDataException ("Product name must not be greater than 49 characters.");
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
            throw InsufficientStockException(name, quantity, quantityInStock);
        }
        qtyInStock -= quantity;
    }

 void addStock(int quantity) {
        if (quantity <= 0) {
            throw NegativeValueException("restock quantity must be at least 1 (entered " +
                                         to_string(quantity) + ").");
        }
        quantityInStock += quantity;
    }
 // Pure virtual methods: each kind of product describes itself
    virtual string getType() const = 0;
    virtual string getDetails() const = 0;

    // Each subclass writes its own fixed-size file record
    virtual void toRecord(ProductRecord& record) const = 0;

    // Common display; the type and details come from the subclass at run time
   virtual void display() const {
    cout << "Code " << productCode << " | " << name
         << " | " << getType() << " | " << getDetails()
         << " | $" << fixed << setprecision(2) << price
         << " | Stock " << qtyInStock << endl;
}

#endif
