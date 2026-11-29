# Luxury Bank Management System

A console-based **Bank Management System** developed using C++. This project simulates basic banking operations for clients and administrators using a menu-driven interface.

It demonstrates the practical use of C++ functions, loops, conditional statements, vectors, and user authentication.

## Features

### Client Features
- **Create Account:** Register a new bank account with a full name, username, and password.
- **Login:** Access an existing account using username and password.
- **Check Balance:** View the current account balance.
- **Deposit Money:** Add money to an account.
- **Withdraw Money:** Withdraw money if sufficient funds are available.
- **Transfer Money:** Send money to another client's account.
- **Change Password:** Update the account password.
- **Account Number:** Automatically generate a unique account number.
- **Account Blocking:** Blocked clients cannot access their accounts.

### Admin Features
- **Admin Login:** Secure administrator access.
- **View All Client Balances:** Display client names, account numbers, balances, and account statuses.
- **Block/Unblock Clients:** Change a client's account status.
- **Deposit to Client Account:** Add money to a client's account.
- **Withdraw from Client Account:** Withdraw money from a client's account.
- **Transfer Between Accounts:** Transfer money between two client accounts.
- **Create New Admin:** Register additional administrators.
- **Create New Client:** Create client accounts directly.
- **Modify Client Name:** Update an existing client's full name.
- **Logout:** Securely exit the admin session.

## Technologies & Concepts Used

- **Language:** C++
- **Libraries:**
  - `iostream`
  - `conio.h`
  - `cctype`
  - `vector`
  - `string`

### Programming Concepts
- Functions
- Nested loops
- Conditional statements (`if`, `else if`, `else`)
- Vectors for storing account information
- Password masking using `*`
- Username case-insensitive comparison
- References and function parameters
- Basic account authentication
- Input and output operations

## Default Admin Login

The program includes a default administrator account.

| Field | Value |
|---|---|
| Username | `admin` |
| Password | `1234` |

## Account Number System

New client accounts receive automatically generated account numbers starting from:

`10000`

Each new account receives the next available number.

## How to Run

### 1. Clone the Repository

```bash
git clone YOUR_REPOSITORY_URL
```

### 2. Navigate to the Project Folder

```bash
cd YOUR_PROJECT_FOLDER
```

### 3. Compile the Program

```bash
g++ main.cpp -o LuxuryBank
```

### 4. Run the Program

**Windows:**
```bash
LuxuryBank.exe
```

**Linux/macOS:**

The program uses `conio.h` and `_getch()`, which are primarily supported in Windows environments. Additional modifications may be required for Linux/macOS.

## Important Notes

- Account information is stored in vectors during program execution.
- Data is not permanently saved to a database or file.
- All account balances start at `$0`.
- Blocked accounts cannot perform client banking operations.
- The program is designed for educational purposes and is not intended for real banking transactions.

## Future Improvements

- Permanent data storage using files or a database.
- Improved password security and encryption.
- Transaction history.
- Better input validation.
- Account statements and transaction receipts.

## Author

Developed as a C++ programming project to practice object-oriented programming foundations, functions, vectors, and real-world banking logic.

---

<<<<<<< HEAD
⭐ If you find this project interesting, consider giving the repository a star!
=======
⭐ If you find this project interesting, consider giving the repository a star!
>>>>>>> c2a3fa320a77e0588dcb786e4cefd29976316f79
