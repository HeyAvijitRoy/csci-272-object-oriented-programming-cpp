/*
   CSCI 272 — Lesson 8
   Example 01: Separate Interface and Implementation

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    File: MyClass.h

    This is the HEADER FILE.
    It describes WHAT the class contains,
    without implementing its functions.
*/

// On the first inclusion, #ifndef keeps these declarations and #define
// marks the header as included. On later inclusions in the same .cpp file,
// the preprocessor skips the guarded section.
#ifndef MYCLASS_H
#define MYCLASS_H

class MyClass
{
private:
    // Private: cannot be accessed directly from main()
    int myVariable;

public:
    // Constructor declaration
    // Automatically runs when an object is created.
    MyClass();

    // Function declarations (prototypes)
    void myFunction();
    // The trailing const lets this method read myVariable without changing it.
    void displayValue() const;
};

#endif // MYCLASS_H
