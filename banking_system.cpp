#include <iostream>
#include <fstream>
#include <ctime>
using namespace std;

// Color Codes
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define MAGENTA "\033[35m"
#define BLUE    "\033[34m"
#define BOLD    "\033[1m"

class Customer {
public:
    string name;
    int id;

    Customer(string n = "Default User", int i = 101) {
        name = n;
        id = i;
    }
};

class Account {
public:
    int accNumber;
    double balance;
    Customer customer;

    Account(int acc = 5001, double bal = 0, Customer c = Customer())
        : accNumber(acc), balance(bal), customer(c) {}

    void deposit(double amt) {
        balance += amt;
        cout << GREEN << "Deposit successful!" << RESET << endl;
        saveTransaction("Deposit", amt, accNumber, 0);
    }

    void withdraw(double amt) {
        if (amt > balance) {
            cout << RED << "Insufficient balance!" << RESET << endl;
            return;
        }
        balance -= amt;
        cout << GREEN << "Withdrawal successful!" << RESET << endl;
        saveTransaction("Withdraw", amt, accNumber, 0);
    }

    void transfer(double amt, Account &toAcc) {
        if (amt > balance) {
            cout << RED << "Transfer failed! Insufficient balance." << RESET << endl;
            return;
        }
        balance -= amt;
        toAcc.balance += amt;
        cout << GREEN << "Transfer successful!" << RESET << endl;
        saveTransaction("Transfer", amt, accNumber, toAcc.accNumber);
    }

    void display() {
        cout << CYAN << "\n----- ACCOUNT DETAILS -----\n" << RESET;
        cout << YELLOW << "Customer Name: " << customer.name << endl;
        cout << "Customer ID: " << customer.id << endl;
        cout << "Account Number: " << accNumber << endl;
        cout << "Balance: " << GREEN << balance << RESET << endl;
    }

    void saveTransaction(string type, double amt, int from, int to) {
        ofstream file("transactions.txt", ios::app);
        time_t now = time(0);
        char *dt = ctime(&now);

        file << dt << " | " << type << " | " << amt 
             << " | From " << from << " To " << to << endl;
        file.close();
    }
};

int main() {
    Customer c("Ishika", 101);
    Account acc1(5001, 0, c);
    Account acc2(5002, 0, Customer("User2", 102));

    int choice;
    double amount;

    while (true) {
        cout << MAGENTA << "\n===== BANKING SYSTEM MENU =====\n" << RESET;
        cout << BLUE << "1. Deposit\n2. Withdraw\n3. Transfer\n4. Show Account Details\n5. Exit\n" << RESET;
        cout << BOLD << "Enter choice: " << RESET;
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter amount: ";
                cin >> amount;
                acc1.deposit(amount);
                break;

            case 2:
                cout << "Enter amount: ";
                cin >> amount;
                acc1.withdraw(amount);
                break;

            case 3:
                cout << "Enter amount to transfer: ";
                cin >> amount;
                acc1.transfer(amount, acc2);
                break;

            case 4:
                acc1.display();
                break;

            case 5:
                cout << GREEN << "Thank you for using the banking system!" << RESET << endl;
                return 0;

            default:
                cout << RED << "Invalid choice!" << RESET << endl;
        }
    }
}