#include <iostream>
#include <string>
#include "transactions.h"    //custom header for transaction types and declarations

using namespace std;

float addIncome(float totalIncome, float incomeAmount) {        //adds new income entry to the running income total.
    return totalIncome + incomeAmount;
}

float allExpense(float totalExpense, float expenseAmount) {    //adds a new expense entry to the cumulative expense total.
    return totalExpense + expenseAmount;
}

float dtdSpent(float dailySpent, float expenseAmount) {        //calculates how much the user spends in a day
    return dailySpent + expenseAmount;
}

float monSpent(float monthlySpent, float expenseAmount) {    //calculates how much the user spends in a month
    return monthlySpent + expenseAmount;
}
