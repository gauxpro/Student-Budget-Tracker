#include <iostream>
#include <string>
#include "transactions.h"

using namespace std;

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
