/*
   CSCI 272 — Lesson 6
   Example 05: Stream States

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

   This example demonstrates:
   - Reading integers from a string
   - Checking extraction success
   - Detecting end-of-file
   - Handling a failed extraction
   - Resetting a stream using clear()
*/

#include <iostream>
#include <sstream>
#include <string>
using namespace std;

int main()
{
    // Four integers stored as characters.
    string data = "10 20 30 40";

    istringstream iss(data);

    int number;
    int sum = 0;

    cout << "Numbers extracted:\n";

    // Continue while an integer can be extracted.
    while (iss >> number)
    {
        cout << number << endl;

        sum += number;
    }

    cout << "\nSum: " << sum << endl;

    // With the original data, reading 40 reaches the end, and the next
    // extraction fails. With invalid text, the loop can stop before EOF.
    if (iss.eof())
    {
        cout << "End of string reached." << endl;
    }

    if (iss.fail())
    {
        cout << "Last extraction failed." << endl;
    }

    // clear() resets the error flags.
    // It does not move the reading position.
    iss.clear();

    // str(newString) replaces the stream contents.
    iss.str("100 200 300");

    sum = 0;

    while (iss >> number)
    {
        sum += number;
    }

    cout << "New sum: " << sum << endl;

    return 0;
}

/*
   EXPECTED OUTPUT:

   Numbers extracted:
   10
   20
   30
   40

   Sum: 100
   End of string reached.
   Last extraction failed.
   New sum: 600

   TRY THIS:

   1. Change data to "10 20 abc 40".
      What is the sum?

   2. Change data to "5 10 15 20 25".

   3. Remove iss.clear().
      Can the next loop read the new data?

   4. Try reading a double instead of an int.

   KEY CONCEPTS:

   good() -> No stream error flags are set.

   eof()  -> End-of-file condition detected.

   fail() -> failbit or badbit is set.

   clear() -> Resets stream error flags.

   Always check whether extraction
   succeeds before using the result.
*/
