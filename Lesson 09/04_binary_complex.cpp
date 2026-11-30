/*
    CSCI 272 — Object-Oriented Programming in C++
    Lesson 9 — Operator Overloading with Complex Numbers

    Instructor: Avijit Roy
    Teaching page: https://avijitroy.com/teaching/

    This example demonstrates:
    - Adding and subtracting objects with multiple data members
    - Constructor initializer lists
    - Formatting positive and negative imaginary components
*/

#include <iostream>
using namespace std;

class Complex
{
private:
    double real;
    double imaginary;

public:
    // Initialize both data members directly.
    Complex(double re, double im) : real(re), imaginary(im) {}

    double getReal() const
    {
        return real;
    }

    double getImaginary() const
    {
        return imaginary;
    }

    // (a + bi) - (c + di) = (a - c) + (b - d)i
    Complex operator-(const Complex& other) const
    {
        return Complex(real - other.real, imaginary - other.imaginary);
    }

    // (a + bi) + (c + di) = (a + c) + (b + d)i
    Complex operator+(const Complex& other) const
    {
        return Complex(real + other.real, imaginary + other.imaginary);
    }

    // Display an object without changing it.
    void display() const
    {
        cout << real;

        // Avoid printing "3 + -2i" when the imaginary part is negative.
        if (imaginary < 0)
        {
            cout << " - " << -imaginary << "i";
        }
        else
        {
            cout << " + " << imaginary << "i";
        }
    }
};

int main()
{
    Complex num1(3.0, 2.0);   // 3 + 2i
    Complex num2(1.5, 0.5);   // 1.5 + 0.5i

    Complex difference = num1 - num2;
    Complex sum = num1 + num2;

    cout << "First number: ";
    num1.display();
    cout << endl;

    cout << "Second number: ";
    num2.display();
    cout << endl;

    cout << "Difference: ";
    difference.display();
    cout << endl;

    cout << "Sum: ";
    sum.display();
    cout << endl;

    // TRY THIS:
    // 1. Use num1(5, 2) and num2(3, 4).
    //    Difference = 2 - 2i; sum = 8 + 6i.
    // 2. Use num1(4, -3) and num2(2, 5).
    //    Difference = 2 - 8i; sum = 6 + 2i.
    // 3. Give both objects the same values.
    //    Difference = 0 + 0i.
    // 4. Reverse the subtraction: num2 - num1.
    //    With original values: -1.5 - 1.5i.
    // 5. CHALLENGE: Overload multiplication.
    //    (a + bi)(c + di) = (ac - bd) + (ad + bc)i
    //    For (2 + 3i) * (4 + 5i), expected: -7 + 22i.

    // EXPECTED OUTPUT:
    // First number: 3 + 2i
    // Second number: 1.5 + 0.5i
    // Difference: 1.5 + 1.5i
    // Sum: 4.5 + 2.5i

    return 0;
}
