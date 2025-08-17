#include <iostream>
#include <fstream>
#include <string>
#include<cstring>
#include <ctime>
#include <iomanip> // for std::fixed and std::setprecision

using namespace std;

class ATM
{
    int pin;
    float balance;

public:
    /**************** Initialize account ************************/
    ATM()
    {
        // Try loading existing account data
        ifstream fin("account.txt");
        if (!fin)
        {
            cout << "Account file not found. Creating default account." << endl;
            pin = 1234;        // default PIN
            balance = 1000.0f; // default balance
            savedata();
        }
        else
        {
            fin >> pin >> balance;
            fin.close();
        }
    }

    /**************** Login ************************ */
    bool login()
    {
        int enterPIN;
        for (int attempts = 3; attempts > 0; attempts--)
        {
            cout << "Enter your 4-digit PIN (" << attempts << " attempts left): ";
            cin >> enterPIN;
            if (enterPIN == pin)
            {
                cout << "Login successful!" << endl;
                return true;
            }
            else
            {
                cout << "Incorrect PIN!" << endl;
            }
        }
        cout << "Maximum login attempts exceeded. Exiting..." << endl;
        return false;
    }

    /**************** Save account data ************************/
    void savedata()
    {
        ofstream fout("account.txt");
        if (!fout)
        {
            cerr << "Error: Cannot save account data!" << endl;
            return;
        }
        fout << pin << endl
             << balance;
        fout.close();
    }

    /**************** Log transaction ************************/
    void logTransaction(const string &type, float amount = 0.0f)
    {
        ofstream log("transaction.txt", ios::app);
        if (!log)
        {
            cerr << "Error: Cannot log transaction!" << endl;
            return;
        }
        time_t now = time(0);
        char *dt = ctime(&now);
        dt[strcspn(dt, "\n")] = 0; // remove newline
        log << "(" << dt << ") | " << type;
        if (type == "DEPOSIT" || type == "WITHDRAW")
        {
            log << " | Amount: " << fixed << setprecision(2) << amount;
        }
        log << " | Balance: " << fixed << setprecision(2) << balance << endl;
        log.close();
    }

    /**************** Display balance ************************/
    void check_balance()
    {
        cout << "Current balance: $" << fixed << setprecision(2) << balance << endl;
        logTransaction("BALANCE CHECK");
    }

    /**************** Deposit money ************************/
    void deposit()
    {
        float amount;
        cout << "Enter amount to deposit: ";
        cin >> amount;
        if (amount <= 0)
        {
            cout << "Invalid deposit amount!" << endl;
            return;
        }
        balance += amount;
        cout << "Deposit successful. New balance: $" << fixed << setprecision(2) << balance << endl;
        logTransaction("DEPOSIT", amount);
        savedata();
    }

    /**************** Withdraw money ************************/
    void withdraw()
    {
        float amount;
        cout << "Enter amount to withdraw: ";
        cin >> amount;
        if (amount <= 0)
        {
            cout << "Invalid withdrawal amount!" << endl;
            return;
        }
        if (amount > balance)
        {
            cout << "Insufficient balance!" << endl;
            return;
        }
        balance -= amount;
        cout << "Withdrawal successful. New balance: $" << fixed << setprecision(2) << balance << endl;
        logTransaction("WITHDRAW", amount);
        savedata();
    }

    /**************** Change PIN ************************/
    void changePIN()
    {
        int current, newPIN, confirmPIN;
        cout << "Enter current PIN: ";
        cin >> current;
        if (current != pin)
        {
            cout << "Incorrect current PIN!" << endl;
            return;
        }
        cout << "Enter new 4-digit PIN: ";
        cin >> newPIN;
        cout << "Confirm new PIN: ";
        cin >> confirmPIN;

        if (newPIN != confirmPIN || newPIN < 1000 || newPIN > 9999)
        {
            cout << "PINs did not match or invalid format!" << endl;
            return;
        }
        pin = newPIN;
        savedata();
        cout << "PIN successfully changed!" << endl;
        logTransaction("PIN CHANGED");
    }

    /**************** View transaction history ************************/
    void viewTransactionHistory()
    {
        ifstream log("transaction.txt");
        if (!log)
        {
            cout << "No transaction history available." << endl;
            return;
        }
        cout << "****** Transaction History ******" << endl;
        string line;
        while (getline(log, line))
        {
            cout << line << endl;
        }
        log.close();
    }

    /**************** ATM Menu ************************/
    void menu()
    {
        int choice;
        do
        {
           cout << "\n\033[35m==== ATM MENU ====\033[0m\n";
            cout << "1. Check Balance" << endl;
            cout << "2. Deposit Money" << endl;
            cout << "3. Withdraw Money" << endl;
            cout << "4. Change PIN" << endl;
            cout << "5. View Transaction History" << endl;
            cout << "6. Exit" << endl;
            cout << "\033[33mEnter your choice: \033[0m";
            cin >> choice;

            switch (choice)
            {
            case 1:
                check_balance();
                break;
            case 2:
                deposit();
                break;
            case 3:
                withdraw();
                break;
            case 4:
                changePIN();
                break;
            case 5:
                viewTransactionHistory();
                break;
            case 6:
                cout << "Thank you! Your transaction is completed." << endl;
                break;
            default:
                cout << "Invalid option selected!" << endl;
                break;
            }
        } while (choice != 6);
    }
};

int main()
{
    ATM atm;
    if (atm.login())
    {
        atm.menu();
    }
    return 0;
}
