/*
   CSCI 272 — Lesson 8
   Example 08: Friend Function

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    Demonstrates:
    - Private data members
    - Friend function declaration
    - Accessing private data from outside a class

    Real-world example: Bank account audit
*/

#include <iostream>
#include <string>
using namespace std;

class BankAccount
{
private:
    string owner;
    double balance;

public:
    BankAccount(const string& name, double amount)
        : owner(name), balance(amount)
    {
    }

    void display() const
    {
        cout << "Account owner: " << owner << endl;

        // We deliberately do not display
        // the balance in this regular function.
    }

    // FRIEND FUNCTION DECLARATION
    // auditAccount() is NOT a class member.
    // However, it can access private members.
    friend void auditAccount(const BankAccount& account);
};

// ----------------------------------------
// FRIEND FUNCTION IMPLEMENTATION
// ----------------------------------------

// Notice: no BankAccount:: is used here.
// This is a regular, non-member function.

void auditAccount(const BankAccount& account)
{
    cout << "\n--- Audit Report ---" << endl;

    // Accessing private members is allowed
    // because this function is declared friend.
    cout << "Owner: " << account.owner << endl;
    cout << "Balance: $" << account.balance << endl;
}

int main()
{
    BankAccount account1("Alex", 5000);

    account1.display();

    // Call the friend function normally.
    // Do not use account1.auditAccount().
    auditAccount(account1);

    // This would produce a compilation error:
    // cout << account1.balance;

    return 0;
}

/*
   TRY THIS:
   Add a second account. Call auditAccount() with each account and
   identify which parameter supplies the private data on each call.
*/
