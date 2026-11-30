/*
   CSCI 272 — Lesson 8
   Example 04: Dynamic Array and Rule of Five

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

    File: DynamicArray.h

    Topics:
    - Dynamic memory allocation
    - Constructor and destructor
    - Copy constructor
    - Copy assignment
    - Move constructor
    - Move assignment
*/

#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

class DynamicArray
{
private:
    int* arr;   // Owns the array. An empty object has nullptr here.
    int size;   // Number of elements

public:
    // explicit prevents an implicit conversion from int to DynamicArray.
    explicit DynamicArray(int n);

    // Destructor
    ~DynamicArray();

    // Rule of Three: copying
    DynamicArray(const DynamicArray& other);

    DynamicArray& operator=(const DynamicArray& other);

    // Rule of Five: moving
    // noexcept promises that no exception leaves these operations.
    // They transfer a pointer and size without allocating.
    // && is an rvalue reference. std::move lets an existing array bind to it.
    DynamicArray(DynamicArray&& other) noexcept;

    DynamicArray& operator=(DynamicArray&& other) noexcept;

    // Regular member functions
    void setValue(int index, int value);
    void display() const;
};

#endif
