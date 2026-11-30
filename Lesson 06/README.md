# CSCI 272 - Lesson 06: String Streams

Instructor: Avijit Roy

Teaching page: https://avijitroy.com/teaching/

This lesson uses `istringstream` to read values from text and `ostringstream` to build formatted text. Review [Lesson 03](../Lesson%2003/README.md) for string indexing and `substr()`, and [Lesson 05](../Lesson%2005/README.md) for `getline()`, formatted extraction, and stream recovery. The reading for this lesson is Deitel Section 21.12.

## Learning Outcomes

After completing the examples, you should be able to:

- extract words, integers, decimals, and characters from a string;
- validate an entire input line after a successful numeric extraction;
- check the positions of digits and separators in structured text;
- use `ostringstream` and `str()` to build and retrieve a formatted report;
- explain why extraction loops stop and how to reuse a string stream; and
- parse, validate, and format a student record in memory.

## Use the Examples as Experiments

Read the comments, predict the result, run the program, change one thing, and explain what happened. Each `.cpp` file has its own `main()`. Compile and run one file at a time. Examples 01, 04, and 05 use text provided in the code. Examples 02, 03, 06, and 07 ask for one line of keyboard input.

## Learning Path

| File | Main idea | Expected behavior and experiment |
| --- | --- | --- |
| [01_istringstream_basics.cpp](01_istringstream_basics.cpp) | Extract several types with `>>` | `Input test 123 4.7 A` produces five labeled values. Replace `123` with `abc` and identify where the chain fails. |
| [02_integer_validation.cpp](02_integer_validation.cpp) | Validate conversion, trailing text, and range | `50` succeeds, `25abc` has extra characters, `abc` fails conversion, and `150` is out of range. Try `50` with trailing spaces. |
| [03_phone_validation.cpp](03_phone_validation.cpp) | Validate the exact `(xxx) xxx-xxxx` pattern | `(800) 555-1212` passes. `(800)555-1212` fails because it lacks the required space. Try `(000) 555-1212` and observe the area code. |
| [04_ostringstream_basics.cpp](04_ostringstream_basics.cpp) | Build a report with `<<`, format a GPA, and retrieve the string | GPA `3.756` displays as `3.76`. Append a status and compare the original `report` with a fresh call to `str()`. |
| [05_stream_state.cpp](05_stream_state.cpp) | Read until extraction fails, then reuse the stream | `10 20 30 40` totals `100`, and the replacement string totals `600`. Insert `abc` before `40` and compare the first sum and flags. |
| [06_student_record.cpp](06_student_record.cpp) | Parse a record, validate its fields, and build a report | `12345 Alice 87.5` produces `87.50` and grade B. Try `00123 Alice 87.5`, an out-of-range score, and an extra field. |
| [07_delimited_student_record.cpp](07_delimited_student_record.cpp) (optional) | Read a full name with delimiter-based `getline()` | The sample below displays `Mary Jane`, ID `00123`, score `87.50`, and grade B. Try leaving the name field empty or adding a fourth field. |

Run Example 07 with the following record.

```text
00123|Mary Jane|87.5
```

Each pipe marks the end of a field. The spaces within `Mary Jane` stay in the name. In Lesson 07, the same kind of record can come from a text file.

## Input Validation Experiments

1. Run Example 02 with `25`, `25abc`, `25 30`, and `25` followed by spaces. In each case, trace what `>> number` consumes, what `ws` consumes, and whether the stream reaches the end.
2. Run Example 03 with `(000) 555-1212` and `(000) 555 1212`. Identify the character position that makes the second input fail. Explain why a string keeps all three area-code digits.
3. In Example 05, compare `10 20 30 40` with `10 20 abc 40`. The first loop sums `100` in the original and `30` in the modified version. Check which case sets `eof()`, then remove `clear()` and see whether the replacement data can be read.
4. In Example 07, try `00123|Mary Jane|87.5abc` and `00123|Mary Jane|87.5|extra`. Trace which error comes from parsing the score and which comes from splitting the record.

## Ideas to Keep Separate

- `getline()` captures a complete line, including spaces. Formatted extraction with `>>` skips leading whitespace by default and reads a value according to the destination type. Extracting a `string` with `>>` reads one word, so Example 06 expects a single-word name.
- Integer extraction can succeed on the numeric prefix in `25abc`. Skipping trailing whitespace with `ws` and checking for the end catches the remaining `abc`. The range check then decides whether a parsed value is allowed.
- An extraction loop runs its body only after a successful read. `eof()` reports that the stream reached the end, while `fail()` reports a failed or unusable stream state. Reading the final number can set `eof()` while succeeding, and the next extraction also sets `failbit`. Call `clear()` to reset the flags and `str(newText)` to supply fresh input.
- `ostringstream::str()` returns the text accumulated so far. A string saved from an earlier call keeps its earlier contents. With `fixed` and `setprecision(2)`, the report displays two decimal places while the stored number retains its original value.
- A format check can confirm that a phone number has digits and separators in the expected positions. Example 03 checks the pattern only. Store identifiers such as area codes and student IDs as text when leading zeros matter.

## Checkpoint Challenges

1. Modify Example 01 to read one additional value. Predict what happens when the stored text omits it.
2. In Example 02, change the allowed range to 18–65. Test both boundaries, a value just outside each boundary, and a value with a suffix.
3. Extend Example 03 to accept `800-555-1212` as another exact pattern. Keep the existing parenthesized format working.
4. In Example 04, add a `Major` field and print the original `report` again. Use a fresh call to `str()` to display the new field.
5. Extend Example 06 to read an ID, a single-word name, a midterm score, and a final score. Check that both scores are in the range 0–100, then calculate a weighted score using 40% of the midterm and 60% of the final. Format the weighted score to two decimal places and include its letter grade. Input `12345 Alice 80 90` should produce `86.00` and grade B.

## Reflection Check

1. If `iss` holds `50 100`, what prints after `iss >> x >> y` and `cout << x + y` when `x` and `y` are integers?
2. What integer does `>>` extract from `25abc`, and what text remains?
3. What does `out.str()` return after `out << "Hello " << 272` when `out` is an `ostringstream`?
4. What sum does an extraction loop compute from `10 20 X 40`, and why does it stop?
5. Why does replacing the contents of a failed stream still require `clear()` before the next extraction?
6. Why does Example 06 display `00123` exactly as entered?
7. In Example 07, what does `getline(record, studentName, '|')` store, and where does the next read begin?
