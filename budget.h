#ifndef BUDGET_H
#define BUDGET_H
// budget limits r grouped in one var
//stores max amount of spending
struct BudgetLimits {
    double daily; 
    double monthly;
    double annual;
};
// user set limit
// results when checking spending
void inputBudgetLimits(BudgetLimits &limits);
enum class BudgetStatus {
    WITHIN_BUDGET, DAILY_EXCEEDED, MONTHLY_EXCEEDED
};
//adds one expense to 3 totals, over all sppending, daily & monthly
void recordExpense(double amount, double &totalExpense,
                   double &dailySpent, double &monthlySpent);

BudgetStatus checkBudgetThreshold(double dailySpent, double dailyBudget,
                                  double monthlySpent, double monthlyBudget);

void printBudgetStatus(BudgetStatus status);

enum class GoalStatus {
    INVALID_TARGET, IN_PROGRESS, REACHED           
};
//formulas
double calculatePercentage(double part, double whole); // 4 visualization of progress
GoalStatus checkGoalStatus(double goalCurrent, double goalTarget); // decides the state of a goal, does not print anything (progress indicator)
void printGoalProgress(double goalCurrent, double goalTarget); // prints goal percentage and message

#endif 
