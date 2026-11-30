/*
    CSCI 272 — Object-Oriented Programming in C++
    Lesson 9 — Comparison Operator Overloading

    Instructor: Avijit Roy
    Teaching page: https://avijitroy.com/teaching/

    This example demonstrates:
    - Returning bool instead of a class object
    - Overloading ==, !=, <, and >
    - Using overloaded operators inside if statements
*/

#include <iostream>
using namespace std;

class Score
{
private:
    int points;

public:
    Score(int p) : points(p) {}

    int getPoints() const
    {
        return points;
    }

    // A comparison returns true or false, not a Score object.
    bool operator==(const Score& other) const
    {
        return points == other.points;
    }

    bool operator!=(const Score& other) const
    {
        // Negate the result of the existing equality test.
        return !(*this == other);
    }

    bool operator<(const Score& other) const
    {
        return points < other.points;
    }

    bool operator>(const Score& other) const
    {
        // a > b means b < a.
        return other < *this;
    }
};

int main()
{
    Score student1(85);
    Score student2(92);
    Score student3(85);

    // boolalpha displays true/false instead of 1/0.
    cout << boolalpha;

    cout << "student1 == student2: " << (student1 == student2) << endl;
    cout << "student1 == student3: " << (student1 == student3) << endl;
    cout << "student1 != student2: " << (student1 != student2) << endl;
    cout << "student1 < student2: " << (student1 < student2) << endl;
    cout << "student1 > student2: " << (student1 > student2) << endl;

    // Real-world example: compare scores to find the higher score.
    if (student1 > student2)
    {
        cout << "Student 1 has the higher score." << endl;
    }
    else if (student2 > student1)
    {
        cout << "Student 2 has the higher score." << endl;
    }
    else
    {
        cout << "Both scores are equal." << endl;
    }

    // TRY THIS:
    // 1. Change student1(85) to student1(95).
    //    student1 > student2 becomes true.
    // 2. Change student2(92) to student2(85).
    //    All three scores are equal with the original student1/student3.
    // 3. Remove boolalpha to see true printed as 1 and false as 0.
    // 4. Implement >= and <=.
    //    Test the boundary case: Score(80) >= Score(80) is true.
    // 5. Why should operator== return bool rather than Score?
    //    Discuss how the result is used in an if condition.

    // EXPECTED OUTPUT:
    // student1 == student2: false
    // student1 == student3: true
    // student1 != student2: true
    // student1 < student2: true
    // student1 > student2: false
    // Student 2 has the higher score.

    return 0;
}
