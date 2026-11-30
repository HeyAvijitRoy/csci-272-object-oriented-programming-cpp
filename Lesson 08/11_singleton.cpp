/*
   CSCI 272 — Lesson 8
   Example 11: Singleton Pattern (Optional)

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    Demonstrates:
    - Static member functions
    - Private constructor
    - Deleted copy operations
    - One shared instance
*/

#include <iostream>
using namespace std;

class Singleton
{
private:
    // Private constructor:
    // Outside code cannot create objects directly.
    Singleton()
    {
        cout << "Singleton created!" << endl;
    }

public:
    // Prevent copying the singleton.
    Singleton(const Singleton&) = delete;

    Singleton& operator=(const Singleton&) = delete;

    // A static member function can be called through the class name.
    // The & in Singleton& means callers receive a reference to the shared object.
    static Singleton& getInstance()
    {
        // The first call constructs this function-local static object.
        // Its lifetime extends to program exit.
        static Singleton instance;

        return instance;
    }

    void showMessage() const
    {
        cout << "Hello from Singleton!" << endl;
    }
};

int main()
{
    // These would produce compilation errors:
    // Singleton s1;
    // Singleton s2;

    // Access the single instance.
    Singleton& obj1 = Singleton::getInstance();

    obj1.showMessage();

    // Request the instance again.
    Singleton& obj2 = Singleton::getInstance();

    obj2.showMessage();

    // Compare addresses.
    cout << "\nAddress of obj1: " << &obj1 << endl;
    cout << "Address of obj2: " << &obj2 << endl;
    cout << "Same instance: " << boolalpha << (&obj1 == &obj2) << endl;

    // Addresses are the same because both
    // references refer to the same instance.

    return 0;
}

/*
   TRY THIS:
   Predict how many times the constructor message appears when
   getInstance() is called a third time.
*/
