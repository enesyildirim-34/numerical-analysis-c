# numerical-analysis-c
# Numerical Analysis Suite & Math Expression Parser (C)

A menu-driven command-line application written in C featuring a custom recursive-descent mathematical expression parser and implementations of 10 fundamental numerical analysis methods.

## Features
- **Custom Math Expression Parser:** Evaluates user-entered functions of `x` supporting parentheses, operator precedence, exponents (`^`), constants (`pi`, `e`), trigonometric/inverse-trigonometric functions (`sin`, `cos`, `tan`, `cot`, `arcsin`, `arccos`, `arctan`, `arccot`), and logarithms (`log`, `ln`).
- **Root-Finding Methods:** Bisection, Regula-Falsi, Newton-Raphson.
- **Linear Algebra & Systems:** $N \times N$ Matrix Inversion (via recursive determinant & cofactor expansion), Gaussian Elimination (with partial pivoting), Gauss-Seidel Iterative Method.
- **Calculus & Interpolation:** Numerical Differentiation (Forward, Backward, Central differences), Trapezoidal Rule, Simpson's 1/3 & 3/8 Rules, Gregory-Newton Forward Interpolation.

## Build & Run
```bash
gcc numerical_analysis.c -o numerical_analysis -lm
./numerical_analysis
