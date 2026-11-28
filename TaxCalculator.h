#ifndef TAXCALCULATOR_H
#define TAXCALCULATOR_H
#include <cmath>
using namespace std;

class TaxCalculator {
public:
    static constexpr double GCT_RATE = 0.15;     

    //Rounds the money to two decimal places.
    static double money(double amount) {
        return round(amount * 100.0) / 100.0;
    }

    static double roundMoney(double amount) {
        return money(amount);
    }

    static bool paymentCovers(double payment, double total) {
        return money(payment) >= money(total);
    }

    // Prices already include GCT so the tax is subtracted from the total to show the GCT
    static void calculateBill(double priceTotal, double& subtotal, double& gct, double& total) {
        total = money(priceTotal);
        subtotal = money(total / (1.0 + GCT_RATE));
        gct = money(total - subtotal);
    }
// Checks if the customer's payment is enough to cover the total bill
    static bool fullPayment(double payment, double total) {
        return money(payment) >= money(total);
    }
// Calculates the change 
    static double calculateChange(double payment, double total) {
        return money(payment - total);
    }
};

#endif