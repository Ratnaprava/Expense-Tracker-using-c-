#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

struct Expense 
{
    std::string date;
    std::string category;
    double amount;
    std::string description;
};

class ExpenseTracker
 {
public:
    void addExpense();
    void viewExpenses() const;
    void deleteExpense();
    void showSummary() const;

private:
    std::vector<Expense> expenses;
};

void ExpenseTracker::addExpense() 
{
    Expense newExpense;
    std::cout << "Enter date (YYYY-MM-DD): ";
    std::cin >> newExpense.date;
    std::cout << "Enter category: ";
    std::cin >> newExpense.category;
    std::cout << "Enter amount: ";
    std::cin >> newExpense.amount;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear input buffer
    std::cout << "Enter description: ";
    std::getline(std::cin, newExpense.description);

    expenses.push_back(newExpense);
    std::cout << "Expense added successfully!\n";
}

void ExpenseTracker::viewExpenses() const
 {
    if (expenses.empty()) 
	{
        std::cout << "No expenses recorded.\n";
        return;
    }

    std::cout << std::left << std::setw(12) << "Date"
              << std::setw(15) << "Category"
              << std::setw(10) << "Amount"
              << "Description\n";
    std::cout << "------------------------------------------------------------\n";

    for (size_t i = 0; i < expenses.size(); ++i) 
	{
        const Expense& expense = expenses[i];
        std::cout << std::left << std::setw(12) << expense.date
                  << std::setw(15) << expense.category
                  << std::setw(10) << expense.amount
                  << expense.description << '\n';
    }
}

void ExpenseTracker::deleteExpense() 
{
    viewExpenses();
    if (expenses.empty()) return;

    int index;
    std::cout << "Enter the index of the expense to delete: ";
    std::cin >> index;

    if (index < 0 || index >= static_cast<int>(expenses.size())) 
	{
        std::cout << "Invalid index.\n";
    } else 
	{
        expenses.erase(expenses.begin() + index);
        std::cout << "Expense deleted successfully!\n";
    }
}

void ExpenseTracker::showSummary() const 
{
    if (expenses.empty()) 
	{
        std::cout << "No expenses recorded.\n";
        return;
    }

    double total = 0.0;
    for (size_t i = 0; i < expenses.size(); ++i) 
	{
        total += expenses[i].amount;
    }

    std::cout << "Total expenses: $" << total << '\n';
}

void displayMenu() 
{
    std::cout << "\nExpense Tracker Menu:\n"
              << "1. Add Expense\n"
              << "2. View Expenses\n"
              << "3. Delete Expense\n"
              << "4. Show Summary\n"
              << "5. Exit\n"
              << "Enter your choice: ";
}

int main() 
{
    ExpenseTracker tracker;
    int choice;

    do {
        displayMenu();
        std::cin >> choice;

        switch (choice) 
		{
            case 1:
                tracker.addExpense();
                break;
            case 2:
                tracker.viewExpenses();
                break;
            case 3:
                tracker.deleteExpense();
                break;
            case 4:
                tracker.showSummary();
                break;
            case 5:
                std::cout << "Exiting...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 5);

    return 0;
}
