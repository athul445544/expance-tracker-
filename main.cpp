#include <iostream>
#include <vector>
#include <map>
#include <iomanip>
#include <string>

using namespace std;

struct Expense {
    string date;      // Format: YYYY-MM-DD
    string category;
    double amount;
};

class ExpenseTracker {
private:
    vector<Expense> expenses;

public:
    void addExpense(const string& date, const string& category, double amount) {
        expenses.push_back({date, category, amount});
        cout << "Expense added successfully.\n";
    }

    void viewAllExpenses() {
        if (expenses.empty()) {
            cout << "No expenses recorded.\n";
            return;
        }

        cout << left << setw(12) << "Date" << setw(15) << "Category" << setw(10) << "Amount\n";
        cout << "----------------------------------------\n";
        for (const auto& e : expenses) {
            cout << left << setw(12) << e.date << setw(15) << e.category << "$" << fixed << setprecision(2) << e.amount << '\n';
        }
    }

    void viewDailyTotal(const string& date) {
        double total = 0;
        for (const auto& e : expenses) {
            if (e.date == date) {
                total += e.amount;
            }
        }
        cout << "Total expenses for " << date << ": $" << fixed << setprecision(2) << total << '\n';
    }

    void viewMonthlyTotal(const string& month) {
        // month format: YYYY-MM
        double total = 0;
        for (const auto& e : expenses) {
            if (e.date.substr(0, 7) == month) {
                total += e.amount;
            }
        }
        cout << "Total expenses for " << month << ": $" << fixed << setprecision(2) << total << '\n';
    }
};

void showMenu() {
    cout << "\n===== Expense Tracker Menu =====\n";
    cout << "1. Add Expense\n";
    cout << "2. View All Expenses\n";
    cout << "3. View Daily Total\n";
    cout << "4. View Monthly Total\n";
    cout << "5. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    ExpenseTracker tracker;
    int choice;

    while (true) {
        showMenu();
        cin >> choice;
        cin.ignore();  // Flush newline

        if (choice == 1) {
            string date, category;
            double amount;
            cout << "Enter date (YYYY-MM-DD): ";
            getline(cin, date);
            cout << "Enter category: ";
            getline(cin, category);
            cout << "Enter amount: $";
            cin >> amount;
            cin.ignore();

            tracker.addExpense(date, category, amount);

        } else if (choice == 2) {
            tracker.viewAllExpenses();

        } else if (choice == 3) {
            string date;
            cout << "Enter date (YYYY-MM-DD): ";
            getline(cin, date);
            tracker.viewDailyTotal(date);

        } else if (choice == 4) {
            string month;
            cout << "Enter month (YYYY-MM): ";
            getline(cin, month);
            tracker.viewMonthlyTotal(month);

        } else if (choice == 5) {
            cout << "Exiting... Goodbye!\n";
            break;

        } else {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
