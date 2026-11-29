#include <iostream>
#include <conio.h>
#include <cctype>
#include <vector>
#include <string>
using namespace std;

    vector<string> fullnames;
    vector<string> usernames;
    vector<string> passwords;
    vector<double> balances;
    vector<int> accountNumbers;
    vector<bool> isBlocked;
    
  string toLowerCase(string alphabet) {
    for (char &c : alphabet) c = tolower(c);
    return alphabet;
}

string MaskPass() {
    string password;
    char ch;
    while (true) {
        ch = _getch();
        if (ch == '\r') break;
        else if (ch == '\b') {
            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b";
            }
        } else {
            password.push_back(ch);
            cout << '*';
        }
    }
    cout << endl;
    return password;
}

 int AccountNumber(int& nextAccountNumber) {
    return nextAccountNumber++;
}
 
void ShowBalance(double balance) {
    cout << "Your balance is $: " << balance << endl;
}

double deposit(double balance) {
      double amount;
    cout << "0. Back" << endl;
    cout << "Deposit amount: ";
    cin >> amount;
    
    if (amount == 0) {
        cout << "Deposit cancelled." << endl;
        return balance;
    }
    if (amount > 0) {
        balance += amount;
        cout << "Deposit successful" << endl;
    } else {
        cout << "Invalid amount" << endl;
    }
    return balance;
}

double withdraw(double balance) {
    cout << "0. Back" << endl;
    cout << "Withdraw amount: ";
    double amount;
    cin >> amount;

    if (amount == 0) {
        cout << "Withdrawal cancelled." << endl;
        return balance;
    }

    if (amount > 0 && amount <= balance) {
        balance -= amount;
        cout << "Withdrawal successful" << endl;
    } else {
        cout << "Invalid amount or insufficient balance" << endl;
    }

    return balance;
}

void transfer(vector<int>& accountNumbers, vector<double>& balances, int senderAccountNumber) {
    int recipientAccountNumber;
    double amount;
    int sender = -1, recipient = -1;

    for (int i = 0; i < accountNumbers.size(); i++) {
        if (accountNumbers[i] == senderAccountNumber) {
            sender = i;
            break;
        }
    }

    if (sender == -1) {
        cout << "Sender not found." << endl;
        return;
    }
 
   cout << "0. Back" << endl;
    cout << "Enter recipient account number: ";
    cin >> recipientAccountNumber;
    if (recipientAccountNumber == 0) {
        cout << "Transfer cancelled." << endl;
        return;
    }

    for (int i = 0; i < accountNumbers.size(); i++) {
        if (accountNumbers[i] == recipientAccountNumber) {
            recipient = i;
            break;
        }
    }

    if (recipient == -1) {
        cout << "Recipient not found." << endl;
        return;
    }

    if (recipientAccountNumber == senderAccountNumber) {
        cout << "You can't transfer to your own account." << endl;
        return;
    }

    cout << "Enter amount to transfer: ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Amount must be greater than 0." << endl;
        return;
    }

    if (amount > balances[sender]) {
        cout << "Insufficient balance." << endl;
        return;
    }

    balances[sender] -= amount;
    balances[recipient] += amount;

    cout << "Transfer successful: $" << amount << " sent to account #" << recipientAccountNumber << "." << endl;
}

