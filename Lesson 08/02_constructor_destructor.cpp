/*
   CSCI 272 — Lesson 8
   Example 02: Constructors and Destructors

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    Demonstrates:
    - Default constructor
    - Parameterized constructor
    - Destructor
    - Object lifetime
*/

#include <iostream>
#include <string>
using namespace std;

class Student
{
private:
    string name;
    int studentID;

public:
    // DEFAULT CONSTRUCTOR
    // Called when no arguments are supplied.
    Student()
        : name("Unknown"), studentID(0)
    {
        cout << "Default constructor called!" << endl;
    }

    // PARAMETERIZED CONSTRUCTOR
    // Called when arguments are supplied.
    Student(const string& n, int id)
        : name(n), studentID(id)
    {
        cout << "Parameterized constructor called for "
             << name << endl;
    }

    // DESTRUCTOR
    // Same name as class but begins with ~
    // No return type and no parameters.
    ~Student()
    {
        cout << "Destructor called for "
             << name << endl;
    }

    void display() const
    {
        cout << "Name: " << name
             << ", ID: " << studentID << endl;
    }
};

int main()
{
    cout << "--- Creating first student ---" << endl;

    Student s1;
    s1.display();

    cout << "\n--- Creating second student ---" << endl;

    Student s2("Alex", 101);
    s2.display();

    cout << "\n--- Entering new scope ---" << endl;

    {
        // This student exists only inside these braces.
        Student s3("Maria", 102);
        s3.display();

        cout << "Inside the scope." << endl;
    }

    // s3 has been destroyed at this point.
    cout << "\nWe are outside the scope." << endl;

    cout << "\nEnd of main." << endl;

    // s2 and s1 are destroyed in reverse order.
    return 0;
}

/*
   TRY THIS:
   Add a second student inside the inner block. Predict the order of the
   two destructor messages when execution leaves that block.
*/
