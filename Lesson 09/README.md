# CSCI 272 - Lesson 09: Operator Overloading

Instructor: Avijit Roy

Teaching page: https://avijitroy.com/teaching/

This lesson uses operators such as `+`, `++`, and `<<` with objects you define. Review [Lesson 08](../Lesson%2008/README.md) for `this`, references, and friend functions, and [Lesson 06](../Lesson%2006/README.md) for string streams. The reading is Deitel Sections 10.1–10.11.

## Learning Outcomes

After completing the examples, you should be able to:

- match unary and binary operator expressions to their function calls;
- trace which object an operator modifies and what the expression returns;
- explain the signatures and return types of prefix and postfix increment;
- implement comparisons that agree with one another;
- choose a member or non-member overload for a given operand order; and
- overload stream operators so callers can chain operations and check the input state.

## Use the Examples as Experiments

Read the comments, predict the result, run the original program, then change one thing and explain the result. Every `.cpp` file has its own `main()`. Compile one file at a time in your IDE. Example 07 reads from the keyboard. The other examples use values in the source. Use small integer values in the arithmetic exercises so the results stay within the range of `int`.

## Learning Path

| File | Main idea | Expected behavior and experiment |
| --- | --- | --- |
| [01_unary_negation.cpp](01_unary_negation.cpp) | Use a unary member operator to construct a result | Negating `42` produces `-42` and leaves the original at `42`. Negate the result again. |
| [02_unary_increment.cpp](02_unary_increment.cpp) | Trace what prefix and postfix increment each return | Both objects reach `11`. Prefix returns the updated object; postfix returns a copy holding `10`. The address check shows that the prefix result refers to the same counter. |
| [03_binary_integer.cpp](03_binary_integer.cpp) | Identify the left and right operands in member `+` and `-` | With `5` and `7`, the sum is `12`, the difference is `-2`, and reversing subtraction gives `2`. Trace the result of adding a third object. |
| [04_binary_complex.cpp](04_binary_complex.cpp) | Add and subtract corresponding parts of two objects | `(3 + 2i) - (1.5 + 0.5i)` gives `1.5 + 1.5i`. Reverse the operands and check how the negative imaginary part is printed. |
| [05_comparison_operators.cpp](05_comparison_operators.cpp) | Return `bool` and reuse other comparisons | Scores `85` and `92` compare as different. The two scores of `85` compare as equal. Add `<=` and test equal values. |
| [06_nonmember_operators.cpp](06_nonmember_operators.cpp) | Use member and non-member overloads when operand order changes | `num + 10` and `10 + num` both give `30` when `num` holds `20`. Identify which function handles each expression. |
| [07_stream_operators.cpp](07_stream_operators.cpp) | Pass a stream by reference, update the object only on successful extraction, and chain calls | Enter `David 30` for a successful update or `David abc` to see the original person retained. The string-stream example reads two people in one expression. |

## Prefix and Postfix in Plain Language

Both `++x` and `x++` add 1 to `x`. The difference is which value the expression gives you when you save it, print it, or use it in a calculation.

Start with `x = 10` for each row.

| Statement | How to read it | `result` | `x` afterward |
| --- | --- | --- | --- |
| `int result = ++x;` | Add 1 to `x` and give me the new value. | 11 | 11 |
| `int result = x++;` | Give me the old value and still add 1 to `x`. | 10 | 11 |

If you write either form by itself on a line, such as `x++;`, you use only the increment. From the same starting value, either statement leaves `x` at `11`. Run [Example 02](02_unary_increment.cpp) to see the same behavior with a class object.

## Trace the Operator Calls

These are the function calls for the overloads shown in the examples.

| Expression | Function call | What to trace |
| --- | --- | --- |
| `-num` | `num.operator-()` in Example 01 | The member uses the current object and returns a new object. |
| `++num` | `num.operator++()` | It increments `num` and returns a reference to it. |
| `num++` | `num.operator++(0)` | The extra `int` marks postfix. The function saves the original value before incrementing. |
| `a + b` | `a.operator+(b)` in Example 03 | `this` points to `a`, and `b` is passed in as a const reference. |
| `10 + num` | `operator+(10, num)` in Example 06 | Both operands are parameters of the non-member overload. |
| `cout << person` | `operator<<(cout, person)` | The function returns the original output stream by reference. |
| `cin >> person` | `operator>>(cin, person)` | The function returns the original input stream, including any failure flags. |

Overloading keeps an operator's precedence, grouping, and operand count. For example, `a + b + c` groups as `(a + b) + c`. For the arithmetic and comparison overloads here, at least one operand must have a class or enumeration type.

## Stream Input Experiments

1. Run Example 07 and enter `David 30`. The first person updates to David, age 30.
2. Restart and enter `David abc`. The name can be read, but extracting the age fails. Both fields in the original object keep their values because the operator reads into temporary variables first.
3. Restart and enter `Mary Jane 24`. The first token is `Mary`, so the age extraction starts at `Jane` and fails. To accept a full name, design a format with a separator between the full name and age.
4. In the source, change the string-stream input to `Emma 19 Noah abc`. After attempting `records >> p1 >> p2`, print both people even if extraction fails. Predict which object was updated by that chain.

Example 07 uses formatted extraction for a one-word name and an integer age. Age range validation is a checkpoint. As in Lesson 06, integer extraction can read a numeric prefix such as `30` from `30abc` and leave the remaining characters in the stream.

## Checkpoint Challenges

1. In Example 02, start a counter at `5` and compare `auto old = counter++;` with `auto& updated = ++counter;` on fresh objects. Change the counter again and check which result reflects the change.
2. In Example 04, implement complex multiplication. Verify that `(2 + 3i) * (4 + 5i)` produces `-7 + 22i`.
3. In Example 05, implement `<=` and `>=` using the existing comparisons. Test a pair of equal scores and a pair of different scores.
4. In Example 07, reject ages outside 0–120 by setting `ios::failbit` before updating the person. Test `0`, `120`, `-1`, and `121`. Then write a person into an `ostringstream` and inspect the text from `str()`.

## Reflection Check

1. Where does a member operator get its left operand?
2. Why does postfix take an extra `int` parameter, and when is its return value saved?
3. Why does the left operand in `10 + num` make the non-member overload useful?
4. Which part of `const Integer& other` protects the right operand? What does the trailing `const` protect?
5. How does returning a stream by reference help both chaining and error checking?

## Distance Class Challenge

Create a `Distance` class that stores total centimeters as an integer. Overload `+`, `-`, `==`, and `<<`. With distances of 150 cm and 75 cm, the sum should print as `225 cm`, the difference as `75 cm`, and equality should be false. Reverse the subtraction to check `-75 cm`, then compare a distance with another distance of the same length.
