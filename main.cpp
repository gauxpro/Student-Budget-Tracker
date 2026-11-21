

#include <iostream>
#include <string>

#include "ui_helpers.h"     // FinancialData struct, menu, validation, summary (gaux)
#include "persistence.h"    // loadData(), saveData()                          (amrie)
#include "transactions.h"   // recordIncome(), recordExpense()                 (emmy)
#include "budget.h"         // setBudgets(), trackGoals()                      (amrie)

using namespace std;



int main() {
    const string DATA_FILE = "financial_data.txt";

    // INITIALIZATION AND DATA LOADING
    bool running = true;
    FinancialData data;   // all start at 0.0

    cout << "Loading user data and previous records from local files...\n";
    if (!loadData(DATA_FILE, data)) {
        cout << "No previous records found. Starting fresh.\n";
    }

    cout << "Welcome to Student Budget & Financial Tracker!\n";

    // MAIN APPLICATION LOOP
    do {
        displayMenu();
        int choice = getMenuChoice(1, 6);   // validation loop lives inside

        // route user to appropriate sub-routine based on choice
        switch (choice) {
            case 1:
                setBudgets(data);
                break;
            case 2:
                recordIncome(data);
                break;
            case 3:
                recordExpense(data);
                break;
            case 4:
                trackGoals(data);
                break;
            case 5:
                displaySummary(data);
                break;
            case 6:
                // DATA PERSISTENCE AND EXIT HANDLING
                cout << "Saving data to local storage... Exiting application. Goodbye!\n";
                saveData(DATA_FILE, data);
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
