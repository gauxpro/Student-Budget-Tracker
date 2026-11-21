#ifndef BUDGET_H
#define BUDGET_H

struct BudgetLimits {
    double daily;
    double monthly;
    double annual;
};

void inputBudgetLimits(BudgetLimits &limits);
enum class BudgetStatus {
    WITHIN_BUDGET, DAILY_EXCEEDED, MONTHLY_EXCEEDED
};

void recordExpense(double amount, double &totalExpense,
                   double &dailySpent, double &monthlySpent);

BudgetStatus checkBudgetThreshold(double dailySpent, double dailyBudget,
                                  double monthlySpent, double monthlyBudget);

void printBudgetStatus(BudgetStatus status);

enum class GoalStatus {
    INVALID_TARGET, IN_PROGRESS, REACHED           
};

double calculatePercentage(double part, double whole);
GoalStatus checkGoalStatus(double goalCurrent, double goalTarget);
void printGoalProgress(double goalCurrent, double goalTarget);

#endif 
