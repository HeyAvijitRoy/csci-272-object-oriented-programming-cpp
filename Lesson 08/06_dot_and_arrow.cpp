/*
   CSCI 272 — Lesson 8
   Example 06: Dot and Arrow Operators

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    Demonstrates:
    - Object access with .
    - Pointer access with ->
    - Dereferencing with *
    - Dynamically allocated objects
*/

#include <iostream>
#include <string>
using namespace std;

class Student
{
public:
    string name;
    int score;

    void display() const
    {
        cout << name << " scored "
             << score << endl;
    }
};

int main()
{
    // ------------------------------------
    // EXAMPLE 1: Normal object
    // ------------------------------------

    Student s1;

    // Dot operator accesses members
    // through an actual object.
    s1.name = "Alex";
    s1.score = 90;

    s1.display();

    // ------------------------------------
    // EXAMPLE 2: Pointer to an object
    // ------------------------------------

    // Store the address of s1.
    Student* ptr = &s1;

    // Arrow operator accesses members
    // through a pointer to an object.
    ptr->name = "Maria";
    ptr->score = 95;

    ptr->display();
    // ptr points to s1, so the changes are visible through s1 as well.
    s1.display();

    // ------------------------------------
    // EXAMPLE 3: Dereference + dot
    // ------------------------------------

    // These two expressions are equivalent:
    ptr->display();
    (*ptr).display();

    // Parentheses are necessary because
    // . has higher precedence than *.

    // ------------------------------------
    // EXAMPLE 4: Dynamic object
    // ------------------------------------

    // Create a Student on the free store.
    Student* s2 = new Student{"John", 85};

    s2->display();

    // s2 came from new and needs delete. ptr points to the local s1,
    // whose lifetime ends automatically when main() leaves scope.
    delete s2;

    // Avoid leaving a dangling pointer.
    s2 = nullptr;

    return 0;
}

/*
   TRY THIS:
   Set ptr->score to 100. Predict what s1.display() prints.
*/
