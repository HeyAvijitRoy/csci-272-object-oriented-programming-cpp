# CSCI 272 - Lesson 07: Sequential File Processing

Instructor: Avijit Roy

Teaching page: https://avijitroy.com/teaching/

This lesson moves the stream operations from [Lesson 05](../Lesson%2005/README.md) and the line validation from [Lesson 06](../Lesson%2006/README.md) into programs that store and retrieve records. The reading for this lesson is Deitel Sections 14.1–14.4.

## Learning Outcomes

After completing the examples, you should be able to:

- open text files for reading, replacing, and appending;
- check whether a file opened and whether a read or write completed;
- parse one record at a time and report a malformed line by number;
- rewind an input stream and explain what `clear()` and `seekg()` each do;
- read unquoted CSV fields that contain spaces; and
- trace read and write byte positions in a small file.

## Use the Examples as Experiments

Read the comments, predict the result, run the program, change one thing, and explain what happened. Each `.cpp` file has its own `main()`. Compile and run one file at a time.

Use a practice working directory. Examples 01, 05, and 06 replace their output files on each run. The working directory is where the IDE launches the program, which can differ from the folder containing the source code. Run Examples 01–04 in the same working directory so they use the same `clients.txt`.

## Learning Path

| File | Main idea | Expected behavior and experiment |
| --- | --- | --- |
| [01_write_clients.cpp](01_write_clients.cpp) | Open an output file with `ios::trunc` and write validated records | Enter the sample below and end input. Expect five records in `clients.txt`, each with two decimal places. |
| [02_read_clients.cpp](02_read_clients.cpp) | Open an input file, read one record per line, and total balances | The original file gives five records and a total of `326.00`. In a practice copy, remove the final balance and check the reported line number. |
| [03_append_client.cpp](03_append_client.cpp) | Use `ios::app` to add a record while keeping existing lines | Add `600 Finn 25.00` and run Example 02 again. Expect six records and a total of `351.00`. |
| [04_credit_inquiry.cpp](04_credit_inquiry.cpp) | Use an `enum class` menu to filter and rescan the file | Enter `1`, `2`, `3`, and `4` on separate lines. The original sample yields one zero, two credit, and two debit matches. |
| [05_simple_csv.cpp](05_simple_csv.cpp) | Create a CSV file and parse its header and fields | The three records display full names such as `Ana Lopez`. Edit the sample in the source to add a fourth field and trace which check rejects it. |
| [06_optional_stream_positions.cpp](06_optional_stream_positions.cpp) (optional) | Use `tellp()`, `seekp()`, `tellg()`, and `seekg()` | The file contains `ABXDE` after the write. The program reads `X` at offset 2 and `E` one byte before the end. |

## Sample Run

Paste these lines into Example 01.

```text
100 Ana 125.50
200 Ben -40.00
300 Cara 0.00
400 Diego 250.75
500 Eva -10.25
```

After the last line, signal EOF. In a Windows console, press **Ctrl+Z**, then **Enter** on a new line. In macOS or Linux, press **Ctrl+D** on an empty input line. If your IDE offers a preloaded input box, paste the five lines there and let the input end after the last record.

1. Run Example 02 and compare its total with your own sum.
2. In Example 03, enter `600 Finn 25.00`. Run Example 02 again and confirm that Finn appears.
3. In Example 04, search credits first and then debits. The credit results show Ben and Eva. The debit results show Ana and Diego, plus Finn if you appended him.
4. Rerun Example 01 and enter the original five lines to reset the file.

## Ideas to Keep Separate

- Opening with `ios::trunc` replaces the file. Opening with `ios::app` sends writes to the end. Example 03 adds a newline before appending when the existing final record lacks one.
- `getline()` defines the record boundary. A fresh `istringstream` extracts and validates the fields on that line. A final complete line still counts when the file has no final newline. A line with missing fields produces an error.
- In the inquiry example, `clear()` resets the flags left by a scan. Then `seekg(0, ios::beg)` moves the read position to the start. The named menu value `RequestType::CREDIT` represents choice 2. The program checks the number before converting it with `static_cast`.
- The plain-text examples use one-word names. The CSV example reads the name up to the next comma, so spaces stay in the name. Its format is limited to three unquoted fields without embedded commas.
- `tellg()` and `seekg()` refer to the read position. `tellp()` and `seekp()` refer to the write position. Example 06 opens the file in binary mode so each displayed byte offset is predictable.

## Checkpoint Challenges

1. Enter one complete line and then a line with a missing balance in Example 01. Predict what will be saved and compare with the file contents.
2. Copy `clients.txt` into a separate working directory and keep its filename. Remove only the final newline. Run Examples 02, 03, and 02 again on the copy. Then remove the last balance and compare the result.
3. Add a menu choice to Example 04 that shows every account. Update the enum, prompt, validation range, and filter.
4. Give the CSV example a row with an extra field and another with an empty name. Compare the reported errors.

## Reflection Check

1. Why does Example 02 need to run in the same working directory as Example 01?
2. How does reading one line at a time reveal a missing balance at the end of a file?
3. What happens if Example 04 calls `clear()` between searches and leaves out `seekg()`?
4. Why do commas let the CSV example keep the space in `Ana Lopez`?
5. Why does writing at offset 2 produce `ABXDE`?
