/*
   CSCI 272 — Lesson 6
   Example 04: ostringstream Basics

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

   This example demonstrates:
   - Creating an ostringstream object
   - Inserting different data types
   - Formatting numbers
   - Obtaining a string using str()
   - Adding more content to a stream
*/

#include <iostream>
#include <sstream>
#include <string>
#include <iomanip>
using namespace std;

int main()
{
    // Step 1: Create an output string stream.
    ostringstream outputString;

    string studentName = "John";
    string studentID = "12345";
    double gpa = 3.756;

    // Step 2: Insert data using <<.
    // This is similar to using cout.
    outputString << "Student Information\n";

    outputString << "Name: "
                 << studentName << "\n";

    outputString << "Student ID: "
                 << studentID << "\n";

    // fixed displays decimal notation.
    // setprecision(2) displays 2 decimal places.
    outputString << fixed << setprecision(2);

    outputString << "GPA: " << gpa << "\n";

    // Step 3: Retrieve the constructed string.
    string report = outputString.str();

    // Step 4: Print the report.
    cout << report;

    // Step 5: Append additional data.
    outputString << "Status: Active\n";

    cout << "\nUpdated Report:\n";
    cout << outputString.str();

    // Step 6: Demonstrate storing a memory address.
    int number = 22;

    outputString << "Address of number: "
                 << &number << "\n";

    cout << "\nFinal Report:\n";
    cout << outputString.str();

    return 0;
}

/*
   EXPECTED OUTPUT:

   Student Information
   Name: John
   Student ID: 12345
   GPA: 3.76

   Updated Report:
   Student Information
   Name: John
   Student ID: 12345
   GPA: 3.76
   Status: Active

   The final report also shows the
   memory address of number, which can vary between runs.

   TRY THIS:

   1. Change GPA from 3.756 to 3.999.
      Observe the formatting.

   2. Change setprecision(2) to setprecision(3).

   3. Add another field called "Major".

   4. Display report again after appending
      the status. Does report automatically
      contain the new content?

   KEY CONCEPT:
   str() returns the current string contents.

   The previously stored report variable
   will not automatically update when
   more content is inserted into the stream.
*/
