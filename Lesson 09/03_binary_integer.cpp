/*
    CSCI 272 — Object-Oriented Programming in C++
    Lesson 9 — Binary Operator Overloading with Integer

    Instructor: Avijit Roy
    Teaching page: https://avijitroy.com/teaching/

    This example demonstrates:
    - Overloading + and - as member functions
    - const reference parameters and const member functions
    - Separating interface and implementation in one source file
*/

#include <iostream>
using namespace std;

// CLASS INTERFACE (could be placed in Integer.h)
class Integer
{
private:
    int value;

public:
    Integer(int val);
    int getValue() const;
    void setValue(int val);

    Integer operator+(const Integer& other) const;
    Integer operator-(const Integer& other) const;
};

// CLASS IMPLEMENTATION (could be placed in Integer.cpp)
Integer::Integer(int val)
    : value(val)
{
}

int Integer::getValue() const
{
    return value;
}

void Integer::setValue(int val)
{
    value = val;
}

// Binary + has two operands but only one explicit parameter.
// For num1 + num2:
// this  -> num1 (left operand)
// other -> num2 (right operand)
// const Integer& avoids copying and prevents changing other.
// The trailing const prevents modification of the current object.
Integer Integer::operator+(const Integer& other) const
{
    // A member of Integer can access private data of another Integer.
    return Integer(this->value + other.value);
}

Integer Integer::operator-(const Integer& other) const
{
    return Integer(this->value - other.value);
}

int main()
{
    Integer num1(5);
    Integer num2(7);

    Integer sum = num1 + num2;
    // Equivalent: Integer sum = num1.operator+(num2);

    Integer difference = num1 - num2;
    Integer reversed = num2 - num1;

    cout << "Sum: " << sum.getValue() << endl;
    cout << "Difference: " << difference.getValue() << endl;
    cout << "Reversed difference: " << reversed.getValue() << endl;

    // Neither operator changes the original objects.
    cout << "num1: " << num1.getValue() << endl;
    cout << "num2: " << num2.getValue() << endl;

    Integer num3(10);
    Integer total = num1 + num2 + num3;
    // + groups left to right. The object returned by num1 + num2 becomes
    // the left operand of the second +.
    cout << "Total of three objects: " << total.getValue() << endl;

    // TRY THIS:
    // 1. Use num1(20) and num2(8).
    //    Sum = 28; difference = 12; reversed = -12; total = 38.
    // 2. Use num1(-5) and num2(7).
    //    Sum = 2; difference = -12; reversed = 12; total = 12.
    // 3. Insert num1.setValue(100); BEFORE calculating sum.
    //    With num2(7), sum becomes 107.
    // 4. Implement operator* and test Integer(3) * Integer(4).
    //    Expected result: 12.
    // 5. What is the difference between -num1 and num1 - num2?
    //    One operand (unary) versus two operands (binary).
    //    This class only defines binary minus.

    // EXPECTED OUTPUT:
    // Sum: 12
    // Difference: -2
    // Reversed difference: 2
    // num1: 5
    // num2: 7
    // Total of three objects: 22

    return 0;
}
