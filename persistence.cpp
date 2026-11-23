#include "persistence.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

bool loadData(const string& filename, FinancialData& data) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "No previous data found." << endl;
        return false;
    }

    string key;
    double value;

    // Each line looks like:  totalIncome 5000.00
    while (file >> key >> value) {
        if      (key == "totalIncome")   data.totalIncome   = value;
        else if (key == "totalExpense")  data.totalExpense  = value;
        else if (key == "dailySpent")    data.dailySpent    = value;
        else if (key == "monthlySpent")  data.monthlySpent  = value;
        else if (key == "dailyBudget")   data.dailyBudget   = value;
        else if (key == "monthlyBudget") data.monthlyBudget = value;
        else if (key == "annualBudget")  data.annualBudget  = value;
        else if (key == "goalTarget")    data.goalTarget    = value;
        else if (key == "goalCurrent")   data.goalCurrent   = value;
        // unknown names are ignored, so old or edited files won't crash the program
    }

    file.close();
    cout << "Data loaded successfully!" << endl;
    return true;
}

void saveData(const string& filename, const FinancialData& data) {
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Error: could not save data to " << filename << endl;
        return;
    }

    file << fixed << setprecision(2);
    file << "totalIncome "   << data.totalIncome   << "\n";
    file << "totalExpense "  << data.totalExpense  << "\n";
    file << "dailySpent "    << data.dailySpent    << "\n";
    file << "monthlySpent "  << data.monthlySpent  << "\n";
    file << "dailyBudget "   << data.dailyBudget   << "\n";
    file << "monthlyBudget " << data.monthlyBudget << "\n";
    file << "annualBudget "  << data.annualBudget  << "\n";
    file << "goalTarget "    << data.goalTarget    << "\n";
    file << "goalCurrent "   << data.goalCurrent   << "\n";

    file.close();
}