void admin(vector<string>& usernames, vector<string>& fullnames, vector<double>& balances, vector<int>& accountNumbers, vector<bool>& isBlocked, vector<string>& adminUsernames, vector<string>& adminPasswords , int& nextAccountNumber ) {

    int choice;
    while (true) {
        cout << "\n--- Admin Menu ---" << endl;
        cout << "0. Back" << endl;
        cout << "1. View all client balances" << endl;
        cout << "2. Block/Unblock a Client" << endl;
        cout << "3. Deposit to client account" << endl;
        cout << "4. Withdraw from client account" << endl;
        cout << "5. Transfer between client accounts" << endl;
        cout << "6. Create new Admin" << endl;
        cout << "7. Create new Client" << endl;
        cout << "8. Modify client Name" << endl;
        cout << "9. Logout" << endl;
        cout << "Choose: ";
        cin >> choice;
        
        if (choice == 0) {
        cout << "Returning to main menu..." << endl;
        break;
    }

         if (choice == 1) {
            cout << endl << "=== Client's Balances ===" << endl;
            for (int i = 0; i < usernames.size(); i++) {
                string status = isBlocked[i] ? "Blocked" : "Active";
                cout << "Account #: " << accountNumbers[i] << " | Name: " << fullnames[i] << " | Balance: $" << balances[i] << " | Status: " << status << endl;
            }
       

    } else if (choice == 2) {
        int accNum;
        cout << "0. Back" << endl;
        cout << "Enter client account number to block/unblock: ";
        cin >> accNum;
        cin.ignore();

        if (accNum == 0) {
            cout << "Operation cancelled." << endl;
            continue;
        }

        int user = -1;
        for (int i = 0; i < accountNumbers.size(); i++) {
            if (accountNumbers[i] == accNum) {
                user = i;
                break;
            }
        }

        if (user == -1) {
            cout << "Account number not found." << endl;
        } else {
            isBlocked[user] = !isBlocked[user];
            cout << "Client with account number: " << accNum << " is now " 
                 << (isBlocked[user] ? "Blocked." : "Active.") << endl;
        }

    } else if (choice == 3) {
    int accNum;
    cout << "0. Back" << endl;
    cout << "Enter client account number to deposit to: ";
    cin >> accNum;
    cin.ignore();

    if (accNum == 0) {
        cout << "Operation cancelled." << endl;
        continue;
    }

    int user = -1;
    for (int i = 0; i < accountNumbers.size(); i++) {
        if (accountNumbers[i] == accNum) {
            user = i;
            break;
        }
    }

    if (user == -1) {
        cout << "Account number not found." << endl;
    } else if (isBlocked[user]) {
        cout << "Account is blocked. Cannot deposit." << endl;
    } else {
        balances[user] = deposit(balances[user]);
    }

    } else if (choice == 4) {
    int accNum;
    cout << "0. Back" << endl;
    cout << "Enter client account number to withdraw from: ";
    cin >> accNum;
    cin.ignore();

    if (accNum == 0) {
        cout << "Operation cancelled." << endl;
        continue;
    }

    int user = -1;
    for (int i = 0; i < accountNumbers.size(); i++) {
        if (accountNumbers[i] == accNum) {
            user = i;
            break;
        }
    }
    if (user == -1) {
        cout << "Account number not found." << endl;
    } else if (isBlocked[user]) {
        cout << "Account is blocked. Cannot withdraw." << endl;
    } else {
        balances[user] = withdraw(balances[user]);
    }
    
    } else if (choice == 5) {
        int fromAcc, toAcc;
        cout << "0. Back" << endl;
        cout << "Enter source (Sender) account number: ";
        cin >> fromAcc;
        cin.ignore();
        if (fromAcc == 0) {
            cout << "Operation cancelled." << endl;
            continue;
        }
        cout << "Enter destination (Reciver) account number: ";
        cin >> toAcc;
        cin.ignore();
        if (toAcc == 0) {
            cout << "Operation cancelled." << endl;
            continue;
        }
        int fromUser = -1, toUser = -1;
        for (int i = 0; i < accountNumbers.size(); i++) {
            if (accountNumbers[i] == fromAcc) fromUser = i;
            if (accountNumbers[i] == toAcc) toUser = i;
        }

        if (fromUser == -1 || toUser == -1) {
            cout << "One or both account numbers not found." << endl;
        } else if (isBlocked[fromUser]) {
            cout << "Source (Sender) account is blocked. Cannot transfer." << endl;
        } else if (isBlocked[toUser]) {
            cout << "Destination (Reciver) account is blocked. Cannot transfer." << endl;
        } else {
            double amount;
            cout << "Enter amount to transfer: ";
            cin >> amount;
            if (amount < 0 || amount > balances[fromUser]) {
                cout << "Invalid amount or insufficient funds." << endl;
            } else {
                balances[fromUser] -= amount;
                balances[toUser] += amount;
                cout << "Transfer successful." << endl;
            }
        }

        }else if (choice == 6) {
    string fullname, username, password;
    cout << "0. Back\n";
    cout << "Enter full name: ";
    cin.ignore();
    getline(cin, fullname);
    if (fullname == "0") {
        cout << "Operation cancelled." << endl;
        continue;
    }

    cout << "Enter admin username: ";
    getline(cin, username);
    if (username == "0") {
        cout << "Operation cancelled." << endl;
        continue;
    }

    bool taken = false;
    for (const string& user : adminUsernames) {
        if (toLowerCase(user) == toLowerCase(username)) {
            taken = true;
            break;
        }
    }

    if (taken) {
        cout << "Username already taken." << endl;
    } else {
        cout << "Enter password: ";
       password = MaskPass();
       if (password.empty()) {
       cout << "Password cannot be empty. Try again." << endl;
        continue;
        }        
        if (password == "0") {
            cout << "Operation cancelled." << endl;
            continue;
        }
        fullnames.push_back(fullname);
        adminUsernames.push_back(username);
        adminPasswords.push_back(password);
        cout << "Admin created successfully!" << endl;
    }
    
} else if (choice == 7) {
    string fullname, username, password;
    cout << "0. Back\n";
    cout << "Enter full name: ";
    cin.ignore();
    getline(cin, fullname);
    
    if (fullname == "0") {
        cout << "Operation cancelled." << endl;
        continue;
    }

    cout << "Enter username: ";
    cin.ignore();
    getline(cin, username);
    if (username == "0") {
        cout << "Operation cancelled." << endl;
        continue;
    }

    bool taken = false;
    for (const string& user : usernames) {
        if (toLowerCase(user) == toLowerCase(username)) {
            taken = true;
            break;
        }
    }

    if (taken) {
        cout << "Username already taken." << endl;
    } else {
        cout << "Enter password: ";
       password = MaskPass();
          
        if (password.empty()) {
           cout << "Password cannot be empty. Try again." << endl;
            continue;
     }
        
        if (password == "0") {
            cout << "Operation cancelled." << endl;
            continue;
        }
        int accNum = nextAccountNumber++;
        fullnames.push_back(fullname);
        usernames.push_back(username);
        passwords.push_back(password);
        balances.push_back(0);
        accountNumbers.push_back(accNum);
        isBlocked.push_back(false);
        cout << "Client created successfully! Account number: " << accNum << endl;
        }
        
       }else if (choice == 8) {
            int accNum;
            cout<<"0.Back \n";
            cout << "Enter client Account number to modify name: ";

            cin >> accNum;
            cin.ignore();
                    
              if (accNum == 0) {
              cout << "Operation cancelled." << endl;
                 continue; 
               }

            int user = -1;
            for (int i = 0; i < accountNumbers.size(); i++) {
                if (accountNumbers[i] == accNum) {
                    user = i;
                    break;
                }
            }

            if (user == -1) {
                cout << "Account number not found." << endl;
            } else {
                string newName;
                cout << "Enter new full name: ";
                getline(cin, newName);
                fullnames[user] = newName;
                cout << "Client name updated successfully." << endl;
            }

        } else if (choice == 9) {
            cout << "Admin logged out." << endl;
            break;
        } else {
            cout << "Invalid choice. Try again." << endl;
        }
    }
}   

  void ChangePassword(vector<string>& passwords, int user) {
    string newPassword;
    cout << "0. Back" << endl;
    cout << "Enter new password: ";
    newPassword= MaskPass();
    
    if (newPassword == "0") {
        cout << "Password change cancelled." << endl;
        return;
    }
    if (newPassword.empty()) {
        cout << "Password cannot be empty. Try again." << endl;
        return;
    }
    
    passwords[user] = newPassword;
    cout << "Password changed successfully." << endl;
}

