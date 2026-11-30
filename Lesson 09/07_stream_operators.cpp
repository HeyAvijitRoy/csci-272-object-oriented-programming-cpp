/*
    CSCI 272 — Object-Oriented Programming in C++
    Lesson 9 — Stream Insertion and Extraction

    Instructor: Avijit Roy
    Teaching page: https://avijitroy.com/teaching/

    This example demonstrates:
    - Overloading << for output and >> for input
    - Using friend functions with ostream and istream
    - Returning streams by reference to support chaining
*/

#include <iostream>
#include <sstream>
#include <string>
using namespace std;

class Person
{
private:
    string name;
    int age;

public:
    Person(const string& n, int a) : name(n), age(a) {}

    // Output reads the Person, so use a const reference.
    // The stream is passed by non-const reference so writing can update it.
    friend ostream& operator<<(ostream& os, const Person& person);

    // Input changes the Person, so use a non-const reference.
    friend istream& operator>>(istream& is, Person& person);
};

// cout << person calls operator<<(cout, person).
ostream& operator<<(ostream& os, const Person& person)
{
    os << "Name: " << person.name << ", Age: " << person.age;

    // Returning the same stream enables:
    // cout << person << endl;
    // Using os also lets callers write to a string stream or a file stream.
    return os;
}

// cin >> person calls operator>>(cin, person).
istream& operator>>(istream& is, Person& person)
{
    // Input format: one-word name followed by integer age.
    // Read into temporary variables to avoid partly updating the object
    // if the input fails.
    string newName;
    int newAge;

    if (is >> newName >> newAge)
    {
        person.name = newName;
        person.age = newAge;
    }

    // Return the original stream with its state flags intact. This lets the
    // caller check success with if (cin >> p1) or continue with >> p2.
    return is;
}

int main()
{
    Person p1("Alice", 21);
    Person p2("Bob", 25);

    cout << "First person: " << p1 << endl;
    cout << "Second person: " << p2 << endl;

    // Chaining works because operator<< returns ostream&.
    cout << p1 << " | " << p2 << endl;

    // Sample input: David 30
    cout << "Enter a name and age: ";
    if (cin >> p1)
    {
        cout << "Updated person: " << p1 << endl;
    }
    else
    {
        cout << "Invalid input. Person remains: " << p1 << endl;
    }

    // The same overload works with any input stream. Returning records
    // lets the second extraction continue from where the first stopped.
    istringstream records("Emma 19 Noah 33");
    if (records >> p1 >> p2)
    {
        cout << "Chained input: " << p1 << " | " << p2 << endl;
    }

    // TRY THIS:
    // 1. Enter David 30 -> Name: David, Age: 30.
    // 2. Enter Emma 19 -> Name: Emma, Age: 19.
    // 3. Enter John abc -> extraction fails, Alice stays unchanged.
    // 4. Enter Mary Jane 24 -> fails because "Jane" is not an int.
    //    To accept full names, redesign input to use getline()
    //    for the name and a separate field/line for age.
    // 5. Enter Alex -5 -> currently accepted as an integer.
    //    Challenge: reject negative ages using is.setstate(ios::failbit).
    // 6. Change the string stream to "Emma 19 Noah abc". Read with
    //    records >> p1 >> p2; and print both people afterward.
    //    Predict which person changes when only the second extraction fails.
    // 7. Use an ostringstream in place of cout for the chained result,
    //    then display the text returned by str().

    // EXPECTED OUTPUT (input David 30):
    // First person: Name: Alice, Age: 21
    // Second person: Name: Bob, Age: 25
    // Name: Alice, Age: 21 | Name: Bob, Age: 25
    // Enter a name and age: David 30   [terminal echoes the input]
    // Updated person: Name: David, Age: 30
    // Chained input: Name: Emma, Age: 19 | Name: Noah, Age: 33

    return 0;
}
