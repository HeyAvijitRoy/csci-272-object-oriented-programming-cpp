/*
   CSCI 272 — Lesson 8
   Example 04: Dynamic Array and Rule of Five

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/
*/

#include "DynamicArray.h"
#include <iostream>
#include <stdexcept>
using namespace std;

DynamicArray::DynamicArray(int n)
    : arr(nullptr), size(n)
{
    if (n < 0)
    {
        throw invalid_argument("Size cannot be negative.");
    }

    if (size > 0)
    {
        // The parentheses value-initialize each int to zero.
        arr = new int[size]();
    }
}

DynamicArray::~DynamicArray()
{
    // Match new[] with delete[]. A null pointer is safe to delete.
    delete[] arr;
}

DynamicArray::DynamicArray(const DynamicArray& other)
    : arr(other.size == 0 ? nullptr : new int[other.size]), size(other.size)
{
    // A deep copy owns a separate allocation with the same values.
    for (int i = 0; i < size; ++i)
    {
        arr[i] = other.arr[i];
    }
}

DynamicArray& DynamicArray::operator=(const DynamicArray& other)
{
    if (this != &other)
    {
        // Prepare the copy first. If allocation throws, this object still
        // owns its original array.
        // The condition before ? selects nullptr for an empty source.
        int* newArr = other.size == 0 ? nullptr : new int[other.size];
        for (int i = 0; i < other.size; ++i)
        {
            newArr[i] = other.arr[i];
        }

        delete[] arr;
        arr = newArr;
        size = other.size;
    }

    // Return the destination by reference, so assignments can chain.
    return *this;
}

DynamicArray::DynamicArray(DynamicArray&& other) noexcept
    : arr(other.arr), size(other.size)
{
    // Both pointers initially hold the same address. Clear the source pointer
    // so only the destination will release that allocation.
    other.arr = nullptr;
    other.size = 0;
}

DynamicArray& DynamicArray::operator=(DynamicArray&& other) noexcept
{
    // When both names refer to the same object, keep its allocation.
    if (this != &other)
    {
        delete[] arr;
        arr = other.arr;
        size = other.size;
        other.arr = nullptr;
        other.size = 0;
    }

    return *this;
}

void DynamicArray::setValue(int index, int value)
{
    // With zero-based indexing, the last valid index is size - 1.
    if (index >= 0 && index < size)
    {
        arr[index] = value;
    }
    else
    {
        cout << "Invalid index!\n";
    }
}

void DynamicArray::display() const
{
    cout << "Array:";
    for (int i = 0; i < size; ++i)
    {
        cout << ' ' << arr[i];
    }
    cout << '\n';
}
