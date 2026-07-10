<div align="center">

# 🔧 Mini C Compiler (Transpiler)

![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Lex](https://img.shields.io/badge/Lex-Flex-orange?style=for-the-badge)
![Yacc](https://img.shields.io/badge/Yacc-Bison-red?style=for-the-badge)

**A simple educational compiler built from scratch using Lex & Yacc**

[Features](#-features) • [Installation](#-installation) • [Usage](#-usage) • [Examples](#-examples) • [Architecture](#-architecture)

</div>

---

## 📋 Overview

A **basic C compiler** that translates a simplified C subset into target C source code (`output.c`), which is then compiled using GCC. Built to understand compiler design principles.

```
Simple C  →  Three-Address Code  →  C Source Transpilation (output.c)  →  Executable
```

---

## ✨ Features

- ✅ Arithmetic & Comparisons: `+`, `-`, `*`, `/`, `%`, `<`, `>`, `<=`, `>=`, `==`, `!=`
- ✅ Variables: Multi-character variables and identifiers supported
- ✅ Explicit type declarations: `int`, `float`, `char`
- ✅ Logical operators: `&&`, `||`, `!` and unary minus `-`
- ✅ Standalone function calls (e.g. `foo();`)
- ✅ I/O: `read` (input), `display` (output)
- ✅ Control: `while` loops, `if-else` branches
- ✅ Functions: Declarations and call expressions with parameters
- ✅ AST static type checker (warnings on mismatch)
- ✅ IR optimizer: Constant Propagation, Constant Folding, and Dead Code Elimination
- ✅ TAC intermediate code linked list
- ✅ C target code generation

---

## 🚀 Quick Start

```bash
# Clone the repository
git clone https://github.com/ramsaitanguturi/Compiler.git
cd Compiler

# Build using Bison, Flex, and GCC
bison -d parser.y
flex lexer.l
gcc lex.yy.c parser.tab.c ast.c ir.c symbol.c -o compiler

# Run tests
./run_tests.sh
```

---

## 🧪 Testing Framework

The compiler features an automated regression testing framework in Python (`run_tests.py`) that executes correctness checks for both valid programs (positive tests) and error diagnostics (negative tests).

### Running Tests

You can run the test runner script directly:
```bash
# Run tests using the existing compiler binary
python run_tests.py

# Rebuild the compiler and run the test suite
python run_tests.py --build
```

Alternatively, you can use the wrapper shell script:
```bash
./run_tests.sh
```

### Adding New Test Cases

Every test case resides in the `testcases/` directory and is defined by:
1. **Source Program (`test_name.txt`)**: The compiler input source code.
2. **Companion Specification (`test_name.json`)** (Optional): A JSON file specifying the test conditions. If omitted, the test expects a successful compilation and execution with default inputs.

#### Configuration Schema (`test_name.json`):
- `"input"` *(string)*: Standard input passed to the transpiled program when executing (defaults to `"5\n"`).
- `"expected_compiler_exit_code"` *(int)*: Expected exit code of the compiler binary (defaults to `0`). Set to a non-zero code (e.g. `1`) to assert compiler failures.
- `"expected_compiler_output"` *(string)*: Substring that must appear in the compiler's output (stdout/stderr) for negative tests (e.g., `"Semantic Error:"` or `"Syntax error:"`).
- `"expected_program_exit_code"` *(int)*: Expected exit code of the transpiled program when executing (defaults to `0`).
- `"expected_program_output"` *(string)*: The exact standard output (stdout) expected from the transpiled program. If null, output validation is skipped.

---

## 💡 Examples

### Factorial

```c
func fact(n) {
    if (n <= 1) {
        give 1;
    }
    give n * fact(n - 1);
}

result = fact(5);
display result;
```

---

## 🏗️ Architecture

```
Source → Lexer → Parser → Type Checker → TAC → IR Optimizer → Target C → GCC Compiler → Executable
         (Flex)  (Bison)     (AST)      (IR)      (DCE/Folding) (generate_c)
```

---

## ⚠️ Limitations

**Not Supported:**
- Arrays, pointers

**Supported:**
- Variables: Multi-character identifiers
- Operators: `+`, `-`, `*`, `/`, `%`, comparisons (`<`, `>`, `<=`, `>=`, `==`, `!=`)
- Control: `while`, `if-else`
- I/O: `read`, `display`
- Functions with recursive support and multiple parameters

---

## 👨‍💻 Author

**T Ram Sai** | [GitHub](https://github.com/ramsaitanguturi) | [LinkedIn](https://www.linkedin.com/in/ram-sai-tanguturi-404954333/)

---

<div align="center">

⭐ **Star this repo if you found it helpful!**

Made with ❤️ and ☕

</div>
