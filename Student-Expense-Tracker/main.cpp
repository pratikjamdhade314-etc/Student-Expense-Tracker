
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
#include <cmath>
using namespace std;

// Store expense details
struct Expense
{
    string item;
    string category;
    double amount;
};

// Add a new expense
void addExpense(vector<Expense>& expenses)
{
    Expense e;

    cout << "\nEnter item name: ";
    getline(cin, e.item);

    if (e.item.empty() || e.item.find('|') != string::npos)
    {
        cout << "Invalid item name!\n";
        return;
    }

    cout << "Enter category: ";
    getline(cin, e.category);

    if (e.category.empty() || e.category.find('|') != string::npos)
    {
        cout << "Invalid category!\n";
        return;
    }

    cout << "Enter amount: ";

    if (!(cin >> e.amount) || !isfinite(e.amount) || e.amount <= 0)
    {
        cout << "Invalid amount! Enter a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    expenses.push_back(e);

    cout << "\nExpense added successfully!\n";
}

// Display all expenses
void displayExpenses(const vector<Expense>& expenses)
{
    if (expenses.empty())
    {
        cout << "\nNo expenses available.\n";
        return;
    }

    cout << "\n----------- ALL EXPENSES -----------\n";

    cout << left << setw(22) << "Item"
         << setw(18) << "Category"
         << "Amount (Rs)\n";

    for (const Expense& e : expenses)
    {
        cout << left << setw(22) << e.item
             << setw(18) << e.category
             << fixed << setprecision(2) << e.amount << "\n";
    }
}

// Calculate total expenses
void calculateTotal(const vector<Expense>& expenses)
{
    double total = 0;

    for (const Expense& e : expenses)
    {
        total += e.amount;
    }

    cout << "\nTotal Expenses: Rs "
         << fixed << setprecision(2) << total << "\n";
}

// Search expenses by category
void searchCategory(const vector<Expense>& expenses)
{
    string category;
    bool found = false;

    cout << "\nEnter category to search: ";
    getline(cin, category);

    for (const Expense& e : expenses)
    {
        if (e.category == category)
        {
            cout << e.item << " - Rs "
                 << fixed << setprecision(2)
                 << e.amount << "\n";

            found = true;
        }
    }

    if (!found)
    {
        cout << "No expenses found in this category.\n";
    }
}

// Find the highest expense
void highestExpense(const vector<Expense>& expenses)
{
    if (expenses.empty())
    {
        cout << "\nNo expenses available.\n";
        return;
    }

    size_t highest = 0;

    for (size_t i = 1; i < expenses.size(); i++)
    {
        if (expenses[i].amount > expenses[highest].amount)
        {
            highest = i;
        }
    }

    cout << "\nHighest Expense:\n";
    cout << "Item: " << expenses[highest].item << "\n";
    cout << "Category: " << expenses[highest].category << "\n";
    cout << "Amount: Rs "
         << fixed << setprecision(2)
         << expenses[highest].amount << "\n";
}

// Save expenses to file
void saveExpenses(const vector<Expense>& expenses)
{
    ofstream file("expenses.txt");

    if (!file)
    {
        cout << "Error saving expenses!\n";
        return;
    }

    for (const Expense& e : expenses)
    {
        file << e.item << "|"
             << e.category << "|"
             << setprecision(17) << e.amount << "\n";
    }

    cout << "Expenses saved successfully!\n";
}

// Load saved expenses from file
void loadExpenses(vector<Expense>& expenses)
{
    ifstream file("expenses.txt");
    string line;

    while (getline(file, line))
    {
        size_t first = line.find('|');

        if (first == string::npos)
            continue;

        size_t second = line.find('|', first + 1);

        if (second == string::npos)
            continue;

        Expense e;
        e.item = line.substr(0, first);
        e.category = line.substr(first + 1, second - first - 1);

        try
        {
            string amountText = line.substr(second + 1);
            size_t used = 0;
            e.amount = stod(amountText, &used);

            if (used == amountText.size() &&
                !e.item.empty() &&
                !e.category.empty() &&
                isfinite(e.amount) &&
                e.amount > 0)
            {
                expenses.push_back(e);
            }
        }
        catch (...)
        {
            continue;
        }
    }
}

// Main function
int main()
{
    vector<Expense> expenses;
    int choice;

    loadExpenses(expenses);

    do
    {
        cout << "\n====================================\n";
        cout << "       STUDENT EXPENSE TRACKER\n";
        cout << "====================================\n";

        cout << "1. Add Expense\n";
        cout << "2. Display All Expenses\n";
        cout << "3. Calculate Total Expenses\n";
        cout << "4. Search by Category\n";
        cout << "5. Find Highest Expense\n";
        cout << "0. Save and Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
            case 1:
                addExpense(expenses);
                break;

            case 2:
                displayExpenses(expenses);
                break;

            case 3:
                calculateTotal(expenses);
                break;

            case 4:
                searchCategory(expenses);
                break;

            case 5:
                highestExpense(expenses);
                break;

            case 0:
                saveExpenses(expenses);
                cout << "Thank you for using Student Expense Tracker!\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}
