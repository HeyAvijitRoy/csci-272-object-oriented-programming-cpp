/*
    CSCI 272 — Object-Oriented Programming in C++
    Lesson 9 — Unary Operator Overloading

    Instructor: Avijit Roy
    Teaching page: https://avijitroy.com/teaching/

    This example demonstrates:
    - Overloading unary minus (-)
    - Returning a new object without changing the original
    - const member functions
*/

#include <iostream>
using namespace std;

class MyNumber
{
private:
    int value;

public:
    MyNumber(int val)
        : value(val)
    {
    }

    int getValue() const
    {
        return value;
    }

    // Unary minus works with ONE object.
    // As a member function, it needs no explicit parameter:
    // the current object is already available through this.
    // The trailing const means this function cannot modify
    // the ordinary data members of the current object.
    MyNumber operator-() const
    {
        // If value is 42, construct a NEW object containing -42.
        // The current object's value remains 42.
        return MyNumber(-value);
    }
};

int main()
{
    MyNumber num(42);

    cout << "Original: " << num.getValue() << endl;

    MyNumber result = -num;

    // The above expression is equivalent to:
    // MyNumber result = num.operator-();

    cout << "Negated: " << result.getValue() << endl;
    cout << "Original after negation: " << num.getValue() << endl;

    // A second example: negating a negative value.
    MyNumber negative(-15);
    MyNumber positive = -negative;
    cout << "Negating -15: " << positive.getValue() << endl;

    // TRY THIS:
    // 1. Change num(42) to num(-20).
    //    Original = -20; negated = 20; original still = -20.
    // 2. Change num(42) to num(0).
    //    Both values will be 0.
    // 3. Add:
    //    MyNumber restored = -result;
    //    cout << restored.getValue() << endl;
    //    With the original input, the result will be 42.
    // 4. Why would "value = -value;" inside operator-()
    //    be undesirable? It would modify the original object,
    //    and would not compile with the current const qualifier.

    // EXPECTED OUTPUT (original values):
    // Original: 42
    // Negated: -42
    // Original after negation: 42
    // Negating -15: 15

    return 0;
}
