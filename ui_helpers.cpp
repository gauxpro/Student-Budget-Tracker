#include "ui_helpers.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

using namespace std;

// ------------------------------------------------------------
// MENU
// ------------------------------------------------------------
void displayMenu() {
    cout << "\n=============================\n";
    cout << "   STUDENT BUDGET TRACKER\n";
    cout << "=============================\n";
    cout << "1. Set Budgets (Daily/Monthly/Annual)\n";
    cout << "2. Record Income\n";
    cout << "3. Record Expense\n";
    cout << "4. Track Financial Goals\n";
    cout << "5. View Financial Summary\n";
    cout << "6. Exit Program\n";
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.get();
}

// ------------------------------------------------------------
// INPUT VALIDATION
// ------------------------------------------------------------
void clearInputBuffer() {
    cin.clear();                                         // reset fail state
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard leftovers
}

int getIntInRange(const string& prompt, int min, int max) {
    int value;
    bool valid = false;

    do {
        cout << prompt;
        cin >> value;

        if (cin.fail()) {
            // user typed letters or symbols
            clearInputBuffer();
            cout << "Invalid input. Please enter a whole number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard "12abc" leftovers

        if (value < min || value > max) {
            cout << "Invalid choice. Please enter a number from "
                 << min << " to " << max << ".\n";
            continue;
        }

        valid = true;
    } while (!valid);

    return value;
}

int getMenuChoice(int min, int max) {
    string prompt = "Enter your choice (" + to_string(min) + " to " + to_string(max) + "): ";
    return getIntInRange(prompt, min, max);
}

double getPositiveDouble(const string& prompt) {
    double value;
    bool valid = false;

    do {
        cout << prompt;
        cin >> value;

        if (cin.fail()) {
            clearInputBuffer();
            cout << "Invalid input. Numbers only.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (value <= 0) {
            cout << "Amount must be greater than zero.\n";
            continue;
        }

        valid = true;
    } while (!valid);

    return value;
}

double getNonNegativeDouble(const string& prompt) {
    double value;
    bool valid = false;

    do {
        cout << prompt;
        cin >> value;

        if (cin.fail()) {
            clearInputBuffer();
            cout << "Invalid input. Numbers only.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (value < 0) {
            cout << "Amount cannot be negative.\n";
            continue;
        }

        valid = true;
    } while (!valid);

    return value;
}

string getNonEmptyString(const string& prompt) {
    string text;
    bool valid = false;

    do {
        cout << prompt;
        getline(cin, text);

        // trim spaces so "   " counts as blank
        size_t first = text.find_first_not_of(" \t");
        size_t last  = text.find_last_not_of(" \t");

        if (first == string::npos) {
            cout << "Input cannot be blank.\n";
            continue;
        }

        text = text.substr(first, last - first + 1);
        valid = true;
    } while (!valid);

    return text;
}

// ------------------------------------------------------------
// REPORTING
// ------------------------------------------------------------
// Prints one "spent / budget (percent)" line. Skips the percentage
// if the budget is 0 to avoid dividing by zero.
static void printBudgetLine(const string& label, double spent, double budget) {
    cout << left << setw(16) << label << right << fixed << setprecision(2)
         << setw(10) << spent << " / " << setw(10) << budget;

    if (budget > 0) {
        double percent = (spent / budget) * 100.0;
        cout << "  (" << setprecision(1) << percent << "%)";
        if (percent > 100.0) {
            cout << "  OVER BUDGET";
        }
    } else {
        cout << "  (no budget set)";
    }
    cout << "\n";
}

void displaySummary(const FinancialData& data) {
    double netBalance = data.totalIncome - data.totalExpense;

    cout << "\n========== FINANCIAL SUMMARY ==========\n";
    cout << fixed << setprecision(2);
    cout << left << setw(18) << "Total Income:"   << "PHP " << right << setw(12) << data.totalIncome  << "\n";
    cout << left << setw(18) << "Total Expenses:" << "PHP " << right << setw(12) << data.totalExpense << "\n";
    cout << "---------------------------------------\n";
    cout << left << setw(18) << "Net Balance:"    << "PHP " << right << setw(12) << netBalance        << "\n";

    if (netBalance < 0) {
        cout << "*** ALERT: Your account balance is negative! ***\n";
    } else {
        cout << "Account status is stable.\n";
    }

    cout << "---------------------------------------\n";
    printBudgetLine("Daily Spent:",   data.dailySpent,   data.dailyBudget);
    printBudgetLine("Monthly Spent:", data.monthlySpent, data.monthlyBudget);
    // Annual spent is not tracked separately in the pseudocode, so total expenses is used.
    printBudgetLine("Annual Spent:",  data.totalExpense, data.annualBudget);
    cout << "=======================================\n";
}