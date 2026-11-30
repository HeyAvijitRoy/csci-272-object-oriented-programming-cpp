/*
   CSCI 272 — Lesson 6
   Example 06: Student Record Processing

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

   This example demonstrates:
   - Reading a formatted student record
   - Extracting data using istringstream
   - Validating the extracted information
   - Creating a report using ostringstream
   - Reusing functions from previous lessons

   Example input:
   12345 Alice 87.5
*/

#include <iostream>
#include <sstream>
#include <string>
#include <iomanip>
using namespace std;

// Function declaration
string generateReport(
    const string& id,
    const string& name,
    double score
);

int main()
{
    string input;

    cout << "Enter student ID, name, and score: ";
    getline(cin, input);

    // Convert one input line into a stream.
    istringstream iss(input);

    string studentID;
    string studentName;
    double score;

    // Step 1: Extract all three values.
    if (!(iss >> studentID >> studentName >> score))
    {
        cout << "Invalid student record!" << endl;
        return 1;
    }

    // Step 2: Skip any trailing whitespace and check for extra data.
    if (!iss.eof())
    {
        iss >> ws;
    }

    if (!iss.eof())
    {
        cout << "Extra data found!" << endl;
        return 1;
    }

    // Step 3: Require a digit-only ID with at least one nonzero digit.
    // find_first_not_of returns string::npos if no such character exists.
    // Keeping the ID as text preserves leading zeros in the report.
    bool validID = studentID.find_first_not_of("0123456789") == string::npos
        && studentID.find_first_not_of('0') != string::npos;

    if (!validID || score < 0 || score > 100)
    {
        cout << "Invalid student ID or score!"
             << endl;
        return 1;
    }

    // Step 4: Generate formatted output.
    string report = generateReport(
        studentID,
        studentName,
        score
    );

    // Step 5: Display the final report.
    cout << "\n" << report;

    return 0;
}

// Function definition
string generateReport(
    const string& id,
    const string& name,
    double score
)
{
    // Create a string stream for output.
    ostringstream out;

    out << "===== STUDENT REPORT =====\n";

    out << "ID: " << id << "\n";

    out << "Name: " << name << "\n";

    out << fixed << setprecision(2);

    out << "Score: " << score << "\n";

    // Determine letter grade.
    if (score >= 90)
    {
        out << "Grade: A\n";
    }
    else if (score >= 80)
    {
        out << "Grade: B\n";
    }
    else if (score >= 70)
    {
        out << "Grade: C\n";
    }
    else if (score >= 60)
    {
        out << "Grade: D\n";
    }
    else
    {
        out << "Grade: F\n";
    }

    out << "==========================\n";

    // Return formatted report as a string.
    return out.str();
}

/*
   SAMPLE INPUT:
   12345 Alice 87.5

   EXPECTED OUTPUT:

   ===== STUDENT REPORT =====
   ID: 12345
   Name: Alice
   Score: 87.50
   Grade: B
   ==========================

   ADDITIONAL TESTS:

   12345 Bob 95.5    -> Grade A
   12345 John 65     -> Grade D
   12345 Anna 120    -> Invalid score
   00123 John 90     -> Grade A, ID displayed as 00123
   abc John 90       -> Invalid student ID
   12345 Sam abc     -> Invalid record
   12345 Sam 90 xyz  -> Extra data

   TRY THIS:

   1. Add Pass/Fail status to the report.

   2. Modify the grade boundaries.

   3. Add a fourth field for student age.

   4. What happens with a name like
      "Mary Jane"?
      Why does >> read only "Mary"?

   5. Modify the program to calculate
      a grade from two exam scores.

   KEY CONCEPT:
   istringstream reads structured data.
   ostringstream builds formatted results.

   Together they support data processing
   without needing an external file.
*/
