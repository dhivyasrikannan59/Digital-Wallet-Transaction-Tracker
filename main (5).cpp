#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

class Transaction
{
public:
    string type;
    double amount;
    string status;

    Transaction(string t, double a, string s)
    {
        type = t;
        amount = a;
        status = s;
    }

    void display()
    {
        cout << left << setw(18) << type
             << "Rs." << fixed << setprecision(2)
             << amount << "   " << status << endl;
    }
};

class DigitalWallet
{
private:
    string username;
    double balance;
    double totalSpent;

    vector<Transaction> history;

public:

    DigitalWallet(string name, double initialBalance)
    {
        username = name;
        balance = initialBalance;
        totalSpent = 0;
    }

    void addMoney(double amount)
    {
        if(amount <= 0)
        {
            cout << "Invalid amount!\n";
            return;
        }

        balance += amount;

        history.push_back(
            Transaction("Money Added", amount, "Success")
        );

        cout << "Money added successfully!\n";
        checkBalance();
    }

    void sendMoney(double amount)
    {
        if(amount <= 0)
        {
            cout << "Invalid amount!\n";
        }
        else if(amount > balance)
        {
            cout << "Insufficient balance!\n";

            history.push_back(
                Transaction("Money Sent", amount, "Failed")
            );
        }
        else
        {
            balance -= amount;
            totalSpent += amount;

            history.push_back(
                Transaction("Money Sent", amount, "Success")
            );

            cout << "Transaction successful!\n";
            checkBalance();
        }
    }

    void checkBalance()
    {
        cout << "\nCurrent Wallet Balance: Rs."
             << fixed << setprecision(2)
             << balance << endl;
    }

    void showHistory()
    {
        cout << "\n========== TRANSACTION HISTORY ==========\n";

        if(history.empty())
        {
            cout << "No transactions found.\n";
            return;
        }

        cout << left << setw(18) << "Transaction"
             << setw(14) << "Amount" << "Status\n";

        for(int i = 0; i < history.size(); i++)
        {
            history[i].display();
        }
    }

    void spendingSummary()
    {
        cout << "\n========== SPENDING SUMMARY ==========\n";

        cout << "Total Money Spent: Rs."
             << fixed << setprecision(2)
             << totalSpent << endl;

        checkBalance();
    }

    void displayUser()
    {
        cout << "\nWelcome, " << username << "!\n";
    }
};

int main()
{
    string name;
    int choice;
    double amount;
    double initialBalance;

    cout << "====================================\n";
    cout << " DIGITAL WALLET TRANSACTION TRACKER\n";
    cout << "====================================\n";

    cout << "Enter Your Name: ";
    getline(cin, name);

    cout << "Enter Your Current Balance: Rs.";
    cin >> initialBalance;

    if(initialBalance < 0)
    {
        cout << "Invalid initial balance!\n";
        return 0;
    }

    DigitalWallet wallet(name, initialBalance);

    do
    {
        wallet.displayUser();

        cout << "\n1. Add Money";
        cout << "\n2. Send Money";
        cout << "\n3. Check Balance";
        cout << "\n4. Transaction History";
        cout << "\n5. Spending Summary";
        cout << "\n6. Exit";

        cout << "\n\nEnter Your Choice: ";

        if(!(cin >> choice))
        {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch(choice)
        {
            case 1:
                cout << "Enter amount to add: Rs.";
                cin >> amount;
                wallet.addMoney(amount);
                break;

            case 2:
                cout << "Enter amount to send: Rs.";
                cin >> amount;
                wallet.sendMoney(amount);
                break;

            case 3:
                wallet.checkBalance();
                break;

            case 4:
                wallet.showHistory();
                break;

            case 5:
                wallet.spendingSummary();
                break;

            case 6:
                cout << "\nThank you for using Digital Wallet!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while(choice != 6);

    return 0;
}
