#include "budget.h"

#include <iomanip>
#include <iostream>
using namespace std;
//budget config limits, asks user for each limit and stores value in 'limits'
void inputBudgetLimits(BudgetLimits &limits) {
    cout << "Enter daily budget limit: ";
    cin >> limits.daily;

    cout << "Enter monthly budget limit: ";
    cin >> limits.monthly;

    cout << "Enter annual budget limit: ";
    cin >> limits.annual;

    cout << "Budgets updated successfully!\n";
}
// warning triggers
void recordExpense(double amount, double &totalExpense,
                   double &dailySpent,double &monthlySpent) {
    totalExpense = totalExpense + amount;
    dailySpent = dailySpent + amount;
    monthlySpent = monthlySpent + amount;
}
// checks spending against the limits using elseif, daily limit is checked first
// if both limits r exceeded, it only outputs DAILY_EXCEEDED
BudgetStatus checkBudgetThreshold(double dailySpent, double dailyBudget,
                                  double monthlySpent, double monthlyBudget) {
    if (dailySpent > dailyBudget) {
        return BudgetStatus::DAILY_EXCEEDED;
    } else if (monthlySpent > monthlyBudget) {
        return BudgetStatus::MONTHLY_EXCEEDED;
    } else {
        return BudgetStatus::WITHIN_BUDGET;
    }
}
// prints value stored in checkbudget.threshold
void printBudgetStatus(BudgetStatus status) {
    if (status == BudgetStatus::DAILY_EXCEEDED) {
        cout << "WARNING: You have exceeded your daily budget limit!\n";
    } else if (status == BudgetStatus::MONTHLY_EXCEEDED) {
        cout << "WARNING: You have exceeded your monthly budget limit!\n";
    } else {
        cout << "Expense logged successfully. You are within your budget.\n";
    }
}
// goal calc & percentage formulas
double calculatePercentage(double part, double whole) {
    if (whole <= 0) {
        return 0.0;
    }
    return (part / whole) * 100.0;
}

GoalStatus checkGoalStatus(double goalCurrent, double goalTarget) {
    if (goalTarget <= 0) {
        return GoalStatus::INVALID_TARGET;
    }

    double progressPercentage = calculatePercentage(goalCurrent, goalTarget);

    if (progressPercentage >= 100.0) {
        return GoalStatus::REACHED;
    } else {
        return GoalStatus::IN_PROGRESS;
    }
}
// prints goal progress and message
void printGoalProgress(double goalCurrent, double goalTarget) {
    GoalStatus status = checkGoalStatus(goalCurrent, goalTarget);

    if (status == GoalStatus::INVALID_TARGET) {
        cout << "Goal target must be greater than zero.\n";
        return;
    }

    double progressPercentage = calculatePercentage(goalCurrent, goalTarget);
// can change setprecision for decimals
    cout << fixed << setprecision(0);
    cout << "Current Goal Progress (%): " << progressPercentage << "\n";

    if (status == GoalStatus::REACHED) {
        cout << "YOU HAVE REACHED YOUR FINANCIAL GOAL\n";
    } else {
        cout << "Keep going! You are making steady progress.\n";
    }
}
