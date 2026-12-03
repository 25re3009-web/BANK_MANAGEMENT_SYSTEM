#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

class BankAccount {
private:
    int accountNumber;
    string name;
    double balance;

public:
    BankAccount() : accountNumber(0), name(""), balance(0.0) {}

    BankAccount(int number, const string& customerName, double openingBalance)
        : accountNumber(number), name(customerName), balance(openingBalance) {}

    int getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }

    void display() const {
        cout << "\nAccount Number : " << accountNumber
             << "\nCustomer Name  : " << name
             << "\nBalance        : Rs. " << fixed << setprecision(2)
             << balance << "\n";
    }

    bool deposit(double amount) {
        if (amount <= 0) return false;
        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }

    void save(ofstream& out) const {
        out << accountNumber << '|'
            << name << '|'
            << setprecision(17) << balance << '\n';
    }
};

const string DATA_FILE = "bank.txt";

bool parseAccountLine(const string& line, BankAccount& account) {
    size_t first = line.find('|');
    size_t second = (first == string::npos)
        ? string::npos : line.find('|', first + 1);

    if (first == string::npos || second == string::npos) return false;

    try {
        int number = stoi(line.substr(0, first));
        string customerName = line.substr(first + 1, second - first - 1);
        double amount = stod(line.substr(second + 1));

        if (number <= 0 || customerName.empty() || amount < 0) return false;
        account = BankAccount(number, customerName, amount);
        return true;
    } catch (...) {
        return false;
    }
}

vector<BankAccount> loadAccounts() {
    vector<BankAccount> accounts;
    ifstream in(DATA_FILE.c_str());
    string line;

    while (getline(in, line)) {
        BankAccount account;
        if (parseAccountLine(line, account)) {
            accounts.push_back(account);
        }
    }
    return accounts;
}

bool saveAccounts(const vector<BankAccount>& accounts) {
    ofstream out(DATA_FILE.c_str());
    if (!out) {
        cerr << "Error: Could not open " << DATA_FILE << " for writing.\n";
        return false;
    }

    for (size_t i = 0; i < accounts.size(); ++i) {
        accounts[i].save(out);
    }

    if (!out.good()) {
        cerr << "Error: Failed while saving account records.\n";
        return false;
    }
    return true;
}

int findAccountIndex(const vector<BankAccount>& accounts, int number) {
    for (size_t i = 0; i < accounts.size(); ++i) {
        if (accounts[i].getAccountNumber() == number) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int readInteger(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) return value;

        cout << "Please enter a valid whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readAmount(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= 0) return value;

        cout << "Please enter a valid non-negative amount.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readName() {
    string customerName;
    cout << "Enter customer name: ";
    cin >> ws;
    getline(cin, customerName);

    while (customerName.empty() ||
           customerName.find('|') != string::npos) {
        cout << "Name cannot be empty or contain '|'. Enter again: ";
        getline(cin, customerName);
    }
    return customerName;
}

void createAccount(vector<BankAccount>& accounts) {
    int number = readInteger("Enter account number: ");

    if (number <= 0) {
        cout << "Account number must be positive.\n";
        return;
    }
    if (findAccountIndex(accounts, number) != -1) {
        cout << "That account number already exists.\n";
        return;
    }

    string customerName = readName();
    double openingBalance = readAmount("Enter opening balance (Rs.): ");

    accounts.push_back(BankAccount(number, customerName, openingBalance));
    if (saveAccounts(accounts)) {
        cout << "Account created and saved successfully.\n";
    }
}

void displayAllAccounts(const vector<BankAccount>& accounts) {
    if (accounts.empty()) {
        cout << "\nNo accounts are currently available.\n";
        return;
    }

    cout << "\n========== ALL BANK ACCOUNTS ==========\n";
    for (size_t i = 0; i < accounts.size(); ++i) {
        accounts[i].display();
        cout << "---------------------------------------\n";
    }
}

void depositMoney(vector<BankAccount>& accounts) {
    int number = readInteger("Enter account number: ");
    int index = findAccountIndex(accounts, number);

    if (index == -1) {
        cout << "Account not found.\n";
        return;
    }

    double amount = readAmount("Enter deposit amount (Rs.): ");
    if (amount <= 0) {
        cout << "Deposit amount must be greater than zero.\n";
        return;
    }

    accounts[index].deposit(amount);
    if (saveAccounts(accounts)) {
        cout << "Deposit successful. Updated balance: Rs. "
             << fixed << setprecision(2)
             << accounts[index].getBalance() << "\n";
    }
}

void withdrawMoney(vector<BankAccount>& accounts) {
    int number = readInteger("Enter account number: ");
    int index = findAccountIndex(accounts, number);

    if (index == -1) {
        cout << "Account not found.\n";
        return;
    }

    double amount = readAmount("Enter withdrawal amount (Rs.): ");
    if (amount <= 0) {
        cout << "Withdrawal amount must be greater than zero.\n";
        return;
    }

    if (!accounts[index].withdraw(amount)) {
        cout << "Withdrawal failed: insufficient balance.\n";
        return;
    }

    if (saveAccounts(accounts)) {
        cout << "Withdrawal successful. Updated balance: Rs. "
             << fixed << setprecision(2)
             << accounts[index].getBalance() << "\n";
    }
}

void checkBalance(const vector<BankAccount>& accounts) {
    int number = readInteger("Enter account number: ");
    int index = findAccountIndex(accounts, number);

    if (index == -1) {
        cout << "Account not found.\n";
        return;
    }

    cout << "Available balance: Rs. " << fixed << setprecision(2)
         << accounts[index].getBalance() << "\n";
}

int main() {
    vector<BankAccount> accounts = loadAccounts();
    int choice;

    cout << "Welcome to the Bank Management Application!\n";

    do {
        cout << "\n========================================\n"
             << "         BANK MANAGEMENT SYSTEM         \n"
             << "========================================\n"
             << "1. Create Account\n"
             << "2. Display All Accounts\n"
             << "3. Deposit Money\n"
             << "4. Withdraw Money\n"
             << "5. Check Balance\n"
             << "6. Exit\n"
             << "========================================\n";

        choice = readInteger("Enter your choice: ");

        switch (choice) {
            case 1: createAccount(accounts); break;
            case 2: displayAllAccounts(accounts); break;
            case 3: depositMoney(accounts); break;
            case 4: withdrawMoney(accounts); break;
            case 5: checkBalance(accounts); break;
            case 6: cout << "Thank you for using the application!\n"; break;
            default: cout << "Invalid choice. Please select 1 to 6.\n";
        }
    } while (choice != 6);

    return 0;
}
