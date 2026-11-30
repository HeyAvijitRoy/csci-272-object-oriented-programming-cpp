/*
   CSCI 272 — Lesson 8
   Example 01: Separate Interface and Implementation

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    File: MyClass.cpp

    This file implements HOW the class functions work.
*/

#include "MyClass.h"
#include <iostream>
using namespace std;

// MyClass:: matches this definition to the declaration in MyClass.h.
// The initializer list gives myVariable its value before the body runs.
MyClass::MyClass()
    : myVariable(0)
{
}

// Increases the private variable by 1.
void MyClass::myFunction()
{
    myVariable++;
}

// Displays the current value.
void MyClass::displayValue() const
{
    cout << "Current value: "
         << myVariable << endl;
}
