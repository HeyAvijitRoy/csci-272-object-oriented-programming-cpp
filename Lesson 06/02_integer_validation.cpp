/*
   CSCI 272 — Lesson 6
   Example 02: Integer Input Validation

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

   This example demonstrates:
   - Reading input as a string
   - Converting a string into an integer
   - Detecting invalid input
   - Checking an allowed numeric range
   - Rejecting extra characters
*/

#include <iostream>
#include <sstream>
#include <string>
using namespace std;

int main()
{
    string input;
    int number;

    // Step 1: Read the entire input line.
    cout << "Enter an integer between 0 and 100: ";
    getline(cin, input);

    // Step 2: Create a stream from the entered string.
    istringstream iss(input);

    // Step 3: Attempt to extract an integer.
    if (iss >> number)
    {
        // Check for any additional non-whitespace data.
        // ws consumes remaining whitespace if the integer did not reach EOF.
        if (!iss.eof())
        {
            iss >> ws;
        }

        // eof() means we reached the end of the string.
        if (!iss.eof())
        {
            cout << "Invalid: Extra characters found."
                 << endl;
        }
        else if (number >= 0 && number <= 100)
        {
            cout << "Valid input: " << number << endl;
        }
        else
        {
            cout << "Input out of range." << endl;
        }
    }
    else
    {
        cout << "Invalid input. Enter an integer."
             << endl;
    }

    return 0;
}

/*
   TEST CASES:

   Input       Expected Result
   ----------------------------------
   50          Valid input: 50
   100         Valid input: 100
   150         Input out of range
   abc         Invalid integer
   25abc       Extra characters found
   45.7        Extra characters found
   -5          Input out of range

   TRY THIS:

   1. Change the valid range to 18–65.
   2. Test a negative integer.
   3. Try entering "50abc".
   4. Remove the extra-character check.
      Does "25abc" become accepted?

   KEY CONCEPT:
   Successful integer extraction does not
   necessarily mean the entire input is valid.
*/
