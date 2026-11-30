/*
   CSCI 272 — Lesson 8
   Example 05: Composition

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    Demonstrates:
    - One class containing an object of another class
    - HAS-A relationship
    - Constructor initialization lists
*/

#include <iostream>
#include <string>
using namespace std;

// ----------------------------------
// CLASS 1: Date
// ----------------------------------

class Date
{
private:
    int month;
    int day;
    int year;

public:
    // Constructor initializes date information.
    Date(int m, int d, int y)
        : month(m), day(d), year(y)
    {
    }

    void display() const
    {
        cout << month << "/"
             << day << "/"
             << year;
    }
};

// ----------------------------------
// CLASS 2: Student
// ----------------------------------

class Student
{
private:
    string name;

    // Composition:
    // A Student HAS-A Date object.
    Date birthdate;

public:
    // Constructor initialization list:
    // Members are constructed in declaration order before the body runs.
    // const Date& lets us read the supplied date without a parameter copy.
    // birthdate(dob) constructs the student's own Date from the supplied Date.
    Student(const string& n, const Date& dob)
        : name(n), birthdate(dob)
    {
        cout << "Student created!" << endl;
    }

    void display() const
    {
        cout << "Student: " << name << endl;

        cout << "Date of birth: ";

        // Call a function of the contained object.
        birthdate.display();

        cout << endl;
    }
};

int main()
{
    // Create a Date object.
    Date dob(5, 15, 2003);

    // Pass that Date object into Student.
    Student s1("Alex", dob);

    s1.display();

    cout << "\nAnother student:" << endl;

    // Create another Student using a temporary Date.
    Student s2("Maria", Date(8, 21, 2002));

    s2.display();

    return 0;
}

/*
   TRY THIS:
   Add a Date member named enrollmentDate. Pass it to the Student
   constructor and display it below the birthdate.
*/
