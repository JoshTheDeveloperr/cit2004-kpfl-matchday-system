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
    static vector<string> merchCategories() {
        return {"Jersey", "Flag", "Cap", "Other"};
    }

    static vector<string> merchSizes() {
        return {"S", "M", "L", "XL"};
    }

    Merchandise(int code, string n, double p, int quantity, string cat, string sz)
        : Product(code, n, p, quantity), category("Other"), size("M") {
        setCategory(cat);
        setSize(sz);
    }

    string getCategory() const { return category; }
    string getSize() const { return size; }

    void setCategory(string cat) {
        Validator::requireOneOf(cat, merchCategories(), "Merchandise category");
        category = cat;
    }

    void setSize(string sz) {
        Validator::requireOneOf(sz, merchSizes(), "Size");
        size = sz;
    }

    string getType() const override { return "Merchandise"; }

    string getDetails() const override { return category + ", size " + size; }

    void toRecord(ProductRecord& record) const override {
        fillRecords(record);
        record.type = 'M';
        copyText(record.merchCat, category, sizeof(record.merchCat));
        copyText(record.merchSize, size, sizeof(record.merchSize));
    }
};

#endif
