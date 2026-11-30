/*
   CSCI 272 — Lesson 7
   Example 04: Search Accounts by Balance

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

   Rescan clients.txt for each menu request using clear() and seekg().
*/

#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

// enum class defines a type whose named choices are scoped to RequestType.
// Starting ZERO at 1 makes the following values 2, 3, and 4.
enum class RequestType
{
    ZERO = 1,
    CREDIT,
    DEBIT,
    END
};

RequestType getRequest()
{
    string line;
    while (true)
    {
        cout << "\n1 Zero balances\n"
             << "2 Credit balances (negative)\n"
             << "3 Debit balances (positive)\n"
             << "4 End\n"
             << "Choice: ";

        if (!getline(cin, line))
        {
            return RequestType::END;
        }

        // Validate a whole menu line before converting the integer to an enum.
        istringstream menu(line);
        int choice;
        if ((menu >> choice) && choice >= 1 && choice <= 4)
        {
            if (!menu.eof())
            {
                menu >> ws;
            }
            if (menu.eof())
            {
                // The range and end-of-line checks confirm a single choice
                // from 1 to 4. The cast converts it to the matching enum
                // value, so the integer 2 becomes RequestType::CREDIT.
                return static_cast<RequestType>(choice);
            }
        }

        cout << "Please enter a number from 1 to 4.\n";
    }
}

bool shouldDisplay(RequestType request, double balance)
{
    return (request == RequestType::ZERO && balance == 0.0)
        || (request == RequestType::CREDIT && balance < 0.0)
        || (request == RequestType::DEBIT && balance > 0.0);
}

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

    RequestType request = getRequest();
    while (request != RequestType::END)
    {
        // clear() resets the flags from the previous scan.
        // seekg() then moves the read position back to the beginning.
        inFile.clear();
        inFile.seekg(0, ios::beg);
        if (!inFile)
        {
            cerr << "Could not return to the start of clients.txt.\n";
            return 1;
        }

        int matches = 0;
        int lineNumber = 0;
        string line;
        cout << "\nMatching accounts:\n";

        while (getline(inFile, line))
        {
            ++lineNumber;
            istringstream record(line);
            int account;
            string name;
            double balance;

            // peek() checks the separator after the account without consuming it.
            if (!(record >> account) || !isspace(record.peek()) ||
                !(record >> name >> balance) || !isfinite(balance))
            {
                cerr << "Invalid record on line " << lineNumber << " of clients.txt.\n";
                return 1;
            }
            if (!record.eof())
            {
                record >> ws;
            }
            if (!record.eof())
            {
                cerr << "Extra text on line " << lineNumber << " of clients.txt.\n";
                return 1;
            }

            if (shouldDisplay(request, balance))
            {
                outputLine(account, name, balance);
                ++matches;
            }
        }

        if (inFile.bad() || !inFile.eof())
        {
            cerr << "Could not finish reading clients.txt.\n";
            return 1;
        }

        cout << "Matches: " << matches << '\n';
        request = getRequest();
    }

    cout << "End of run.\n";
    return 0;
}

/*
   TRY THIS:
   1. With the original five records, enter 1, 2, 3, and 4 on separate lines.
      Expect one zero, two credit, and two debit matches.
   2. Try 2abc and 9. Identify which menu check rejects each line.
   3. Remove only clear() and run two searches. What happens on the second?
*/
