/*
   CSCI 272 — Lesson 8
   Example 01: Separate Interface and Implementation

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    We use MyClass without needing to know
    how its functions are implemented.
*/

#include <iostream>
#include "MyClass.h"
using namespace std;

int main()
{
    // Create an object.
    // The constructor initializes myVariable to 0.
    MyClass obj;

    cout << "Initial value:" << endl;
    obj.displayValue();

    // Call member functions using dot operator.
    obj.myFunction();
    obj.myFunction();
    obj.myFunction();

    cout << "After three increments:" << endl;
    obj.displayValue();

    return 0;
}

/*
   TRY THIS:
   1. Change the increment to 5 in MyClass.cpp. Predict the final value.
   2. Declare resetValue() in MyClass.h, define it in MyClass.cpp, and
      call it after the three increments.
*/
