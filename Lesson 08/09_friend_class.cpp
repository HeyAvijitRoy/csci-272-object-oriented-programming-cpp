/*
   CSCI 272 — Lesson 8
   Example 09: Friend Class

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    Demonstrates:
    - One class granting access to another class
    - Accessing private data from a friend class
*/

#include <iostream>
#include <string>
using namespace std;

class Student
{
private:
    string name;
    int examScore;

public:
    Student(const string& n, int score)
        : name(n), examScore(score)
    {
    }

    // Student grants GradeManager access to Student's private members.
    // Friendship is one-way. Reverse access would need its own declaration.
    friend class GradeManager;
};

// -------------------------------------
// Friend class
// -------------------------------------

class GradeManager
{
public:
    void displayStudent(const Student& s)
    {
        // Access private information directly.
        cout << "Student: " << s.name << endl;
        cout << "Score: " << s.examScore << endl;
    }

    void updateScore(Student& s, int newScore)
    {
        // s refers to the caller's original object, so this changes its score.
        s.examScore = newScore;
    }

    // const Student& lets us read the original student's score without copying.
    void checkPass(const Student& s)
    {
        if (s.examScore >= 60)
        {
            cout << "Status: Passed" << endl;
        }
        else
        {
            cout << "Status: Failed" << endl;
        }
    }
};

int main()
{
    Student s1("Alex", 55);

    GradeManager manager;

    manager.displayStudent(s1);
    manager.checkPass(s1);

    cout << "\nUpdating score..." << endl;

    manager.updateScore(s1, 75);

    manager.displayStudent(s1);
    manager.checkPass(s1);

    return 0;
}

/*
   TRY THIS:
   Call updateScore() with 59, then with 60. Trace why it takes a
   non-const reference and why checkPass() can take a const reference.
*/
