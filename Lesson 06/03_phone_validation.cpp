/*
   CSCI 272 — Lesson 6
   Example 03: Phone Number Validation

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

   This example demonstrates:
   - Reading a complete string
   - Validating structured input
   - Using a function for validation
   - Extracting an identifier with substr()
*/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Function declaration
bool isValidPhoneNumber(const string& input);

int main()
{
    string phone;

    cout << "Enter a phone number "
         << "(e.g., (800) 555-1212): ";

    // getline() reads spaces as part of the input.
    getline(cin, phone);

    // Call our validation function.
    if (isValidPhoneNumber(phone))
    {
        cout << "Valid phone number!" << endl;

        // substr(1, 3) takes three characters starting at index 1.
        // Store them as text so an area code such as "000" keeps all its digits.
        string areaCode = phone.substr(1, 3);

        cout << "Area code: " << areaCode << endl;
    }
    else
    {
        cout << "Invalid phone number!" << endl;
        cout << "Required format: (xxx) xxx-xxxx"
             << endl;
    }

    return 0;
}

// Function definition
bool isValidPhoneNumber(const string& input)
{
    // Step 1: Check the total number of characters.
    if (input.length() != 14)
    {
        return false;
    }

    // Step 2: Check formatting characters.
    if (input[0] != '(' ||
        input[4] != ')' ||
        input[5] != ' ' ||
        input[9] != '-')
    {
        return false;
    }

    // Step 3: Check all required digit positions.
    for (int i = 0; i < 14; i++)
    {
        // Skip formatting characters.
        if (i == 0 || i == 4 ||
            i == 5 || i == 9)
        {
            continue;
        }

        // isdigit() checks whether a character is 0–9.
        if (!isdigit(static_cast<unsigned char>(input[i])))
        {
            return false;
        }
    }

    // All validation checks passed.
    return true;
}

/*
   TEST CASES:

   (800) 555-1212  -> Valid format, area code 800
   (000) 555-1212  -> Valid format, area code 000
   800-555-1212    -> Invalid
   (800)555-1212   -> Invalid
   (800) ABC-1212  -> Invalid
   (80) 555-1212   -> Invalid
   (800) 555-12AB  -> Invalid

   TRY THIS:

   1. Remove the length validation.
      Which character indexes might then be outside the string?

   2. Remove the check for the '-' character.
      Will (800) 555 1212 pass?

   3. Modify the function to accept phone
      numbers in 800-555-1212 format.

   4. Explain why the parameter uses
      const string& instead of string.

   KEY CONCEPT:
   Parsing and validation are related,
   but they are not the same operation.

   This program validates the format only.
   It does not verify that the telephone
   number is assigned or reachable.
*/
