#include <iostream>
using namespace std;

class Account {
protected:
    int accountNumber;
    string accountHolderName;
    double balance;

public:
    Account(int accNo, string name, double bal) {
        accountNumber = accNo;
        accountHolderName = name;
        balance = bal;
    }

    virtual void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Amount Deposited Successfully!\n";
        } else {
            cout << "Invalid Amount!\n";
        }
    }

    virtual void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Withdrawal Successfull\n";
        } else {
            cout << "Invalid or Insufficient Balance\n";
        }
    }

    virtual void display() {
        cout << "\nAccount No: " << accountNumber;
        cout << "\nName: " << accountHolderName;
        cout << "\nBalance: " << balance << endl;
    }

    virtual void calculateInterest() {
        cout << "Interest not applicable for this account\n";
    }

    virtual ~Account() {}
};

class SavingsAccount : public Account {
private:
    double interestRate;
    double dailyLimit;

public:
    SavingsAccount(int accNo, string name, double bal, double rate)
        : Account(accNo, name, bal) {
        interestRate = rate;
        dailyLimit = 10000;
    }

    void withdraw(double amount) override {
        if (amount <= 0) {
            cout << "Invalid Amount!\n";
        }
        else if (amount > dailyLimit) {
            cout << "Exceeds daily withdrawal limit\n";
        }
        else if (amount <= balance) {
            balance -= amount;
            cout << "Withdrawal Successfull\n";
        }
        else {
            cout << "Insufficient Balance\n";
        }
    }

    void calculateInterest() override {
        double interest = (balance * interestRate) / 100;
        balance += interest;
        cout << "Interest Added: " << interest << endl;
    }

    void display() override {
        Account::display();
        cout << "Account Type: Savings\n";
    }
};

class CurrentAccount : public Account {
private:
    double overdraftLimit;

public:
    CurrentAccount(int accNo, string name, double bal, double limit)
        : Account(accNo, name, bal) {
        overdraftLimit = limit;
    }

    void withdraw(double amount) override {
        if (amount <= 0) {
            cout << "Invalid Amount\n";
        }
        else if (amount <= balance + overdraftLimit) {
            balance -= amount;
            cout << "Withdrawal Successful (Overdraft Allowed)\n";
        }
        else {
            cout << "Overdraft limit exceeded\n";
        }
    }

    void display() override {
        Account::display();
        cout << "Account Type: Current\n";
    }
};

int main() {
    Account* acc = NULL;
    int choice;

    do {
        cout << "\n--- Banking Management System ---\n";
        cout << "1. Create Savings Account\n";
        cout << "2. Create Current Account\n";
        cout << "3. Deposit\n";
        cout << "4. Withdraw\n";
        cout << "5. Check Balance\n";
        cout << "6. Calculate Interest\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            int accNo;
            string name;
            double balance, rate;

            cout << "Enter Account No: ";
            cin >> accNo;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Balance: ";
            cin >> balance;
            cout << "Enter Interest Rate: ";
            cin >> rate;

            acc = new SavingsAccount(accNo, name, balance, rate);
            cout << "Savings Account Created\n";
        }

        else if (choice == 2) {
            int accNo;
            string name;
            double balance, limit;

            cout << "Enter Account No: ";
            cin >> accNo;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Balance: ";
            cin >> balance;
            cout << "Enter Overdraft Limit: ";
            cin >> limit;

            acc = new CurrentAccount(accNo, name, balance, limit);
            cout << "Current Account Created\n";
        }

        else if (choice == 3) {
            if (acc != NULL) {
                double amount;
                cout << "Enter Amount to Deposit: ";
                cin >> amount;
                acc->deposit(amount);
            } else {
                cout << "No account found\n";
            }
        }

        else if (choice == 4) {
            if (acc != NULL) {
                double amount;
                cout << "Enter Amount to Withdraw: ";
                cin >> amount;
                acc->withdraw(amount);
            } else {
                cout << "No account found\n";
            }
        }

        else if (choice == 5) {
            if (acc != NULL) {
                acc->display();
            } else {
                cout << "No account found\n";
            }
        }

        else if (choice == 6) {
            if (acc != NULL) {
                acc->calculateInterest();
            } else {
                cout << "No account found\n";
            }
        }

        else if (choice == 7) {
            cout << "Exiting...\n";
        }

        else {
            cout << "Invalid Choice\n";
        }

    } while (choice != 7);

    return 0;
}
