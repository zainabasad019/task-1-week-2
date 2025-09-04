#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
using namespace std;
class BankAccount {
private:
    int accountNumber;
    string name;
    double balance;
public:
    BankAccount() {
        accountNumber = 0;
        name = "";
        balance = 0.0;
    }
    BankAccount(int accNo, string accName, double accBalance) {
        accountNumber = accNo;
        name = accName;
        balance = accBalance;
    }
    int getAccountNumber() { return accountNumber; }
    string getName() { return name; }
    double getBalance() { return balance; }
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposited " << amount << " successfully!\n";
        } else {
            cout << "Invalid deposit amount!\n";
        }
    }
    void withdraw(double amount) {
        if (amount > 0 && balance >= amount) {
            balance -= amount;
            cout << "Withdrawn " << amount << " successfully!\n";
        } else {
            cout << "Insufficient balance or invalid amount!\n";
        }
    }
    void display() {
        cout << "Account Number: " << accountNumber
         << "\nName: " << name
         << "\nBalance: " << balance << "\n";
    }
    // Save account to file
    void saveToFile(ofstream &outFile) {
        outFile << accountNumber << " " << name << " " << balance << "\n";
    }
    // Load account from file
    void loadFromFile(ifstream &inFile) {
    inFile >> accountNumber >> name >> balance;
    }
};
// Function to load accounts from file
void loadAccounts(vector<BankAccount> &accounts) {
    ifstream inFile("accounts.txt");
    if (!inFile) return;
    while (!inFile.eof()) {
        int accNo;
        string accName;
        double accBalance;
        inFile >> accNo >> accName >> accBalance;
        if (inFile) {
            BankAccount acc(accNo, accName, accBalance);
            accounts.push_back(acc);
        }
    }
    inFile.close();
}
// Function to save accounts to file
void saveAccounts(vector<BankAccount> &accounts) {
    ofstream outFile("accounts.txt");
    for (size_t i = 0; i < accounts.size(); i++) {
        accounts[i].saveToFile(outFile);
    }
    outFile.close();
}
int main() {
    vector<BankAccount> accounts;
    loadAccounts(accounts);
    int choice;
    do {
        cout << "\nBanking System Menu \n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1) {
            int accNo;
            string name;
            double balance;
            cout << "Enter Account Number: ";
            cin >> accNo;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Initial Balance: ";
            cin >> balance;
            BankAccount newAcc(accNo, name, balance);
            accounts.push_back(newAcc);
            saveAccounts(accounts);
            cout << "Account created successfully!\n";
        } else if (choice == 2) {
            int accNo;
            double amount;
            cout << "Enter Account Number: ";
            cin >> accNo;
            bool found = false;
            for (size_t i = 0; i < accounts.size(); i++) {
                if (accounts[i].getAccountNumber() == accNo) {
                    cout << "Enter Deposit Amount: ";
                    cin >> amount;
                    accounts[i].deposit(amount);
                    saveAccounts(accounts);
                    found = true;
                    break;
            }}
            if (!found) cout << "Account not found!\n";
        } else if (choice == 3) {
            int accNo;
            double amount;
            cout << "Enter Account Number: ";
            cin >> accNo;
            bool found = false;
            for (size_t i = 0; i < accounts.size(); i++) {
                if (accounts[i].getAccountNumber() == accNo) {
                    cout << "Enter Withdraw Amount: ";
                    cin >> amount;
                    accounts[i].withdraw(amount);
                    saveAccounts(accounts);
                    found = true;
                    break;
                }}
            if (!found) cout << "Account not found!\n";
        } else if (choice == 4) {
            int accNo;
            cout << "Enter Account Number: ";
            cin >> accNo;
            bool found = false;
            for (size_t i = 0; i < accounts.size(); i++) {
                if (accounts[i].getAccountNumber() == accNo) {
                    cout << "Balance: " << accounts[i].getBalance() << "\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Account not found!\n";

        } else if (choice == 5) {
            for (size_t i = 0; i < accounts.size(); i++) {
                accounts[i].display();
                cout << "   \n";
            }
        } else if (choice == 6) {
            cout << "Exiting program..\n";
        } else {
            cout << "Invalid choice!\n";
        }
    } while (choice != 6);
    return 0;
}

