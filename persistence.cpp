#include <iostream>
#include <fstream>
#include "persistence.h"

using namespace std;

void saveData (double balance)
{
    ofstream file("budget.txt");
    if (file.is_open())
    {
        file << balance;
        file.close();
    }

}

void loadData(double &balance)
{
    ifstream file("budget.txt");
    if (file.is_open())
    {
        file >> balance;
        file.close();

        cout << "Data loaded successfully!"<< endl;
    }
    else 
    {
        cout << "No previous data found" << endl;
    }
}

