
# Student Expense Tracker

## Project Description
Student Expense Tracker is a beginner-friendly C++ application designed to help students manage their daily expenses.

It allows students to record expenses, view all records, calculate total spending, search expenses by category, and identify their highest expense.

## Features
- Add multiple expenses
- Display all expenses
- Calculate total expenses
- Search expenses by category
- Find the highest expense
- Save and load expenses using file handling
- Input validation

## Technologies Used
- Programming Language: C++
- Compiler: GCC / MinGW
- Editor: Visual Studio Code

## C++ Concepts Used
- Structures (struct)
- Vectors
- Functions
- Loops and conditional statements
- Switch-case
- File handling
- Input validation

## How to Compile

Open the terminal in the project folder and run:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o expense_tracker.exe
```

## How to Run

On Windows:

```bash
.\expense_tracker.exe
```

## Sample Test Data

| Item | Category | Amount |
|---|---|---:|
| Lunch | Food | 120 |
| Bus Pass | Travel | 50 |
| Notebook | Books | 80 |

Expected Total: Rs 250.00

## File Storage
The application automatically saves expense records in `expenses.txt` when the user selects Save and Exit.

## Author
Pratik Jamdhade

## Project Purpose
This project was developed to practise C++ programming concepts and build a useful application for students.
