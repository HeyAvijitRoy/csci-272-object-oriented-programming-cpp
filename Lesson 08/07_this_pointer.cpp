/*
   CSCI 272 — Lesson 8
   Example 07: The this Pointer

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    Demonstrates:
    - this points to the current object
    - Resolving parameter/member name conflicts
    - Returning *this for method chaining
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
    // In the initializer list, name(name) initializes the member from the parameter.
    Student(const string& name, int score)
        : name(name), score(score)
    {
    }

    void setScore(int score)
    {
        // Left side: object's score
        // Right side: parameter score
        this->score = score;
    }

    // Return the current object by reference.
    Student& addBonus(int bonus)
    {
        this->score += bonus;

        // *this dereferences the pointer to the current object.
        // Student& returns a reference to that object, so the next call updates it.
        return *this;
    }

    void display() const
    {
        cout << name << ": "
             << score << endl;
    }

    void showAddress() const
    {
        cout << "Current object address: "
             << this << endl;
    }
};

int main()
{
    Student s1("Alex", 80);
    Student s2("Maria", 90);

    s1.display();
    s2.display();

    cout << "\nUpdating Alex's score..." << endl;

    s1.setScore(85);
    s1.display();

    // Method chaining is possible because
    // addBonus() returns a reference to *this.
    s1.addBonus(5).addBonus(3);

    s1.display();

    cout << "\nChecking object addresses:" << endl;

    cout << "Address of s1: " << &s1 << endl;
    s1.showAddress();

    cout << "\nAddress of s2: " << &s2 << endl;
    s2.showAddress();

    return 0;
}

/*
   TRY THIS:
   Expand s1.addBonus(5).addBonus(3) into two separate calls. Predict the
   final score and compare it with the chained version.
*/
