/*
    CSCI 272 — Object-Oriented Programming in C++
    Lesson 9 — Non-Member and Friend Operators

    Instructor: Avijit Roy
    Teaching page: https://avijitroy.com/teaching/

    This example demonstrates:
    - Overloading + with different operand types
    - Comparing member and non-member functions
    - Friend functions and private member access
*/

#include <iostream>
using namespace std;

class Integer
{
private:
    int value;

public:
    // explicit prevents automatic conversion from int to Integer.
    // We use it here to make the overloads easier to demonstrate.
    explicit Integer(int val) : value(val) {}

    int getValue() const
    {
        return value;
    }

    void setValue(int val)
    {
        value = val;
    }

    // Member overload: Integer + int
    Integer operator+(int right) const
    {
        return Integer(value + right);
    }

    // For int + Integer, both operands are parameters of a non-member
    // function. friend lets that function read the private value.
    friend Integer operator+(int left, const Integer& right);

    // Non-member unary minus: one explicit parameter.
    friend Integer operator-(const Integer& obj);
};

// No Integer:: prefix because this is not a member function.
// Both operands appear as explicit parameters.
Integer operator+(int left, const Integer& right)
{
    return Integer(left + right.value);
}

Integer operator-(const Integer& obj)
{
    return Integer(-obj.value);
}

// A non-member operator does NOT have to be a friend.
// This function uses the public getter instead of private access.
Integer operator-(int left, const Integer& right)
{
    return Integer(left - right.getValue());
}

int main()
{
    Integer num(20);

    Integer a = num + 10;  // num.operator+(10)
    Integer b = 10 + num;  // operator+(10, num)
    Integer c = -num;      // operator-(num)
    Integer d = 10 - num;  // operator-(10, num)

    cout << "num + 10: " << a.getValue() << endl;
    cout << "10 + num: " << b.getValue() << endl;
    cout << "-num: " << c.getValue() << endl;
    cout << "10 - num: " << d.getValue() << endl;
    cout << "Original: " << num.getValue() << endl;

    // TRY THIS:
    // 1. Change num(20) to num(50).
    //    a = 60; b = 60; c = -50; d = -40.
    // 2. Change num(20) to num(-5).
    //    a = 5; b = 5; c = 5; d = 15.
    // 3. Temporarily remove/comment BOTH the friend declaration
    //    and definition of operator+(int, const Integer&).
    //    "num + 10" still works, but "10 + num" will not compile.
    //    A built-in int cannot call an Integer member function.
    // 4. Restore the overload. Replace right.value with
    //    right.getValue() in its definition. Now remove its
    //    friend declaration. It still works!
    //    Friendship is necessary only if private access is needed.
    // 5. Remove friendship from the unary overload without
    //    changing obj.value: the compiler reports private access.

    // EXPECTED OUTPUT:
    // num + 10: 30
    // 10 + num: 30
    // -num: -20
    // 10 - num: -10
    // Original: 20

    return 0;
}
