# Bank Management Application (C++)

A console-based banking simulation built with C++ using object-oriented programming and file handling.

## Features

- Create customer bank accounts with unique account numbers
- Display all saved accounts
- Deposit money
- Withdraw money with insufficient-balance validation
- Check an account's current balance
- Save account records in `bank.txt`
- Load saved records automatically when the application starts
- Menu-driven interface with basic input validation

## C++ Concepts Used

- Classes and objects
- Encapsulation
- Member functions
- Vectors
- File handling (`ifstream`, `ofstream`)
- Loops and `switch` statements
- Basic input validation

## Requirements

A C++ compiler supporting C++11 or later, such as GCC, Clang, or MSVC.

## Compile and Run

### Linux / macOS

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o bank_app
./bank_app
```

### Windows (MinGW)

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o bank_app.exe
bank_app.exe
```

## Data Storage

The application creates `bank.txt` in the current working directory. Each account is stored as:

```text
accountNumber|customerName|balance
```

The file is read at startup and updated after successful account creation, deposit, or withdrawal. Keep `bank.txt` in the same working directory when running the program.

## Sample Run

```text
Welcome to the Bank Management Application!

========================================
         BANK MANAGEMENT SYSTEM
========================================
1. Create Account
2. Display All Accounts
3. Deposit Money
4. Withdraw Money
5. Check Balance
6. Exit
========================================
Enter your choice: 1
Enter account number: 1001
Enter customer name: Rahul Sharma
Enter opening balance (Rs.): 5000
Account created and saved successfully.

Enter your choice: 3
Enter account number: 1001
Enter deposit amount (Rs.): 1500
Deposit successful. Updated balance: Rs. 6500.00

Enter your choice: 5
Enter account number: 1001
Available balance: Rs. 6500.00
```

## Project Structure

```text
Bank-Management-Application/
├── main.cpp
├── README.md
├── sample_output.txt
└── .gitignore
```

## Limitations

This is an educational console project, not production banking software. It does not implement customer authentication, encryption, transaction history, or secure financial infrastructure. The local text file is not encrypted. Do not store real customer or banking information in this project.

## License

For educational use. Add an open-source license if you want to specify reuse and distribution permissions.
