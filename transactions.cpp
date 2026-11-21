#include <iostream>
#include <string>
#include "transactions.h"

using namespace std;


int main() {

    char sbts;  //ung sbts para lang sa switch case meaning lang niya is student budget tracking system

    float totalIncome = 0.0;
    float totalExpense = 0.0;
    float dailySpent = 0.0;
    float monthlySpent = 0.0;
    float incomeAmount = 0.0;
    float expenseAmount = 0.0;
    int incomeSource = 0;
    string expenseCategory;

    switch (sbts) {
        case 2:

        cout << "Enter income amount: ";
        cin >> incomeAmount;

        cout << "Enter income source (1: Allowance, 2: Part-time, 3: Scholarship): ";
        cin >> incomeSource;

        totalIncome = addIncome(totalIncome, incomeAmount);

        cout << "Income added successfully!\n";
        break;

        case 3: 

        cout << "Enter expense amount: ";
        cin >> expenseAmount;

        cout << "Enter expense category: ";
        cin >> expenseCategory;

        totalExpense = allExpense(totalExpense, expenseAmount);
        dailySpent = dtdSpent(dailySpent, expenseAmount);
        monthlySpent = monSpent(monthlySpent, expenseAmount);
        break;

    }

    return 0;
}

float addIncome(float totalIncome, float incomeAmount) {
    return totalIncome + incomeAmount;
}

float allExpense(float totalExpense, float expenseAmount) {
    return totalExpense + expenseAmount;
}

float dtdSpent(float dailySpent, float expenseAmount) {
    return dailySpent + expenseAmount;
}

float monSpent(float monthlySpent, float expenseAmount) {
    return monthlySpent + expenseAmount;
}
