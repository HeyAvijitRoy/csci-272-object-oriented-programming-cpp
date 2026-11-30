/*
   CSCI 272 — Lesson 8
   Example 03: Copy Construction and Copy Assignment

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    Copy Constructor:
    Creates a NEW object using an existing object.

    Copy Assignment:
    Copies values into an ALREADY EXISTING object.
*/

#include <iostream>
#include <string>
using namespace std;

class Student
{
private:
    string name;
    int score;

public:
    // Regular constructor
    Student(const string& n, int s)
        : name(n), score(s)
    {
        cout << "Regular constructor called!" << endl;
    }

    // const Student& reads the source by reference without making a copy
    // of the argument. The initializer list builds the new object's fields.
    Student(const Student& other)
        : name(other.name), score(other.score)
    {
        cout << "Copy constructor called!" << endl;
    }

    // COPY ASSIGNMENT OPERATOR
    Student& operator=(const Student& other)
    {
        // &other is the address of the source. this is the destination's address.
        if (this != &other)
        {
            name = other.name;
            score = other.score;
        }

        cout << "Copy assignment called!" << endl;

        // *this is the destination object. Returning a reference to it lets
        // the result of an assignment be used in another assignment.
        return *this;
    }

    void display() const
    {
        cout << "Name: " << name
             << ", Score: " << score << endl;
    }
};

int main()
{
    // STEP 1: Create first object
    Student s1("Alex", 90);

    // STEP 2: Create NEW object from s1
    // This calls the COPY CONSTRUCTOR.
    Student s2 = s1;

    // STEP 3: Create another object normally
    Student s3("Maria", 75);

    // STEP 4: Copy s1 into EXISTING s3
    // This calls COPY ASSIGNMENT.
    s3 = s1;

    cout << "\nFinal objects:" << endl;

    s1.display();
    s2.display();
    s3.display();

    return 0;
}

/*
   TRY THIS:
   Replace "Student s2 = s1;" with "Student s2(s1);". Predict which
   message appears. Then add "s2 = s3;" below both declarations.
*/
