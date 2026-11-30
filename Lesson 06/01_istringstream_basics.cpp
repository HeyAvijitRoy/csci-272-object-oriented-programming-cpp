/*
   CSCI 272 — Lesson 6
   Example 01: istringstream Basics

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

   This example demonstrates:
   - Creating an istringstream object
   - Extracting multiple data types from a string
   - Using the >> extraction operator
   - Understanding how whitespace separates values
*/

#include <iostream>
#include <sstream>
#include <string>
using namespace std;

int main()
{
    // Step 1: Store different values in one string.
    // Everything here is initially text.
    string input = "Input test 123 4.7 A";

    // Step 2: Create an input string stream.
    // The stream will read characters from input.
    istringstream inputString(input);

    // Step 3: Declare variables to store extracted data.
    string word1;
    string word2;
    int number;
    double decimal;
    char letter;

    // Step 4: Extract data from left to right.
    // >> converts text to the appropriate data type.
    // Whitespace is skipped automatically.
    if (!(inputString >> word1 >> word2 >> number >> decimal >> letter))
    {
        cerr << "Could not extract all five values.\n";
        return 1;
    }

    // Step 5: Display the extracted values.
    cout << "First word: " << word1 << endl;
    cout << "Second word: " << word2 << endl;
    cout << "Integer: " << number << endl;
    cout << "Double: " << decimal << endl;
    cout << "Character: " << letter << endl;

    return 0;
}

/*
   EXPECTED OUTPUT:

   First word: Input
   Second word: test
   Integer: 123
   Double: 4.7
   Character: A

   TRY THIS:

   1. Replace 123 with 999.
   2. Replace 4.7 with 25.75.
   3. Add additional spaces between the values.
      Does the result change?
   4. Replace 123 with abc.
      What happens to integer extraction?

   KEY CONCEPT:
   istringstream extracts values in order. A failed extraction prevents
   the later extractions in the chain from reading more values.
*/
