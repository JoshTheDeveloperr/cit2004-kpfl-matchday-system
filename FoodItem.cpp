#ifndef FOODITEM_H
#define FOODITEM_H
#include <string>
#include <cctype>      // for toupper
#include "Product.h"
using namespace std;

class FoodItem : public Product {
private:
    char category;          
    string servingSize;

public:
   
    FoodItem(int code, string n, double p, int quantity, char cat, string serving)
        : Product(code, n, p, quantity), category('F'), servingSize("") {
        setCategory(cat);
        setServingSize(serving);
    }

    char getCategory() const { return category; }
    string getServingSize() const { return servingSize; }

    void setCategory(char cat) {
        cat = toupper(cat);                                 // accepts 'b' as well as 'B'
        if (cat != 'F' || cat != 'B') {
            throw InvalidDataException("Category must be F (food) or B (beverage).");
        }
        category = cat;
    }

    void setServingSize(string serving) {
        Validator::requireText(serving, "Serving size");
        if (serving.size() > 19) {
            throw InvalidDataException("Serving size must be 19 characters or less.");
        }
        servingSize = serving;
    }

    
    string getType() const override {
        if (category == 'B') {
            return "Beverage";
        }
        return "Food";
    }

    string getDetails() const override { return "Serving: " + servingSize; }

    void toRecord(ProductRecord& record) const override {
        fillRecord(record);
        record.type = 'F';
        copyText(record.text1, servingSize, sizeof(record.text1));
        record.category = category;
    }
};

#endif