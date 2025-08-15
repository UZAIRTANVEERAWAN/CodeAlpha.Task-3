#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>

using namespace std;

class Transaction {
private:
    string type;
    double amount;
    string date;
    string remarks;

public:
    Transaction(string t, double a, string d, string r = "") {
        type = t;
        amount = a;
        date = d;
        remarks = r;
    }

    void display() const {
        cout << setw(12) << type << setw(10) << amount << setw(15) << date << "  " << remarks << endl;
    }
};

class Account {
protected:
    static int nextAccountNumber;
    int accountNumber;
    double balance;
    vector<Transaction> transactions;

public:
    Account() {
        accountNumber = ++nextAccountNumber;
        balance = 0.0;
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    double getBalance() const {
        return balance;
    }

    void deposit(double amount, string date) {
        balance += amount;
        transactions.push_back(Transaction("Deposit", amount, date));
        cout << "Deposited $" << amount << " successfully.\n";
    }

    bool withdraw(double amount, string date) {
        if (amount > balance) {
            cout << "Insufficient balance.\n";
            return false;
        }
        balance -= amount;
        transactions.push_back(Transaction("Withdraw", amount, date));
        cout << "Withdrawn $" << amount << " successfully.\n";
        return true;
    }

    bool transfer(Account &toAcc, double amount, string date) {
        if (withdraw(amount, date)) {
            toAcc.deposit(amount, date);
            ostringstream oss;
            oss << "To Acc #" << toAcc.getAccountNumber();
            transactions.push_back(Transaction("Transfer", amount, date, oss.str()));
            return true;
        }
        return false;
    }

    void showTransactions() const {
        cout << "\nTransaction History - Account #" << accountNumber << ":\n";
        cout << setw(12) << "Type" << setw(10) << "Amount" << setw(15) << "Date" << "  Remarks\n";
        for (size_t i = 0; i < transactions.size(); ++i)
            transactions[i].display();
    }

    void displaySummary() const {
        cout << "Account #" << accountNumber << " | Balance: $" << fixed << setprecision(2) << balance << endl;
    }
};

int Account::nextAccountNumber = 1000;

class Customer {
private:
    string name;
    int id;
    vector<Account*> accounts;

public:
    Customer(string n, int i) {
        name = n;
        id = i;
    }

    ~Customer() {
        for (size_t i = 0; i < accounts.size(); ++i)
            delete accounts[i];
    }

    Account* createAccount() {
        Account* acc = new Account();
        accounts.push_back(acc);
        cout << "Account created. Account Number: " << acc->getAccountNumber() << endl;
        return acc;
    }

    void showAccounts() const {
        cout << "\nCustomer: " << name << " | ID: " << id << "\nAccounts:\n";
        for (size_t i = 0; i < accounts.size(); ++i)
            accounts[i]->displaySummary();
    }

    Account* getAccountByNumber(int accNo) {
        for (size_t i = 0; i < accounts.size(); ++i) {
            if (accounts[i]->getAccountNumber() == accNo)
                return accounts[i];
        }
        return NULL;
    }

    void showTransactions(int accNo) {
        Account* acc = getAccountByNumber(accNo);
        if (acc)
            acc->showTransactions();
        else
            cout << "Account not found.\n";
    }
};

void showMenu() {
    cout << "\n========= Banking System Menu =========\n";
    cout << "1. Create New Account\n";
    cout << "2. Deposit Money\n";
    cout << "3. Withdraw Money\n";
    cout << "4. Transfer Money\n";
    cout << "5. View Account Info\n";
    cout << "6. View Transaction History\n";
    cout << "9. Show Menu Again\n";
    cout << "0. Exit\n";
    cout << "=======================================\n";
}

int main() {
    string custName, today;
    int custId;

    cout << "Enter your name: ";
    cin.ignore();
    getline(cin, custName);
    cout << "Enter your ID: ";
    cin >> custId;
    cin.ignore();
    cout << "Enter today's date (YYYY-MM-DD): ";
    getline(cin, today);

    Customer customer(custName, custId);
    showMenu();

    int choice;
    do {
        cout << "\nChoose option (9 for menu): ";
        cin >> choice;

        if (choice == 1) {
            customer.createAccount();
        }
        else if (choice == 2) {
            int accNo;
            double amt;
            cout << "Enter account number to deposit into: ";
            cin >> accNo;
            Account* acc = customer.getAccountByNumber(accNo);
            if (acc) {
                cout << "Enter amount to deposit: ";
                cin >> amt;
                acc->deposit(amt, today);
            } else {
                cout << "Account not found.\n";
            }
        }
        else if (choice == 3) {
            int accNo;
            double amt;
            cout << "Enter account number to withdraw from: ";
            cin >> accNo;
            Account* acc = customer.getAccountByNumber(accNo);
            if (acc) {
                cout << "Enter amount to withdraw: ";
                cin >> amt;
                acc->withdraw(amt, today);
            } else {
                cout << "Account not found.\n";
            }
        }
        else if (choice == 4) {
            int fromAcc, toAcc;
            double amt;
            cout << "Enter your account number (from): ";
            cin >> fromAcc;
            cout << "Enter recipient's account number (to): ";
            cin >> toAcc;
            cout << "Enter amount to transfer: ";
            cin >> amt;

            Account* sender = customer.getAccountByNumber(fromAcc);
            Account* receiver = customer.getAccountByNumber(toAcc);

            if (sender && receiver) {
                sender->transfer(*receiver, amt, today);
            } else {
                cout << "One or both accounts not found.\n";
            }
        }
        else if (choice == 5) {
            customer.showAccounts();
        }
        else if (choice == 6) {
            int accNo;
            cout << "Enter account number to view transactions: ";
            cin >> accNo;
            customer.showTransactions(accNo);
        }
        else if (choice == 9) {
            showMenu();
        }
        else if (choice == 0) {
            cout << "Thank you for using the banking system!\n";
        }
        else {
            cout << "Invalid option. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}

