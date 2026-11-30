/*
   CSCI 272 — Lesson 8
   Example 10: Static Data Members and Functions

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    Demonstrates:
    - Static class variables
    - Static member functions
    - Shared data across objects
    - Object counter
*/

#include <iostream>
#include <string>
using namespace std;

class Student
{
private:
    string name;

    // Static variable:
    // Only one shared count exists for the class.
    static int studentCount;

public:
    explicit Student(const string& n)
        : name(n)
    {
        // Increase count for each created object.
        cout << "Created: " << name << endl;
        ++studentCount;
    }

    // A copy creates a new object. Calling the other constructor counts it.
    Student(const Student& other)
        : Student(other.name)
    {
    }

    // = default asks the compiler to assign each instance field. Here it
    // assigns name, so the shared static count stays the same.
    Student& operator=(const Student&) = default;

    ~Student()
    {
        // Decrease count when an object is destroyed.
        studentCount--;

        cout << "Destroyed: " << name << endl;
    }

    void display() const
    {
        cout << "Student: " << name << endl;
    }

    // A static function has no current object (this). It can read the
    // shared count even before the first Student is constructed.
    static int getStudentCount()
    {
        return studentCount;
    }
};

// Static variable definition.
// Required here because we are using the
// traditional non-inline static member syntax.
int Student::studentCount = 0;

int main()
{
    // Access static function using class name.
    cout << "Initial student count: "
         << Student::getStudentCount() << endl;

    Student s1("Alex");
    Student s2("Maria");

    cout << "\nCurrent count: "
         << Student::getStudentCount() << endl;

    {
        Student s3("John");

        cout << "Inside scope: "
             << Student::getStudentCount() << endl;

        Student s4 = s1;
        cout << "After copying: " << Student::getStudentCount() << endl;
        s4 = s2;
        cout << "After assignment: " << Student::getStudentCount() << endl;
    }

    // s3 is destroyed upon leaving the scope.
    cout << "\nAfter scope: "
         << Student::getStudentCount() << endl;

    s1.display();
    s2.display();

    return 0;
}

/*
   TRY THIS:
   Predict the count after constructing s4, assigning s2 to s4, and
   leaving the inner block. Then trace the destructor messages.
*/
