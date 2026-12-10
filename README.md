# Arbitrary Precision Calculator (APC)

## 1. Project Overview

The **Arbitrary Precision Calculator (APC)** is a C programming project developed to perform arithmetic operations on very large integers that may exceed the storage capacity of standard C data types such as `int`, `long`, and `long long`.

In normal C programming, integer variables have limited storage capacity. When numbers exceed these limits, overflow may occur, resulting in incorrect calculations.

To overcome this limitation, the Arbitrary Precision Calculator performs calculations using a digit-based representation and arithmetic operations implemented in C.

The project accepts two large numbers and an arithmetic operator through Command Line Arguments (CLA) and displays the calculated result.

## 2. Project Objectives

- To understand and implement arithmetic operations in C.
- To perform calculations involving very large integers.
- To overcome the limitations of standard integer data types.
- To understand command-line argument handling.
- To improve problem-solving and logical programming skills.
- To implement mathematical operations using C programming concepts.
- To gain practical experience in modular programming.

## 3. Features

The Arbitrary Precision Calculator supports the following arithmetic operations:

- **Addition (+):** Adds two large integer numbers.
- **Subtraction (-):** Subtracts one large integer from another.
- **Multiplication (x):** Multiplies two large integer numbers.
- **Division (/):** Divides one integer by another.

Additional input validation can be implemented to handle invalid operators, invalid numbers, and division by zero.

## 4. Technologies Used

| Technology | Purpose |
|---|---|
| C Programming | Implementation of arithmetic operations |
| GCC Compiler | Compilation of C source files |
| Linux / Ubuntu (WSL) | Development and execution environment |
| Git | Version control |
| GitHub | Source code hosting and project management |

## 5. Project Structure

```text
Arbitrary-Precision-Calculator/
│
├── main.c
├── apc.h
├── operations.c
└── README.md
```

### File Description

**main.c**
- Contains the main function.
- Accepts input through Command Line Arguments.
- Identifies the arithmetic operator.
- Calls the corresponding arithmetic operation.

**apc.h**
- Contains header declarations.
- Includes required library files and function prototypes.
- Provides shared declarations for the project.

**operations.c**
- Contains the implementation of arithmetic operations.
- Performs calculations based on the selected operator.

**README.md**
- Provides project documentation, features, execution instructions, and examples.

## 6. Working Principle

The calculator accepts three command-line inputs:

1. First operand.
2. Arithmetic operator.
3. Second operand.

The program identifies the operator and performs the corresponding arithmetic operation.

The calculated result is displayed in the terminal.

### Input Format

```bash
./apc number1 operator number2
```

### Example

```bash
./apc 12345 + 67890
```

Output:

```text
Result: 80235
```

## 7. Compilation Instructions

### Step 1: Open the project directory

```bash
cd Arbitrary-Precision-Calculator
```

### Step 2: Compile the source files

```bash
gcc *.c -o apc
```

This command compiles all C source files and generates an executable named `apc`.

### Step 3: Execute the program

Use the following command format:

```bash
./apc number1 operator number2
```

## 8. Sample Execution and Output

### Addition

Input:

```bash
./apc 12345 + 67890
```

Output:

```text
Result: 80235
```

### Subtraction

Input:

```bash
./apc 98765 - 12345
```

Output:

```text
Result: 86420
```

### Multiplication

Input:

```bash
./apc 12345 x 678
```

Output:

```text
Result: 8369910
```

### Division

Input:

```bash
./apc 10000 / 25
```

Expected output:

```text
Result: 400
```

*Note: The division example should be verified against the actual implementation before final submission.*

## 9. Advantages

- Supports calculations involving large integer values.
- Reduces dependence on standard integer data type limits.
- Demonstrates practical implementation of mathematical operations.
- Improves understanding of C programming.
- Provides experience in command-line argument processing.
- Encourages modular and structured programming.

## 10. Applications

- Large integer arithmetic.
- Mathematical computation systems.
- Educational programming applications.
- Understanding arithmetic algorithms.
- Applications requiring calculations beyond standard integer limits.

## 11. Future Enhancements

- Support for negative numbers.
- Support for floating-point calculations.
- Improved input validation and error handling.
- Optimization of arithmetic algorithms.
- Addition of a graphical user interface.
- Support for additional mathematical operations.

## 12. Learning Outcomes

Through this project, I gained practical experience in:

- C programming and modular programming.
- Command Line Argument handling.
- Arithmetic logic implementation.
- Working with large integer values.
- Compiling and debugging C programs using GCC.
- Using Linux terminal commands.
- Managing source code using Git and GitHub.

## 13. Author

**Pompana Gouda K**

Electronics and Communication Engineering Graduate

GitHub: [PompanaGoudak](https://github.com/PompanaGoudak)

## 14. Repository

GitHub Repository:

[Arbitrary Precision Calculator](https://github.com/PompanaGoudak/Arbitrary-Precision-Calculator)

---

**Thank you for visiting my project!**
