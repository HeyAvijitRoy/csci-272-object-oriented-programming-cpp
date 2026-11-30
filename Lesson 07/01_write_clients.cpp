/*
   CSCI 272 — Lesson 7
   Example 01: Write Client Records

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

   Open an output file, validate each input line, and write one record per line.
   Run in a practice folder. Opening clients.txt here replaces its contents.
*/

#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

int main()
{
    // ofstream opens for output. trunc explicitly replaces old contents.
    ofstream outFile("clients.txt", ios::trunc);
    if (!outFile)
    {
        cerr << "Could not open clients.txt for writing.\n";
        return 1;
    }

    // Each balance written by this stream will have two decimal places.
    outFile << fixed << setprecision(2);

    cout << "Enter account, one-word name, and balance on each line.\n"
         << "Finish with EOF (Windows: Ctrl+Z then Enter, macOS/Linux: Ctrl+D).\n";

    string line;
    int count = 0;
    bool invalidRecord = false;

    // getline() reads one record at a time, including a final line with no newline.
    while (getline(cin, line))
    {
        istringstream record(line);
        int account;
        string name;
        double balance;

        // peek() looks at the next character without consuming it. Require
        // whitespace after the account so a line such as 100Ana 125 is invalid.
        if (!(record >> account) || !isspace(record.peek()) ||
            !(record >> name >> balance) || !isfinite(balance))
        {
            invalidRecord = true;
            break;
        }

        // After the three fields, accept spaces but reject extra text.
        if (!record.eof())
        {
            record >> ws;
        }
        if (!record.eof())
        {
            invalidRecord = true;
            break;
        }

        if (!(outFile << account << ' ' << name << ' ' << balance << '\n'))
        {
            cerr << "Could not write to clients.txt.\n";
            return 1;
        }

        ++count;
    }

    // Closing flushes buffered output. Check the stream afterward.
    outFile.close();
    if (!outFile)
    {
        cerr << "Could not finish writing clients.txt.\n";
        return 1;
    }

    if (invalidRecord)
    {
        cerr << "Invalid record on input line " << count + 1
             << ". Earlier complete records were saved.\n";
        return 1;
    }
    if (cin.bad() || !cin.eof())
    {
        cerr << "Could not finish reading keyboard input.\n";
        return 1;
    }

    cout << "Saved " << count << " record(s) to clients.txt.\n";
    return 0;
}

/*
   TRY THIS:
   1. Enter the five sample records in the lesson guide and finish with EOF.
   2. Run again with two records. Predict what remains in clients.txt.
   3. Enter one good record, then a line with a missing or invalid balance.
      Open clients.txt and check which record was written.
*/
