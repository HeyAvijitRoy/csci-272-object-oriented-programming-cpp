/*
   CSCI 272 — Lesson 7
   Example 03: Append a Client Record

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

   Validate a new record and add it to the end of clients.txt.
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
    string line;
    cout << "Enter one account, one-word name, and balance: ";
    getline(cin, line);

    istringstream record(line);
    int account;
    string name;
    double balance;
    if (!(record >> account) || !isspace(record.peek()) ||
        !(record >> name >> balance) || !isfinite(balance))
    {
        cerr << "Expected an account, one-word name, and numeric balance.\n";
        return 1;
    }
    if (!record.eof())
    {
        record >> ws;
    }
    if (!record.eof())
    {
        cerr << "Extra text after the balance. Nothing was appended.\n";
        return 1;
    }

    // | combines file-opening flags:
    // ios::in lets us read the last byte of the existing file.
    // ios::out lets us write the new record.
    // ios::app places every write at the end and creates the file if needed.
    // ios::binary keeps the bytes as stored, so we can seek back exactly one byte.
    fstream file("clients.txt", ios::in | ios::out | ios::app | ios::binary);
    if (!file)
    {
        cerr << "Could not open clients.txt for appending.\n";
        return 1;
    }

    file.seekg(0, ios::end);
    const streampos end = file.tellg();
    if (end == streampos(-1))
    {
        cerr << "Could not find the end of clients.txt.\n";
        return 1;
    }

    // An empty file has no last byte. In a nonempty file, offset -1 from the
    // end locates that byte. If it is not '\n', add a newline so the next
    // record starts on its own line.
    bool needsNewline = false;
    if (end != streampos(0))
    {
        file.seekg(-1, ios::end);
        char lastCharacter;
        if (!file.get(lastCharacter))
        {
            cerr << "Could not read the last byte of clients.txt.\n";
            return 1;
        }
        needsNewline = lastCharacter != '\n';
    }

    // Reposition the stream before switching from reading to writing.
    file.seekp(0, ios::end);
    if (needsNewline)
    {
        file << '\n';
    }
    file << account << ' ' << name << ' '
         << fixed << setprecision(2) << balance << '\n';
    file.close();
    if (!file)
    {
        cerr << "Could not finish appending to clients.txt.\n";
        return 1;
    }

    cout << "Record appended. Run Example 02 to see the change.\n";
    return 0;
}

/*
   TRY THIS:
   1. Append 600 Finn 25.00 to the original five records.
   2. Run Example 02 again. Expect six records and a total of 351.00.
   3. Try 700 Gray 25abc. Compare clients.txt before and after.
*/
