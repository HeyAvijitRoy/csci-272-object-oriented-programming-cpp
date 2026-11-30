# CSCI 272 — Object-Oriented Programming in C++

[![Language: C++](https://img.shields.io/badge/language-C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Course: CSCI 272](https://img.shields.io/badge/course-CSCI%20272-243B53?style=flat-square)](https://avijitroy.com/teaching/)

Clear examples, guided experiments, and practice activities for learning object-oriented programming in C++.

**[Open Assignment 1](assignments/assignment-01.md)** · **[Start with Lesson 01](Lesson%2001/README.md)** · **[Continue to Lesson 02](Lesson%2002/README.md)** · **[Explore Lesson 03](Lesson%2003/README.md)** · **[Explore Lesson 04](Lesson%2004/README.md)** · **[Explore Lesson 05](Lesson%2005/README.md)** · **[Explore Lesson 06](Lesson%2006/README.md)** · **[Explore Lesson 07](Lesson%2007/README.md)** · **[Explore Lesson 08](Lesson%2008/README.md)** · **[Explore Lesson 09](Lesson%2009/README.md)** · **[Find the current syllabus](https://avijitroy.com/teaching/)** · **[Open Brightspace](https://brightspace.cuny.edu/)**

> Read the code. Predict what it will do. Run it. Change one thing. Explain the result.

## Course Snapshot

| | |
| --- | --- |
| **Course** | CSCI 272 — Object-Oriented Programming in C++ |
| **Institution** | John Jay College of Criminal Justice, CUNY |
| **Instructor** | Avijit Roy |
| **Department** | Mathematics and Computer Science |
| **Current syllabus** | Select CSCI 272 on the [teaching page](https://avijitroy.com/teaching/) |

This repository helps students move from procedural C++ toward clear, modular object-oriented design. The examples are intentionally focused so that each new idea can be traced, tested, and explained before it is used in a larger program.

> [!IMPORTANT]
> The current syllabus provides the official course outline and schedule. **Brightspace is the authority for weekly materials, announcements, assignments, due dates, submissions, grades, and schedule changes.**

## Start Here

1. Complete [Assignment 1](assignments/assignment-01.md) when it is announced on Brightspace.
2. Open the [Lesson 01 guide](Lesson%2001/README.md).
3. Continue with the [Lesson 02 guide](Lesson%2002/README.md) after the Lesson 01 core examples.
4. Explore the [Lesson 03 guide](Lesson%2003/README.md) for strings.
5. Explore the [Lesson 04 guide](Lesson%2004/README.md) for classes and objects.
6. Continue with the [Lesson 05 guide](Lesson%2005/README.md) for streams and input/output.
7. Explore the [Lesson 06 guide](Lesson%2006/README.md) for string streams.
8. Continue with the [Lesson 07 guide](Lesson%2007/README.md) for sequential file processing.
9. Explore the [Lesson 08 guide](Lesson%2008/README.md) for class design, copying, and object lifetime.
10. Continue with the [Lesson 09 guide](Lesson%2009/README.md) for operator overloading.
11. Choose the next example in the lesson's learning path.
12. Predict its output before compiling it.
13. Run the unchanged program and compare the result with your prediction.
14. Complete at least one `TRY THIS` task and explain what changed and why.

The goal is not to copy a finished program. The goal is to understand the decisions, trace the data, test an idea, and learn from the result.

## Lesson Catalog

| Lesson | Topics | Materials |
| --- | --- | --- |
| [Lesson 01](Lesson%2001/README.md) | Functions, arrays, and pointers | 17 runnable examples, guided modifications, expected behavior, checkpoint challenges, and reflection questions |
| [Lesson 02](Lesson%2002/README.md) | Function templates and vectors | 12 runnable examples, guided modifications, expected behavior, checkpoint challenges, and reflection questions |
| [Lesson 03](Lesson%2003/README.md) | Strings, text input, searching, and algorithms | 14 runnable examples, guided modifications, a text analyzer, checkpoint challenges, and reflection questions |
| [Lesson 04](Lesson%2004/README.md) | Classes, objects, encapsulation, constructors, pointers, and lifetime | 9 runnable examples, optional copy construction, guided experiments, checkpoint challenges, and reflection questions |
| [Lesson 05](Lesson%2005/README.md) | Streams, formatted and unformatted I/O, input buffers, and recovery | 11 runnable examples, keyboard experiments, checkpoint challenges, and reflection questions |
| [Lesson 06](Lesson%2006/README.md) | String streams, full-line validation, stream states, and report formatting | 7 runnable examples, including an optional delimited record, plus experiments, checkpoint challenges, and reflection questions |
| [Lesson 07](Lesson%2007/README.md) | Sequential text files, file modes, repeated scans, simple CSV, and stream positions | 6 runnable examples, a sample run, checkpoint challenges, and reflection questions |
| [Lesson 08](Lesson%2008/README.md) | Class interfaces, object lifetime, copy and move, composition, friendship, and static members | 11 runnable examples, including two multi-file projects and an optional Singleton example, plus checkpoints and a student management challenge |
| [Lesson 09](Lesson%2009/README.md) | Operator overloading, prefix and postfix increment, comparisons, and stream insertion and extraction | 7 runnable examples, operator traces, stream input experiments, and a Distance class challenge |

Each lesson directory has its own `README.md`. Read that guide before opening individual source files; it explains the sequence, prerequisites, expected results, and practice tasks.

## Assignment Catalog

| Assignment | Focus | Instructions |
| --- | --- | --- |
| Assignment 1 | GitHub account, public course repository, README files, commits, and first C++ practice file | [Open Assignment 1](assignments/assignment-01.md) |

The [assignments index](assignments/README.md) lists published instructions. Brightspace remains authoritative for due dates, submission areas, rubrics, feedback, grades, and changes.

## How the Materials Are Designed

Every lesson is built around active practice:

- **Focused examples:** each program introduces one main idea.
- **Prediction first:** decide what should happen before asking the compiler.
- **Safe experimentation:** make small changes and distinguish compiler errors from runtime behavior.
- **Visible expectations:** compare your observation with a stated result or relationship.
- **Explanation:** describe what the program did and why it did it.
- **Cumulative practice:** combine ideas only after the individual pieces are clear.

Examples may prioritize instructional clarity and step-by-step reasoning over production-level complexity. Later lessons will revisit earlier techniques in more modular designs.

## Course Topic Map

The repository will support practice with:

- functions, function templates, arrays, pointers, vectors, and strings;
- classes, objects, constructors, and destructors;
- encapsulation, composition, and separate interfaces and implementations;
- streams, stringstreams, text files, and CSV files;
- operator overloading and dynamic memory;
- inheritance, polymorphism, and class templates;
- searching, sorting, and exception handling; and
- rigorous programming and software-development practices.

## Repository Layout

```text
.
├── README.md
├── .gitignore
├── assignments/
│   ├── README.md
│   └── assignment-01.md
├── Lesson 01/
│   ├── README.md
│   ├── 01-functions-basics.cpp
│   ├── 02-function-prototypes.cpp
│   ├── ...
│   └── 17-function-pointers-optional.cpp
├── Lesson 02/
│   ├── README.md
│   ├── 01_function_template.cpp
│   ├── 02_vector_basics.cpp
│   ├── ...
│   └── 12_student_scores.cpp
├── Lesson 03/
│   ├── README.md
│   ├── 01_string_basics.cpp
│   ├── 02_string_input.cpp
│   ├── ...
│   └── 14_text_analyzer.cpp
├── Lesson 04/
│   ├── README.md
│   ├── 01_first_class.cpp
│   ├── 02_object_state.cpp
│   ├── ...
│   ├── 08_bank_account.cpp
│   └── 09_copy_constructor.cpp
├── Lesson 05/
│   ├── README.md
│   ├── 01_standard_streams.cpp
│   ├── ...
│   ├── 07_unformatted_io.cpp
│   ├── 07a_leftover_input.cpp
│   ├── 07b_input_method_comparison.cpp
│   ├── 08_stream_error_recovery.cpp
│   └── 09_student_registration.cpp
├── Lesson 06/
│   ├── README.md
│   ├── 01_istringstream_basics.cpp
│   ├── ...
│   ├── 06_student_record.cpp
│   └── 07_delimited_student_record.cpp
├── Lesson 07/
│   ├── README.md
│   ├── 01_write_clients.cpp
│   ├── ...
│   └── 06_optional_stream_positions.cpp
├── Lesson 08/
│   ├── README.md
│   ├── 01_separate_interface/
│   ├── 04_dynamic_array/
│   ├── ...
│   └── 11_singleton.cpp
└── Lesson 09/
    ├── README.md
    ├── 01_unary_negation.cpp
    ├── ...
    └── 07_stream_operators.cpp
```

Lesson folders may contain:

- a lesson guide;
- focused `.cpp` examples;
- `.h` files when interfaces and implementations are separated;
- tracing, debugging, and modification tasks; and
- practice prompts or sample input data.

## Compile and Run

**Embarcadero Dev-C++** is the primary IDE used in class. **OnlineGDB** is the recommended browser-based alternative. Visual Studio Code or another environment may also be used if a working C++ compiler and debugger are configured.

Each example is a separate program with its own `main()` function. Compile one example at a time unless a lesson explicitly introduces a multi-file program.

## Git and GitHub Practice

Use version control to record meaningful stages of your work:

- commit source code and documentation, not compiled binaries or IDE build folders;
- make small commits with descriptive messages;
- review `git status` before committing; and
- keep `.h` and `.cpp` files organized when interfaces and implementations are separated.

Do not publish graded assignment solutions. If an assignment uses GitHub, follow the repository-privacy and submission instructions posted on Brightspace.

Assignment 1 uses a public course practice repository. Later graded programming assignments may require a private repository or a Brightspace file submission; follow the instructions for each assignment.

## Academic Use

These materials are provided for learning and review in CSCI 272. Unless explicitly permitted, repository examples must not be submitted as completed homework, project, quiz, or exam solutions.

Students are responsible for understanding and explaining all code they submit.

## Useful Links

- [Teaching page and current syllabi](https://avijitroy.com/teaching/)
- [Brightspace](https://brightspace.cuny.edu/)
- [Embarcadero Dev-C++](https://www.embarcadero.com/free-tools/dev-cpp)
- [OnlineGDB](https://www.onlinegdb.com/)
- [cppreference.com](https://en.cppreference.com/w/)

## About This Repository

This repository is independently maintained by Avijit Roy as a supplemental teaching resource. It may be updated throughout each term and is not an official publication of John Jay College or CUNY.

© Avijit Roy