int main() {
    vector<string> adminUsernames = {"admin"};
    vector<string> adminPasswords = {"1234"};
    int nextAccountNumber = 10000;
    
    while (true) {
         int userType;
        cout << "=========== Welcome to Luxury Bank ==============" << endl;
        cout << "1.Client" << endl;
        cout <<"2.Admin" << endl;
        cout <<"3.Exit" << endl;
        cout <<"Select option: ";
        cin >> userType;
        cin.ignore();

        if (userType == 3) {
            cout << "GOOD BYE!" << endl;
            break;
        } else if (userType == 1) {
            string YesOrNo;
            cout << "Do you have an account? (Type Yes or No): ";
            cin >> YesOrNo;
            cin.ignore();

            if (YesOrNo == "Y" || YesOrNo == "y" || YesOrNo == "yes" || YesOrNo == "Yes" || YesOrNo == "YES" ) {
                string username;
                string password;
                cout << "Username: ";
                getline(cin, username);
                cout << "Password: ";
               password = MaskPass();

                int check = -1;
                for (int i = 0; i < usernames.size(); i++) {
                    if (toLowerCase(usernames[i]) == toLowerCase(username) && passwords[i] == password) {
                     check = i;
                     break;
                   }
                }

                if (check == -1) {
                    cout << "Invalid username or password." << endl;
                    
                    } else 
                       if (isBlocked[check]) {
                      cout << "Your account is blocked. Please contact the bank customer service or go to the nearest branch!" << endl;
                      cout << "Press Enter to continue...";
                      cin.ignore();
                } else {
            cout << "Welcome back " << "==> "<<fullnames[check]<< "!" << endl;
                   cout<<"Account No.: "<< accountNumbers[check]<<endl;
                    int choice;
                    while (true) {
                        cout  << "\n==== Client Menu ===" << endl;
                        cout << "0. Back" << endl;
                        cout << "1. Check Balance" << endl;
                        cout << "2. Deposit" << endl;
                        cout << "3. Withdraw" << endl;
                        cout << "4. Transfer" << endl;
                        cout << "5. Change Password" << endl;
                        cout << "6. Logout" << endl;
                        cout << "Select option: ";
                        cin >> choice;
                        cin.ignore();
                        
                        if (choice == 0) {
                    cout << "Going back to role selection..." << endl;
                          break;
                       }

                        if (choice == 1) {
                            ShowBalance(balances[check]);
                        } else if (choice == 2) {
                            balances[check] = deposit(balances[check]);
                        } else if (choice == 3) {
                            balances[check] = withdraw(balances[check]);
                        } else if (choice == 4) {
                            transfer(accountNumbers, balances, accountNumbers[check]);
                        } else if (choice == 5) {
                           ChangePassword(passwords, check);
                        } else if (choice == 6) {
                            cout << "Logging out..." << endl;
                            cout << "Logged out successfully!" << endl;
                            break;
                        } else {
                            cout << "Invalid choice. Try again." << endl;
                        }
                    }
                }
            } else if (YesOrNo == "N"  || YesOrNo == "n"  || YesOrNo == "No" || YesOrNo == "no" || YesOrNo == "NO") {
                string username, password, fullname;
                cout << "===== Create new account =====" << endl;
                cout << "Enter your full name: ";
                getline(cin, fullname);
                cout << "Username: ";
                getline(cin, username);

               bool taken = false;
               for (const string &user : usernames) {
                 if (toLowerCase(user) == toLowerCase(username)) {
                        taken = true;
                         break;
                  }
             } 

                if (taken) {
                    cout << "Username already Taken. Try a different one." << endl;
                } else {
                    cout << "Password: ";
                    password = MaskPass();
                    
                if (password.empty()) {
                    cout << "Password cannot be empty. Try again." << endl;
                    continue;
                    }
                    
                    fullnames.push_back(fullname);
                    usernames.push_back(username);
                    passwords.push_back(password);
                    balances.push_back(0);
                    int accNum = AccountNumber(nextAccountNumber);
                    accountNumbers.push_back(accNum);  
                    isBlocked.push_back(false);                               
                    cout << "Account created successfully!" << endl;
                    cout << "Your account number is: " << accNum << endl;
                    
                }
            } else {
                cout << "Invalid input. Please enter Yes or No." << endl;
            }
        } else if (userType == 2) {
            string enteredUsername; 
            string  enteredPassword;
            cout << "Enter admin username: ";           
            getline(cin, enteredUsername);
            cout << "Enter admin password: ";
            enteredPassword = MaskPass();
           bool valid = false;
         for (int i = 0; i < adminUsernames.size(); i++) {
         if (toLowerCase(adminUsernames[i]) == toLowerCase(enteredUsername) && adminPasswords[i] == enteredPassword) {
            valid = true;
            break;
        }
    }

    if (valid) {
       admin(usernames, fullnames, balances, accountNumbers, isBlocked, adminUsernames, adminPasswords, nextAccountNumber);
    } else {
        cout << "Access denied. Please try again." << endl;
     }
   }   
 }
return 0;
}
   
