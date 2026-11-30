/*
    CSCI 272 — Object-Oriented Programming in C++
    Lesson 9 — Prefix and Postfix Increment

    Instructor: Avijit Roy
    Teaching page: https://avijitroy.com/teaching/

    This example demonstrates:
    - Overloading ++object and object++
    - Distinguishing mutation from returned value
    - Returning *this by reference versus returning a copy
*/

#include <iostream>
using namespace std;

class MyNumber
{
private:
    int value;

public:
    MyNumber(int val) : value(val) {}

    int getValue() const
    {
        return value;
    }

    // PREFIX: ++object
    // Increment the current object first, then return it.
    // MyNumber& means we return a reference, not a new copy.
    MyNumber& operator++()
    {
        ++value;
        return *this;
    }

    // POSTFIX: object++
    // The unused int distinguishes postfix from prefix.
    // The compiler passes 0 for this marker when you write object++.
    MyNumber operator++(int)
    {
        MyNumber old = *this; // Save a copy before incrementing.
        ++value;              // Modify the current object.
        return old;           // Return the original value.
    }
};

int main()
{
    MyNumber prefix(10);
    MyNumber postfix(10);

    // first is declared by value, so it copies the object returned by reference.
    MyNumber first = ++prefix; // prefix.operator++()
    MyNumber second = postfix++; // postfix.operator++(0)

    cout << "Prefix result: " << first.getValue() << endl;
    cout << "Prefix object: " << prefix.getValue() << endl;

    cout << "Postfix result: " << second.getValue() << endl;
    cout << "Postfix object: " << postfix.getValue() << endl;

    // Both original objects started at 10 and now hold 11.
    // ++prefix gives first the new value (11).
    // postfix++ gives second the saved old value (10).

    // Another example: standalone increments.
    MyNumber counter(5);
    MyNumber& alias = ++counter;
    cout << "Prefix returned counter: " << boolalpha << (&alias == &counter) << endl;
    counter++;
    cout << "Counter after two increments: " << counter.getValue() << endl;

    // TRY THIS:
    // 1. Change both starting values from 10 to 20.
    //    Prefix: returned 21, object 21.
    //    Postfix: returned 20, object 21.
    // 2. Change both starting values to -1.
    //    Prefix: returned 0, object 0.
    //    Postfix: returned -1, object 0.
    // 3. Add: ++(++counter);
    //    Counter will become 9 after the two earlier increments.
    //    This works because prefix returns a reference to counter.
    // 4. Implement prefix -- and postfix -- using the same pattern.

    // EXPECTED OUTPUT:
    // Prefix result: 11
    // Prefix object: 11
    // Postfix result: 10
    // Postfix object: 11
    // Prefix returned counter: true
    // Counter after two increments: 7

    return 0;
}
