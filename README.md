# Recursion is Easy to Run but Hard to Trust

A C-based educational project that connects **recursive programming** with **mathematical induction** through recursive call tree visualization and automated proof generation.

## About the Project

Recursion is a fundamental concept in computer science, but understanding how recursive functions execute and why they produce correct results can be challenging for beginners.

This project aims to make recursion easier to understand by presenting two perspectives side by side: the actual execution of recursive function calls and the mathematical reasoning behind their correctness.

The program records each recursive function call, tracks its parent-child relationships, recursion depth, and returned value, and displays the execution as a recursive call tree. Alongside this, it generates a corresponding mathematical induction proof for the selected algorithm.

By connecting these two perspectives, students can better understand not only how recursion works but also why a recursive algorithm produces the expected result.

## What Does This Project Demonstrate?

The project demonstrates the relationship between recursive algorithms and mathematical induction.

It helps students understand:

- How recursive functions break a problem into smaller subproblems.
- How recursive calls are organized into a call tree.
- How function calls return values as recursion unwinds.
- How base cases stop recursive execution.
- How mathematical induction can be used to establish the correctness of recursive algorithms.

## Implemented Algorithms

The program currently supports four recursive algorithms:

1. **Factorial:** Calculates the factorial of a non-negative integer.
2. **Fibonacci:** Calculates the nth Fibonacci number using recursive calls.
3. **Sum of N Natural Numbers:** Calculates the sum of the first n natural numbers.
4. **Power Function:** Calculates an integer base raised to a non-negative integer exponent.

## How It Works

The program follows these steps:

1. The user selects an algorithm from the menu.
2. The program takes the required input.
3. The selected recursive function executes and records every function call.
4. Each call is stored with its arguments, parent call ID, recursion depth, and returned value.
5. The program generates a mathematical induction proof corresponding to the selected algorithm.
6. Finally, both the recursive call tree and induction proof are displayed side by side.

The output also includes the final result, total number of recursive calls, and maximum recursion depth.

## Technologies Used

- **Programming Language:** C
- **Standard Libraries:** `stdio.h`, `stdarg.h`
- **Concepts:** Recursion, Structures, Arrays, Function Calls, Mathematical Induction, Input Validation

## How to Run

### Requirements

- A C compiler (GCC recommended).
- A terminal or command-line interface.

### Compilation

```bash
gcc main.c -o recursion_visualizer
```

### Execution

**Windows:**
```bash
recursion_visualizer.exe
```

**Linux / macOS:**
```bash
./recursion_visualizer
```

## Learning Outcomes

This project provides a practical way for university students to explore the connection between programming and discrete mathematics.

Through this project, students can develop a better understanding of:

- Recursive function execution.
- Base cases and recursive cases.
- Call stack behavior and recursion depth.
- Recursive call relationships.
- Mathematical induction and algorithm correctness.

## Project Status

Completed University Project.

## Contributors

- Syed Tahsin Reza
- Md. Mominul Alam
- Nahidul Islam Anim
- Nafij Hossain Lubdhak

---

*Recursion is easy to run, but understanding and trusting its correctness requires more than just looking at the final output.*
