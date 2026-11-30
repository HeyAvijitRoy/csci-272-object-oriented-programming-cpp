/*
   CSCI 272 — Lesson 7
   Example 02: Read Client Records

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

   Read clients.txt from Example 01 and print a table and balance total.
*/

#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

void outputLine(int account, const string& name, double balance)
{
    cout << left << setw(10) << account
         << setw(15) << name << right
         << setw(12) << fixed << setprecision(2) << balance << '\n';
}

int main()
{
    ifstream inFile("clients.txt");
    if (!inFile)
    {
        cerr << "Could not open clients.txt. Run Example 01 in this working directory.\n";
        return 1;
    }

    cout << left << setw(10) << "Account"
         << setw(15) << "Name" << right << setw(12) << "Balance" << '\n';

    string line;
    int count = 0;
    double total = 0.0;

    // Use a new string stream for each line. A missing field cannot borrow
    // a value from the next line of the file.
    while (getline(inFile, line))
    {
        istringstream record(line);
        int account;
        string name;
        double balance;

        if (!(record >> account) || !isspace(record.peek()) ||
            !(record >> name >> balance) || !isfinite(balance))
        {
            cerr << "Invalid record on line " << count + 1 << " of clients.txt.\n";
            return 1;
        }
        if (!record.eof())
        {
            record >> ws;
        }
        if (!record.eof())
        {
            cerr << "Extra text on line " << count + 1 << " of clients.txt.\n";
            return 1;
        }

        outputLine(account, name, balance);
        total += balance;
        ++count;
    }

    // getline() stops at EOF or a read failure. Check which happened.
    if (inFile.bad() || !inFile.eof())
    {
        cerr << "Could not finish reading clients.txt.\n";
        return 1;
    }

    cout << "\nRecords: " << count
         << "\nTotal balance: " << fixed << setprecision(2) << total << '\n';
    return 0;
}

/*
   TRY THIS:
   1. Read the original five records. Expect a total of 326.00.
   2. In a practice copy, remove the last balance. Which line is reported?
   3. Restore the balance and remove the final newline only. Does the last
      record still count?
*/
