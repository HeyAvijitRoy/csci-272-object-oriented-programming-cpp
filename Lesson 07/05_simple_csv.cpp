/*
   CSCI 272 — Lesson 7
   Example 05: Write and Read a Simple CSV File

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

   Use comma delimiters to read names with spaces. The sample uses
   three unquoted fields per record and creates a fresh clients.csv.
*/

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

int main()
{
    ofstream outFile("clients.csv", ios::trunc);
    if (!outFile)
    {
        cerr << "Could not create clients.csv.\n";
        return 1;
    }

    outFile << "account,name,balance\n"
            << "100,Ana Lopez,125.50\n"
            << "200,Ben Chen,-40.00\n"
            << "300,Cara Singh,0.00\n";

    // Finish writing and check the result before opening the file for reading.
    outFile.close();
    if (!outFile)
    {
        cerr << "Could not finish writing clients.csv.\n";
        return 1;
    }

    ifstream inFile("clients.csv");
    if (!inFile)
    {
        cerr << "Could not read clients.csv.\n";
        return 1;
    }

    string line;
    if (!getline(inFile, line) || line != "account,name,balance")
    {
        cerr << "Expected the header account,name,balance.\n";
        return 1;
    }

    int lineNumber = 1;
    while (getline(inFile, line))
    {
        ++lineNumber;
        istringstream row(line);
        int account;
        char comma;
        string name;
        double balance;

        // Each condition checks for one reason to reject the row:
        // 1. A quote anywhere in the row falls outside this example's format.
        // 2. >> reads the account and the next character, which must be a comma.
        // 3. getline() reads the name up to the next comma and keeps its spaces.
        //    find_first_not_of() returns npos when the name is empty or all whitespace.
        // 4. >> reads the balance as a double, and isfinite() checks that it is finite.
        // || stops at the first true condition, so later checks only use values
        // that were successfully read.
        if (line.find('"') != string::npos ||
            !(row >> account >> comma) || comma != ',' ||
            !getline(row, name, ',') ||
            name.find_first_not_of(" \t\r\n\f\v") == string::npos ||
            !(row >> balance) || !isfinite(balance))
        {
            cerr << "Invalid CSV record on line " << lineNumber << ".\n";
            return 1;
        }

        // ws consumes whitespace after the balance. If the stream still has
        // input, a suffix or another comma and field remain.
        if (!row.eof())
        {
            row >> ws;
        }
        if (!row.eof())
        {
            cerr << "Extra text or field on CSV line " << lineNumber << ".\n";
            return 1;
        }

        cout << account << " | " << name << " | "
             << fixed << setprecision(2) << balance << '\n';
    }

    if (inFile.bad() || !inFile.eof())
    {
        cerr << "Could not finish reading clients.csv.\n";
        return 1;
    }
    return 0;
}

/*
   TRY THIS:
   1. Run the example and look for the space in each printed name.
   2. Edit the sample rows in the source to include a blank name.
   3. Add a fourth field to a sample row. Which check catches it?
   4. Quoted names and commas inside names require a CSV parser that
      understands quoting. Try a quoted sample and trace where it is rejected.
*/
