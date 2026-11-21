#ifndef UI_HELPERS_H
#define UI_HELPERS_H

#include <string>

using namespace std;

// data structure 
struct FinancialData {
    double totalIncome    = 0.0;
    double totalExpense   = 0.0;
    double dailySpent     = 0.0;
    double monthlySpent   = 0.0;
    double dailyBudget    = 0.0;
    double monthlyBudget  = 0.0;
    double annualBudget   = 0.0;
    double goalTarget     = 0.0;
    double goalCurrent    = 0.0;
};

// menu
void displayMenu();
void pauseScreen();                      

// input validation
void clearInputBuffer();                 // resets cin after bad input

// Integer between min and max (inclusive). Loops until valid.
int getIntInRange(const string& prompt, int min, int max);

// Menu choice (wrapper around getIntInRange).
int getMenuChoice(int min, int max);

// Number greater than 0 (income/expense amounts, goal target).
double getPositiveDouble(const string& prompt);

//0+ value budget.
double getNonNegativeDouble(const string& prompt);

//no empty text (expense category).
string getNonEmptyString(const string& prompt);

// report summary:
//  total, net balance, negative balance alert,  budget usage.
void displaySummary(const FinancialData& data);

#endif