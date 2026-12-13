# CodeAlpha C++ Project: CGPA Calculator

## Project overview
A console-based C++ application that calculates the GPA for each semester and the cumulative CGPA across multiple semesters. It uses course grade points and credit hours, and displays a course-wise academic report.

## Features
- Accepts one or more semesters (up to 12).
- Accepts multiple courses in each semester.
- Records each course name, grade point, and credit hours.
- Calculates semester GPA using credit-weighted grade points.
- Calculates cumulative CGPA across all entered semesters.
- Displays course-wise details and a final summary.
- Validates numeric input and rejects invalid grade points or credit values.

## Formula
For each course:

`Weighted Grade Points = Grade Point × Credit Hours`

For each semester:

`GPA = Sum of Weighted Grade Points / Sum of Credit Hours`

Across all semesters:

`CGPA = Total Weighted Grade Points Across Semesters / Total Credits Across Semesters`

This is a credit-weighted calculation. It assumes a 10-point grading scale; follow your institution's official grading and CGPA rules if they differ.

## Requirements
- A C++ compiler supporting C++11 or later.
- Examples: GCC, Clang, or MSVC.

## Compile and run

### GCC / MinGW
```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o cgpa_calculator
./cgpa_calculator
```

On Windows Command Prompt:
```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o cgpa_calculator.exe
cgpa_calculator.exe
```

## Example
If a semester has:
- Mathematics: grade 9, credits 4
- Programming: grade 8, credits 3
- Physics: grade 10, credits 2

Then:
- Total weighted points = (9×4) + (8×3) + (10×2) = 82
- Total credits = 9
- GPA = 82 / 9 = 9.11

## Project structure
```text
CodeAlpha_CGPA_Calculator/
├── main.cpp
└── README.md
```

## Limitations
- The program uses a 10-point grade scale.
- Results are calculated for the semesters entered during the current run; data is not saved after the program closes.
- Institutional rules may include additional conditions such as excluded courses, grade conversion, or rounding policies. Those rules should be applied if required by the institution.
