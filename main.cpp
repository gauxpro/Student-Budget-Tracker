#include <iostream>
#include <string>

#include "ui_helpers.h"     // FinancialData struct, menu, validation, summary (gaux)
#include "persistence.h"    // loadData(double&), saveData(double)             (amrie)
#include "transactions.h"   // addIncome(), allExpense(), dtdSpent(), monSpent() (emmy)
#include "budget.h"         // BudgetLimits, inputBudgetLimits(), checkBudgetThreshold(),
                            // printBudgetStatus(), printGoalProgress()        (amrie)

using namespace std;

int main() {
    // INITIALIZATION AND DATA LOADING
    bool running = true;
    FinancialData data;                       // all start at 0.0
    BudgetLimits limits = {0.0, 0.0, 0.0};    // budget.h struct

    // transactions.h variables (float, as declared by emmy)
    float incomeAmount = 0.0f;
    float expenseAmount = 0.0f;
    int incomeSource = 0;
    string expenseCategory;

    // persistence.h only saves/loads ONE number (balance).
    // Loaded balance becomes the opening income so net balance stays correct.
    cout << "Loading user data and previous records from local files...\n";
    double balance = 0.0;
    loadData(balance);          // prints its own "loaded" / "no previous data" message
    data.totalIncome = balance;

    cout << "Welcome to Student Budget & Financial Tracker!\n";

    // MAIN APPLICATION LOOP
    do {
        displayMenu();
        int choice = getMenuChoice(1, 6);   // validation loop lives inside

        // route user to appropriate sub-routine based on choice
        switch (choice) {
            case 1:
                // Budget and threshold management: update budget limits
                inputBudgetLimits(limits);
                data.dailyBudget   = limits.daily;
                data.monthlyBudget = limits.monthly;
                data.annualBudget  = limits.annual;
                break;

            case 2:
                // Income flow
                incomeAmount = static_cast<float>(getPositiveDouble("Enter income amount: "));
                incomeSource = getIntInRange(
                    "Enter income source (1: Allowance, 2: Part-time, 3: Scholarship): ", 1, 3);

                data.totalIncome = addIncome(static_cast<float>(data.totalIncome), incomeAmount);

                cout << "Income added successfully!\n";
                break;

            case 3:
                // Expense flow
                expenseAmount = static_cast<float>(getPositiveDouble("Enter expense amount: "));
                expenseCategory = getNonEmptyString("Enter expense category (e.g., Food, Books, Rent): ");

                data.totalExpense = allExpense(static_cast<float>(data.totalExpense), expenseAmount);
                data.dailySpent   = dtdSpent(static_cast<float>(data.dailySpent), expenseAmount);
                data.monthlySpent = monSpent(static_cast<float>(data.monthlySpent), expenseAmount);

                cout << "Category: " << expenseCategory << "\n";

                // Real-time budget check (budget.h)
                printBudgetStatus(checkBudgetThreshold(data.dailySpent, data.dailyBudget,
                                                       data.monthlySpent, data.monthlyBudget));
                break;

            case 4:
                // Financial goal evaluation and percentage used calculation
                data.goalTarget  = getPositiveDouble("Enter financial goal target amount: ");
                data.goalCurrent = getNonNegativeDouble(
                    "Enter current savings allocated toward this goal: ");
                printGoalProgress(data.goalCurrent, data.goalTarget);
                break;

            case 5:
                displaySummary(data);
                break;

            case 6:
                // DATA PERSISTENCE AND EXIT HANDLING
                cout << "Saving data to local storage... Exiting application. Goodbye!\n";
                saveData(data.totalIncome - data.totalExpense);   // saves net balance
                running = false;
                break;

            default:
                // Safety net only. getMenuChoice() does this. just in case.
                cout << "Invalid choice. Please enter a valid menu option (1 to 6).\n";
        }

        if (running) {
            pauseScreen();
        }
    } while (running);

    return 0;
}