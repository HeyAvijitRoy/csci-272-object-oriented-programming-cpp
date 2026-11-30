/*
   CSCI 272 — Lesson 6
   Example 07: Delimited Student Record (Optional)

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

   This example demonstrates:
   - Using getline() with a delimiter to read fields from a string
   - Keeping spaces inside a name and leading zeros in an ID
   - Parsing a score with a separate istringstream
   - Building a formatted report with ostringstream
*/

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

int main()
{
    string input;
    cout << "Enter student ID|full name|score: ";
    getline(cin, input);

    istringstream record(input);
    string studentID;
    string studentName;
    string scoreText;

    // The third argument tells getline() where the current field ends.
    // It consumes the pipe character and keeps the spaces inside the field.
    if (!getline(record, studentID, '|') ||
        !getline(record, studentName, '|') ||
        !getline(record, scoreText, '|'))
    {
        cerr << "Expected three fields in the form ID|name|score.\n";
        return 1;
    }

    // The score should end at the end of the line. If the last getline()
    // stopped at another pipe, the record has an extra field.
    if (!record.eof())
    {
        cerr << "Extra field after the score.\n";
        return 1;
    }

    // Apply the same ID rule as Example 06 while keeping the ID as text.
    bool validID = studentID.find_first_not_of("0123456789") == string::npos
        && studentID.find_first_not_of('0') != string::npos;

    // find_first_not_of() looks for the first character outside the listed
    // whitespace characters (space, tab, newline, carriage return, form feed,
    // and vertical tab). It returns string::npos if the name is empty or all
    // whitespace. The || makes either an invalid ID or a blank name an error.
    if (!validID || studentName.find_first_not_of(" \t\r\n\f\v") == string::npos)
    {
        cerr << "Enter a valid student ID and a nonblank name.\n";
        return 1;
    }

    // getline() gave us score text. Extract a double from that field only.
    istringstream scoreInput(scoreText);
    double score = 0.0;
    if (!(scoreInput >> score))
    {
        cerr << "Enter a numeric score.\n";
        return 1;
    }

    // Allow trailing whitespace while catching a suffix such as 87.5abc.
    if (!scoreInput.eof())
    {
        scoreInput >> ws;
    }

    if (!scoreInput.eof() || !(score >= 0.0 && score <= 100.0))
    {
        cerr << "Enter one score between 0 and 100.\n";
        return 1;
    }

    char grade = 'F';
    if (score >= 90)
    {
        grade = 'A';
    }
    else if (score >= 80)
    {
        grade = 'B';
    }
    else if (score >= 70)
    {
        grade = 'C';
    }
    else if (score >= 60)
    {
        grade = 'D';
    }

    ostringstream report;
    report << "===== STUDENT REPORT =====\n"
           << "ID: " << studentID << '\n'
           << "Name: " << studentName << '\n'
           << "Score: " << fixed << setprecision(2) << score << '\n'
           << "Grade: " << grade << '\n'
           << "==========================\n";

    cout << '\n' << report.str();
    return 0;
}

/*
   SAMPLE INPUT:
   00123|Mary Jane|87.5

   EXPECTED REPORT:
   ===== STUDENT REPORT =====
   ID: 00123
   Name: Mary Jane
   Score: 87.50
   Grade: B
   ==========================

   TRY THIS:
   1. Enter 00123|Mary Jane and identify which getline() fails.
   2. Enter 00123||87.5 and see what happens when the name field is empty.
   3. Enter 00123|Mary Jane|87.5abc. What remains after extracting the double?
   4. Enter 00123|Mary Jane|87.5| and trace where the last getline() stops.
*/
