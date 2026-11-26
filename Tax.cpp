#ifndef TAXCALCULATOR_H
#define TAXCALCULATOR_H

#include <cmath>
using namespace std;

class TaxCalculator {
public:
    static constexpr double GCT_RATE = 0.15;       // all listed prices include 15% GCT

    // Returns the amount as money: dollars with 2 decimal places
    static double money(double amount) {
        return round(amount * 100.0) / 100.0;
    }

    // Prices already include GCT, so the tax is pulled out of the total
    static void calculateBill(double priceTotal, double& subtotal, double& gct, double& total) {
        total = money(priceTotal);
        subtotal = money(total / (1.0 + GCT_RATE));
        gct = money(total - subtotal);
    }

    static bool fullPayment(double payment, double total) {
        return money(payment) >= money(total);
    }

    static double calculateChange(double payment, double total) {
        return money(payment - total);
    }
};

#endif