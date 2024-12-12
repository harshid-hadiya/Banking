#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class Account {
public:
    int accNo;
    string name;
    double balance;

    void display() {
        cout << "Account No: " << accNo
             << " | Name: " << name
             << " | Balance: " << balance << endl;
    }
};

class Bank {
private:
    vector<Account> accounts;

public:
    Bank() { loadAccounts(); }
    ~Bank() { saveAccounts(); }

    void loadAccounts() {
        ifstream file("accounts.txt");
        if (!file) return;
        Account a;
        while (file >> a.accNo) {
            file.ignore();
            getline(file, a.name);
            file >> a.balance;
            file.ignore();
            accounts.push_back(a);
        }
        file.close();
    }

    void saveAccounts() {
        ofstream file("accounts.txt");
        for (auto &a : accounts)
            file << a.accNo << "\n" << a.name << "\n" << a.balance << "\n";
        file.close();
    }

    void createAccount() {
        Account a;
        cout << "Enter Account Number: "; cin >> a.accNo;
        cin.ignore();
        cout << "Enter Name: "; getline(cin, a.name);
        cout << "Enter Initial Balance: "; cin >> a.balance;
        accounts.push_back(a);
        saveAccounts();
    }

    void viewAccounts() {
        if (accounts.empty()) cout << "No accounts found.\n";
        for (auto &a : accounts) a.display();
    }

    void deposit() {
        int num;
        double amount;
        cout << "Enter Account Number: "; cin >> num;
        cout << "Enter Amount to Deposit: "; cin >> amount;
        for (auto &a : accounts) {
            if (a.accNo == num) {
                a.balance += amount;
                cout << "Deposit successful. New Balance: " << a.balance << endl;
                saveAccounts();
                return;
            }
        }
        cout << "Account not found.\n";
    }

    void withdraw() {
        int num;
        double amount;
        cout << "Enter Account Number: "; cin >> num;
        cout << "Enter Amount to Withdraw: "; cin >> amount;
        for (auto &a : accounts) {
            if (a.accNo == num) {
                if (a.balance >= amount) {
                    a.balance -= amount;
                    cout << "Withdrawal successful. New Balance: " << a.balance << endl;
                } else {
                    cout << "Insufficient balance.\n";
                }
                saveAccounts();
                return;
            }
        }
        cout << "Account not found.\n";
    }
};

int main() {
    Bank b;
    int choice;
    do {
        cout << "\n--- Bank Menu ---\n";
        cout << "1. Create Account\n2. View Accounts\n3. Deposit\n";
        cout << "4. Withdraw\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: b.createAccount(); break;
            case 2: b.viewAccounts(); break;
            case 3: b.deposit(); break;
            case 4: b.withdraw(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 5);
}
