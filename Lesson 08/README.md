# CSCI 272 - Lesson 08: More on Classes

Instructor: Avijit Roy

Teaching page: https://avijitroy.com/teaching/

This lesson extends the classes, pointers, and object lifetimes from [Lesson 04](../Lesson%2004/README.md). The reading is Deitel Sections 9.1–9.15.

## Learning Outcomes

After completing the examples, you should be able to:

- build a class project from a header, an implementation, and a driver;
- trace construction and destruction as objects enter and leave scope;
- distinguish copy construction, copy assignment, and transfer of ownership;
- initialize a member object and trace when it is created;
- use `.`, `->`, and `this` to access an object;
- explain which code gains private access through friendship; and
- use static members to share state across instances.

## Use the Examples as Experiments

Read the comments, predict the result, run the unchanged program, then change one thing and explain the result. Each standalone `.cpp` file has its own `main()`. Build one example at a time.

Examples 01 and 04 are multi-file projects. In your IDE, put the two `.cpp` files and the matching header from that example in one project. Build both source files together. The header is included by the sources. For Example 01, use `main.cpp` and `MyClass.cpp`. For Example 04, use `main.cpp` and `DynamicArray.cpp`. Keep the two projects separate, since each has its own `main()`.

## Learning Path

| Example | Main idea | Expected behavior and experiment |
| --- | --- | --- |
| 01 Separate interface and implementation ([driver](01_separate_interface/main.cpp), [header](01_separate_interface/MyClass.h), [implementation](01_separate_interface/MyClass.cpp)) | Declare the class in a header and define members with `ClassName::` | The value starts at `0` and reaches `3`. Change the increment in the implementation and rebuild. |
| [02 Constructors and destructors](02_constructor_destructor.cpp) | Trace local object lifetime | Maria is destroyed when the inner block ends. Alex and the default student are destroyed when `main()` ends. |
| [03 Copy construction and assignment](03_copy_vs_assignment.cpp) | Identify whether the destination already exists | `Student s2 = s1;` invokes the copy constructor. After construction, `s3 = s1;` invokes copy assignment. |
| 04 Dynamic array ([driver](04_dynamic_array/main.cpp), [header](04_dynamic_array/DynamicArray.h), [implementation](04_dynamic_array/DynamicArray.cpp)) | Deep copy and transfer ownership with the Rule of Five | Editing a copy leaves the original unchanged. Each move transfers the values and leaves its source empty in this class. |
| [05 Composition](05_composition.cpp) | Construct a `Date` member inside a `Student` | Each student displays their own birthdate. Add an enrollment date as a second member object. |
| [06 Dot and arrow](06_dot_and_arrow.cpp) | Access an object directly and through a pointer | A change through `ptr` is visible through `s1`. Compare `ptr->display()` with `(*ptr).display()`. |
| [07 The `this` pointer](07_this_pointer.cpp) | Refer to the current object and chain calls | Alex's score is `93` after the update and two bonuses. Each address printed by `showAddress()` matches the address of the object used for that call. |
| [08 Friend function](08_friend_function.cpp) | Grant private access to one non-member function | `auditAccount(account1)` displays the private balance. Call it for a second account. |
| [09 Friend class](09_friend_class.cpp) | Grant private access to members of another class | The grade manager updates Alex's score from `55` to `75`. The status changes from failed to passed. |
| [10 Static members](10_static_members.cpp) | Track how many objects are alive | The count is `2` before the block and `3` inside it. Copy construction raises it to `4`. Assignment leaves it at `4`, and leaving the block brings it back to `2`. |
| [11 Singleton](11_singleton.cpp) (optional) | Return a reference to one function-local static object | The constructor message appears once and both references have the same address. Call `getInstance()` again and predict the result. |

## Trace Copying and Moving

Start with Example 03. When you see an equals sign, check whether the statement also declares the destination. Then use the same question in Example 04 and check whether the source is passed through `std::move()`.

| Statement | Destination | Operation |
| --- | --- | --- |
| `DynamicArray arr2 = arr1;` | New object | Copy constructor |
| `arr3 = arr1;` | Existing object | Copy assignment |
| `DynamicArray arr4 = std::move(arr1);` | New object | Move constructor |
| `arr5 = std::move(arr2);` | Existing object | Move assignment |

The destructor, copy constructor, and copy assignment operator form the Rule of Three. The move constructor and move assignment operator complete the Rule of Five. In this example, the object owns a raw array. Copies allocate separate storage, moves transfer the pointer, and the destructor releases the storage still owned by the object. This implementation leaves a moved-from array empty and usable for later assignment. In a class that stores a `std::vector<int>` instead of directly owning an array, the vector can manage copying, moving, and cleanup.

## What Is a Singleton? (Optional)

A **Singleton** is a design pattern that gives a program one shared instance of a class. In [Example 11](11_singleton.cpp), both calls to `Singleton::getInstance()` return a reference to the same object.

- The **private constructor** restricts direct construction to code inside the class.
- The **function-local static object** is constructed on the first call to `getInstance()` and lives until the program exits.
- Deleting the **copy constructor** blocks creating another instance from the shared one. Deleting the **copy assignment operator** blocks assigning one Singleton object to another.

A Singleton can be useful when several parts of a program need the same resource. For example, a shared logger can keep log messages going to one file with the same settings. Code that calls `getInstance()` directly depends on that shared logger, which can make it harder to substitute a test logger.

Before running Example 11, predict how many times `Singleton created!` will print. Compare the two addresses, then add a third call to `getInstance()` and check your prediction again.

## Checkpoint Challenges

1. In Example 01, add `resetValue()`. Identify which file needs its declaration, definition, and call.
2. In Example 02, add another student inside the block. Write down the order of destructor messages before running the program.
3. In Example 04, change a value in `arr3` after copy assignment. Verify the source keeps its value. After the move, assign a new array to the empty `arr1`.
4. In Example 07, write the two bonus calls on separate lines and explain why the chained version updates the same object.
5. In Example 10, assign one existing student to another. Explain why the number of live objects stays the same.

## Reflection Check

1. Why does compiling only the driver in Example 01 leave the linker without definitions for the class members?
2. Why does `Student s2 = s1;` invoke a constructor even though the declaration contains `=`?
3. Why does copy assignment allocate before deleting the destination's old array?
4. When is the `Date` member constructed relative to the body of the `Student` constructor?
5. What does `this` point to during `s1.addBonus(5)`, and why can the returned reference call `addBonus()` again?
6. How does a friend function's access differ from a friend class's access?
7. Why can the program call `Student::getStudentCount()` before creating a student?

## Optional Student Management Challenge

Create `Student.h`, `Student.cpp`, and `main.cpp`. Give `Student` private name, ID, and score fields. Add a constructor, a destructor, a `setScore()` that uses `this`, and a static count of live objects. Account for copying if you allow it. Create and display two students, then use a pointer and `->` to call `display()` on one of them. As an extension, grant a `GradeManager` class access to update the score and check whether a student passed.
