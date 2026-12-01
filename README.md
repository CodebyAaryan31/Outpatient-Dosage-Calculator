# Outpatient Prescription Dosage Calculator

A console-based C++ project that simulates an outpatient prescription dosage calculation system. It demonstrates object-oriented programming, function overloading, structures, constant members, exception handling, and formatted input/output.

## Project Overview

The application calculates a simulated medicine dosage using different calculation methods and generates a formatted prescription sheet containing patient and medicine details.

## Features

- Medicine information stored using a structure.
- Constant maximum daily dose.
- Patient class to store patient information.
- Three overloaded dosage calculation functions:
  - Weight-based calculation
  - Weight and age-based calculation
  - Weight, age, and kidney-function factor calculation
- Exception handling to reject calculations exceeding the maximum dose.
- Calculation of total medicine quantity.
- Formatted prescription output.
- Interactive mode.
- Demonstration mode with sample test cases.

## Concepts Used

- Structures
- Classes and Objects
- Function Overloading
- Constant Data Members
- Exception Handling
- Header Files
- C++ Libraries
- Input/Output Formatting

## Project Structure

```text
Outpatient-Dosage-Calculator/
│
├── main.cpp
├── medicine.h
├── patient.h
├── dose_calculator.h
├── dose_calculator.cpp
├── dose_exception.h
├── README.md
└── .gitignore
```

## Requirements

- C++ compiler (GCC/G++)
- VS Code or another C++ IDE
- C++17-compatible compiler

## Compilation

```bash
g++ main.cpp dose_calculator.cpp -o dosage_calculator
```

## Run

Windows:

```bash
.\dosage_calculator.exe
```

Linux/macOS:

```bash
./dosage_calculator
```

## Demonstration Test Cases

1. Weight-based dosage calculation.
2. Weight and age-based dosage calculation.
3. Maximum-dose validation that rejects an excessive calculated dose.

## Disclaimer

This project is created for educational purposes only. The dosage formulas and values are hypothetical and must not be used for real medical treatment or clinical decisions.
```

---

## Final Stage 2: Push to GitHub

Run these commands in the VS Code terminal:

```bash
git status
git add main.cpp medicine.h patient.h dose_calculator.h dose_calculator.cpp dose_exception.h README.md
git commit -m "Finalize outpatient dosage calculator project"
git push
```

If Git says there are no changes to commit, that's okay.

---

## Your project is now complete 🎓

Your project fulfills your assignment's main requirements:

- **Function Overloading** — 3 versions of `calculateDose()`
- **Constant Members** — `maximumDailyDose`
- **Structures** — `Medicine`
- **Classes** — `Patient` and `DoseCalculator`
- **Exception Handling** — `DoseException`
- **Libraries & I/O Formatting** — formatted prescription output
- **Console Application** — interactive menu and demonstration

Next, the most useful thing is preparing you for your **project presentation and viva**, so you can explain every file, function, and line of code confidently rather than just showing that it runs.