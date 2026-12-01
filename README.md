# Outpatient Prescription Dosage Calculator

A console-based C++ project that simulates an outpatient prescription dosage calculation system. It demonstrates object-oriented programming, function overloading, structures, exception handling, input validation, and formatted output.

## Features

- Patient information management
- Medicine information storage
- Weight-based dosage calculation
- Weight and age-based dosage calculation
- Weight, age, and kidney-factor-based dosage calculation
- Maximum dosage validation
- Custom exception handling
- Prescription duration and quantity calculation
- Formatted prescription sheet
- Input validation

## Technologies Used

- C++
- Standard Template Library
- Object-Oriented Programming
- Exception Handling

## Concepts Demonstrated

- Classes and Objects
- Structures
- Constructors
- Encapsulation
- Function Overloading
- Constant Members
- Header Files
- Exception Handling
- Input Validation
- Stream Formatting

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

## How to Run

### Compile

```bash
g++ main.cpp dose_calculator.cpp -o dosage_calculator
```

### Execute

On Windows:

```powershell
.\dosage_calculator.exe
```

On Linux/macOS:

```bash
./dosage_calculator
```

## How It Works

The program collects patient details and allows the user to select one of three calculation methods:

1. Weight-based calculation
2. Weight and age-based calculation
3. Weight, age, and kidney-factor-based calculation

The program validates the calculated dose against the medicine's maximum daily dose.

If the dose exceeds the configured limit, a custom exception is thrown and the prescription is rejected.

If the calculation succeeds, the program generates a formatted prescription sheet containing patient information, medicine information, calculated dosage, treatment duration, and quantity.

## Disclaimer

This project is an educational programming simulation. Its dosage formulas, age factors, kidney factors, and example medicine limits are hypothetical and are not intended for actual medical use. Real medication dosing must be determined by qualified healthcare professionals.