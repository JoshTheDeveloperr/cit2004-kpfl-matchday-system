#ifndef MERCHANDISE_H
#define MERCHANDISE_H
#include <string>
#include <vector>
#include "Product.h"
using namespace std;

class Merchandise : public Product {
private:
    string category;
    string size;

public:
 // Returns the list of merchandise categories
    static vector<string> merchCategories() {
        return {"Jersey", "Flag", "Cap", "Other"};
    }
//Returns the lsit of merchandise sizes 
    static vector<string> merchSizes() {
        return {"S", "M", "L", "XL"};
    }
// Constructor initializes the inherited Product information and the merchandise attributes
    Merchandise(int code, string n, double p, int quantity, string cat, string sz)
        : Product(code, n, p, quantity), category("Other"), size("M") {
        setCategory(cat);
        setSize(sz);
    }
//getters 
    string getCategory() const { return category; }
    string getSize() const { return size; }

    //validated setters
    //Ensures the merch category entered matches the Merchandise categories listed
    void setCategory(string cat) {
        Validator::requireOneOf(cat, merchCategories(), "Merchandise category");
        category = cat;
    }
//only the approved sizes are accepted 
    void setSize(string sz) {
        Validator::requireOneOf(sz, merchSizes(), "Size");
        size = sz;
    }
// Overrides the base class method to identify the product as merchandise
    string getType() const override { return "Merchandise"; }

// Returns the merchandise category and size 
    string getDetails() const override { return category + ", size " + size; }

     // Converts the merchandise object into a ProductRecord for file storage
    void toRecord(ProductRecord& record) const override {
        fillRecords(record);
        record.type = 'M';
        // Stores the merchandise category
        copyText(record.merchCat, category, sizeof(record.merchCat));
        copyText(record.merchSize, size, sizeof(record.merchSize));
    }
};

#endif
