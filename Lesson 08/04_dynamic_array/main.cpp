/*
   CSCI 272 — Lesson 8
   Example 04: Dynamic Array and Rule of Five

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    File: main.cpp

    Follow the output to identify which
    special member function gets called.
*/

#include <iostream>
#include <utility>  // Provides std::move
#include "DynamicArray.h"
using namespace std;

int main()
{
    // STEP 1: Regular constructor
    cout << "\n--- 1. Constructor ---" << endl;

    DynamicArray arr1(3);

    arr1.setValue(0, 10);
    arr1.setValue(1, 20);
    arr1.setValue(2, 30);

    arr1.display();

    // STEP 2: Copy constructor
    cout << "\n--- 2. Copy Constructor ---" << endl;

    DynamicArray arr2 = arr1;

    arr2.display();

    // Modify arr2 to prove it is independent.
    arr2.setValue(0, 999);

    cout << "Original: ";
    arr1.display();

    cout << "Copied: ";
    arr2.display();

    // STEP 3: Copy assignment
    cout << "\n--- 3. Copy Assignment ---" << endl;

    DynamicArray arr3(2);

    arr3 = arr1;

    arr3.setValue(1, 222);
    cout << "Original after copy assignment: ";
    arr1.display();
    cout << "Assigned copy: ";
    arr3.display();

    // STEP 4: Move constructor
    cout << "\n--- 4. Move Constructor ---" << endl;

    // move() allows the move constructor to take ownership of arr1's buffer.
    // The constructor itself performs the transfer.
    DynamicArray arr4 = std::move(arr1);

    cout << "Moved-to arr4: ";
    arr4.display();

    cout << "Moved-from arr1: ";
    arr1.display();

    // STEP 5: Move assignment
    cout << "\n--- 5. Move Assignment ---" << endl;

    DynamicArray arr5(5);

    arr5 = std::move(arr2);

    cout << "Moved-to arr5: ";
    arr5.display();

    cout << "Moved-from arr2: ";
    arr2.display();

    cout << "\n--- End of main ---" << endl;

    // Destructors run automatically.
    return 0;
}

/*
   TRY THIS:
   1. Check that arr3's update leaves arr1 unchanged.
   2. Before the end of main(), assign arr4 to the empty arr1. Display both.
   3. Try setValue(-1, 7) or an index equal to the array size.
*/
