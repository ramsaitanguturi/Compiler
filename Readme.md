# Mini C Compiler

A robust educational source-to-source compiler (transpiler) that translates a simplified dialect of C, called Mini C, into target C source code. The generated C code is subsequently compiled into a native machine executable using standard C compilers like GCC. The system is written in C, Lex, and Yacc, and features an integrated intermediate representation optimizer that performs constant folding, constant propagation, and dead code elimination.

---

## Features

The compiler implements a full compilation pipeline. Below is a detailed feature matrix verifying the implementation status and responsibilities of each component in the codebase:

| Compiler Phase / Feature | Support Status | Implementation details |
| :--- | :---: | :--- |
| **Lexical Analysis** | Supported | Implemented using Flex in `lexer.l`. Tokenizes identifiers, numeric constants, string literals, operators, and reserved keywords. |
| **Parsing** | Supported | Implemented using Bison in `parser.y`. Formulates the syntactic grammar of Mini C, manages operator precedence, and resolves the dangling-else ambiguity. |
| **AST Generation** | Supported | Implemented in `ast.c` and `ast.h`. Dynamically builds an Abstract Syntax Tree of the program to represent syntactic constructs. |
| **Semantic Analysis** | Supported | Implemented in `parser.y`. Verifies variable declarations, parameter count/type matches, and scope resolution during AST traversal. |
| **Symbol Table** | Supported | Implemented in `symbol.c` and `symbol.h`. Manages a flat global symbol list with support for local scopes and global shadow fallbacks. |
| **Type Checking** | Supported | Implemented in `parser.y`. Inspects expression types and issues compiler diagnostics/warnings for implicit conversions or type mismatches. |
| **Three Address Code (IR)** | Supported | Implemented in `ir.c`. Traverses the AST to emit a linear linked list of Three Address Code (TAC) nodes. |
| **Constant Folding** | Supported | Implemented in `ir.c`. Evaluates constant expressions (such as `2 + 3 * 4` or relational/logical operations) at compile-time. |
| **Constant Propagation** | Supported | Implemented in `ir.c`. Replaces compiler-generated temporary variables with their evaluated constant values in subsequent nodes. |
| **Dead Code Elimination** | Supported | Implemented in `ir.c`. Analyzes temporary variable use counts and discards unused assignments and instructions. |
| **C Code Generation** | Supported | Implemented in `ir.c`. Translates the optimized TAC instructions into standard C statements emitted to `output.c`. |
| **Function Calls** | Supported | Functions are defined with the `func` keyword and invoked with positional argument lists, returning values via the `give` statement. |
| **Nested Function Calls** | Supported | Implemented in `ir.c` via the `reconstruct_call_args` helper. Reconstructs argument lists using backward-skip-counting. |
| **Recursion** | Supported | Supported through stack-based activation records in the transpiled output, allowing recursive functions like factorial or Fibonacci. |
| **Integer Support** | Supported | Supports integer literals (`NUM`), variable declarations using the `int` type, and standard integer arithmetic. |
| **Float Support** | Supported | Supports floating-point literals (`FLOAT_NUM`), variable declarations using `float`, and typed temporaries to maintain precision. |
| **If/Else** | Supported | Conditional branching with `if` and optional `else` blocks, resolved via conditional jump TAC nodes. |
| **While Loops** | Supported | Iterative loops using `while (cond) { body }`, structured using label and conditional jump TAC nodes. |
| **Unary Operators** | Supported | Supports logical negation (`!`) and unary minus (`-`) operators. |
| **Logical Operators** | Supported | Evaluates logical AND (`&&`) and logical OR (`||`) operators. |
| **Error Reporting** | Supported | Emits lexical errors, syntactic errors, and semantic errors containing precise line numbers via `yylineno`. |
| **Automated Testing** | Supported | Managed by `run_tests.py` to compile the compiler, transpile the test cases, compile target C code, and verify outputs. |

---

## Compiler Pipeline

The flowchart below describes the sequential stages involved in compiling a Mini C source program into a native executable:

```mermaid
graph TD
    A[Mini C Source Program .txt] -->|Character Stream| B(Lexical Analysis: Flex lexer.l)
    B -->|Tokens: ID, NUM, FLOAT_NUM, ASSIGN, etc.| C(Syntactic Analysis: Bison parser.y)
    C -->|Constructs AST Nodes| D(AST Generation: ast.c / ast.h)
    D -->|Semantic Type Checking| E(Semantic Analysis: parser.y / symbol.c)
    E -->|Populates/Queries Scopes| F[(Symbol Table: symbol.c / symbol.h)]
    E -->|Emits TAC Linked List| G(IR Generation: ir.c)
    G -->|Optimizes Temporaries| H(IR Optimizer: Constant Folding, Propagation, DCE)
    H -->|Generates Target C Source| I(C Code Generation: ir.c - generate_c)
    I -->|C Code File output.c| J(GCC Compiler)
    J -->|Compiles to Native Binary| K[Executable Program]

    style A fill:#f9f,stroke:#333,stroke-width:2px
    style F fill:#bbf,stroke:#333,stroke-width:2px
    style K fill:#bfb,stroke:#333,stroke-width:2px
```

---

## Project Structure

*   [lexer.l](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/lexer.l): Flex specification defining regular expressions for tokenizing Mini C source files.
*   [parser.y](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/parser.y): Bison specification mapping the language grammar, performing type checking, and containing the main compiler entry point.
*   [ast.h](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/ast.h) / [ast.c](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/ast.c): Definitions and memory management routines for Abstract Syntax Tree (AST) nodes.
*   [symbol.h](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/symbol.h) / [symbol.c](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/symbol.c): Scoped symbol table implementation supporting variables, parameters, and functions.
*   [ir.c](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/ir.c): Handles AST translation into Three Address Code, multi-pass IR optimizations, and transpilation to target C code (`output.c`).
*   [run_tests.py](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/run_tests.py): Automated regression test suite runner checking compile status, exit codes, and output correctness.
*   [run_tests.sh](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/run_tests.sh): Shell script helper to build the compiler and execute the test suite in one command.
*   [testcases/](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/testcases): Contains 39 regression test cases represented as program source files (`.txt`) and expectation specifications (`.json`).
*   [docs/](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/docs): Detailed documentation directory.
    *   [docs/ARCHITECTURE.md](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/docs/ARCHITECTURE.md): Technical breakdown of the compiler stages and data structures.
    *   [docs/AUDIT.md](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/docs/AUDIT.md): Structural analysis report detailing evaluations and limitations.
    *   [docs/ROADMAP.md](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/docs/ROADMAP.md): Milestones for recent and future modernization updates.
    *   [docs/CHANGELOG.md](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/docs/CHANGELOG.md): Historical log of feature additions and bug fixes.

---

## Language Grammar

The Mini C language supports a structured programming subset. Below is a summary of the grammar syntax and constructs:

### Variables & Data Types
Variables must be declared with their types before assignment, though assigning to an undeclared identifier implicitly declares it as `int` in the global scope.

| Type Keyword | Underlying Data Type | Usage Example |
| :--- | :--- | :--- |
| `int` | Integer | `int count;` |
| `float` | Floating-point | `float value;` |
| `char` | Character | `char letter;` |

### Operators & Precedence
Operators follow standard mathematical and logical precedence levels:

| Category | Operators | Description |
| :--- | :--- | :--- |
| Arithmetic | `+`, `-`, `*`, `/`, `%` | Addition, Subtraction, Multiplication, Division, Modulo |
| Relational | `<`, `>`, `<=`, `>=`, `==`, `!=` | Comparisons |
| Logical | `&&`, `||`, `!` | Logical AND, OR, NOT |
| Unary | `-`, `!` | Unary minus, Logical negation |
| Assignment | `=` | Variable update |

### Control Flow
Mini C supports branching and iteration:
*   **Conditionals**: Constructed using `if (cond) { body }` and optional `else` branches.
*   **Loops**: Iterated using `while (cond) { body }`.

### Functions & Recursion
Functions are globally scoped.
*   **Syntax**: `func function_name(param1, param2) { body }`
*   **Return**: Evaluated using the `give` statement (e.g. `give x + y;`).
*   **Recursion**: Supported by invoking the function name inside its own body (requires a defined base case).

### Input / Output
I/O is performed via built-in compiler primitives:
*   `read var;`: Pauses program execution to scan standard input and store the value in `var` (automatically formats to `%d` or `%f` depending on variable type).
*   `display expr;` / `display "string";`: Prints the expression or string literal to standard output, followed by a newline.

---

## Optimization Passes

The compiler features a multi-pass optimization engine operating on the intermediate representation. The optimizations only run on compiler-generated temporary variables (e.g. `_t0`, `_t1`) to avoid modifying user code.

### Constant Propagation
Replaces occurrences of temporary variables with constant numeric literals when their value is determined at compile-time.

### Constant Folding
Computes binary and unary operations involving numeric literals at compile-time, replacing the operation with the calculated literal.

### Dead Code Elimination
Analyzes the usage counts of all compiler temporaries and discards instructions that write to temporaries that are never read.

### Before/After Optimization Example

For the Mini C statement: `x = 2 + 3 * 4;`

**Generated Intermediate Representation (Unoptimized):**
```text
_t0 = 3
_t1 = 4
_t2 = _t0 * _t1
_t3 = 2
_t4 = _t3 + _t2
x = _t4
```

**Optimization Phase Step-by-Step:**
1.  **Propagation**: `_t0` and `_t1` are replaced with `3` and `4`: `_t2 = 3 * 4`. `_t3` is replaced with `2`: `_t4 = 2 + _t2`.
2.  **Folding**: `3 * 4` is folded into `12`, resulting in `_t2 = 12`.
3.  **Propagation & Folding**: `_t2` in `_t4 = 2 + _t2` is replaced with `12` and folded: `_t4 = 14`.
4.  **DCE**: Because all compiler temporaries (`_t0`, `_t1`, `_t2`, `_t3`, `_t4`) are write-only and their references are folded, their instructions are removed, leaving a direct assignment.

**Optimized Intermediate Representation:**
```text
x = 14
```

---

## Example Program

The following program calculates the 6th Fibonacci number recursively and displays the output.

### Mini C Source Program (`testcases/test30_recursion.txt`)
```c
func fib(n) {
    if (n <= 0) {
        give 0;
    }
    if (n == 1) {
        give 1;
    }
    give fib(n - 1) + fib(n - 2);
}

val = fib(6);
display val;
```

### Transpiled C Code (`output.c`)
```c
#include <stdio.h>

int fib(int n){
    int _t1;
    int _t4;
    int _t7;
    int _t8;
    int _t10;
    int _t11;
    int _t12;
    _t1 = n <= 0;
    if(!_t1) goto L0;
    return 0;
    goto L1;
L0:
L1:
    _t4 = n == 1;
    if(!_t4) goto L2;
    return 1;
    goto L3;
L2:
L3:
    _t7 = n - 1;
    _t8 = fib(_t7);
    _t10 = n - 2;
    _t11 = fib(_t10);
    _t12 = _t8 + _t11;
    return _t12;
}

int main(){
    int val;
    int _t14;

    _t14 = fib(6);
    val = _t14;
    printf("%d\n", val);

    return 0;
}
```

### Expected Output
```text
8
```

---

## Build Instructions

### Linux

Compile the compiler binaries using the system package manager and standard tools:

```bash
# 1. Install prerequisites (Debian/Ubuntu example)
sudo apt-get update
sudo apt-get install -y flex bison gcc build-essential

# 2. Generate parser and lexer source files
bison -d parser.y
flex lexer.l

# 3. Build compiler executable
gcc lex.yy.c parser.tab.c ast.c ir.c symbol.c -o compiler
```

### Windows (MSYS2)

For building on Windows systems, use the MSYS2 environment (with UCRT64 or MinGW64 toolchains):

```bash
# 1. Install required packages in MSYS2 shell
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-flex mingw-w64-ucrt-x86_64-bison

# 2. Generate files and compile
bison -d parser.y
flex lexer.l
gcc lex.yy.c parser.tab.c ast.c ir.c symbol.c -o compiler.exe
```

*Note: The test runner (`run_tests.py`) is configured to search for MSYS2 Flex/Bison binaries automatically at `C:\msys64\usr\bin\flex.exe` and `C:\msys64\usr\bin\bison.exe` if they are not added to the Windows PATH env.*

---

## Running Tests

The compiler includes an automated Python regression test script `run_tests.py`.

```bash
# Build the compiler first and run all regression tests
python run_tests.py --build

# Run all regression tests against the existing compiler executable
python run_tests.py
```

### How Golden Tests Work
1.  The test runner scans the `testcases/` folder for `.txt` source files.
2.  It locates the companion configuration `.json` file for expectations. If the `.json` file is absent, defaults are loaded.
3.  The compiler is run with the `.txt` file contents directed to standard input.
4.  For negative tests (which expect compiler errors), the runner verifies that the compiler exits with the correct status code (e.g. `1`) and containing the expected diagnostic output substring.
5.  For positive tests, the runner compiles the generated `output.c` to a temporary executable binary using `gcc`. It executes the binary, passes the configured standard input, and checks that both the exit code and output stdout match the expectations specified in the JSON config.

---

## Testing

The regression suite contains positive and negative test specifications to verify compile-time semantics and run-time behavior:

*   **Positive Tests** (36 tests): Verifies standard arithmetic, operational precedence, conditionals, nested while loops, recursive functions, nested function calls, namespace collision safety, float declarations, and float arithmetic operations.
*   **Negative Tests** (3 tests):
    *   **Syntax Errors**: `test32_syntax_error.txt` asserts that Bison parsing failures exit on code `1` and report syntax violations.
    *   **Semantic Errors**: `test31_semantic_error.txt` and `test38_duplicate_param.txt` assert that undeclared variables in expressions or duplicate parameter definitions in function signatures are rejected.
*   **Expected Output Verification**: Asserts strict comparison between the output generated by running the compiled transpilation target and the expected golden string.

**Total Test Cases in Suite**: 39 tests.

---

## Compiler Architecture

The Mini C compiler utilizes a classic multi-phase design. High-level execution flow is summarized below:

1.  **Front-end (Flex & Bison)**: Tokenizes the input file and parses the lexical tokens into an Abstract Syntax Tree (AST), checking grammar and structure.
2.  **Semantic Type Checker**: Traverses the AST, registers variables, parameters, and functions into the symbol table, and checks for data type compatibilities.
3.  **Middle-end (IR Generator & Optimizer)**: Flattens the AST into Three Address Code (TAC) nodes. Runs a multi-pass optimization loop to evaluate constant subexpressions and eliminate dead code.
4.  **Back-end (C Transpiler)**: Transpiles the optimized TAC nodes into target C code.

For details, diagrams, and memory specifications, refer to [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

---

## Documentation

*   [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md): Details on intermediate representation data structures, compiler design, and components.
*   [docs/AUDIT.md](docs/AUDIT.md): Detailed report of the compile stages, code quality scores, and design constraints.
*   [docs/ROADMAP.md](docs/ROADMAP.md): Outline of completed milestones and planned enhancements.
*   [docs/CHANGELOG.md](docs/CHANGELOG.md): Record of changes and bug fixes.

---

## Future Work

The following language features are not implemented and represent future design extensions:

| Proposed Feature | Component Changes Required | Implementation Details |
| :--- | :--- | :--- |
| **For Loops** | Lexer, Parser, AST, IR | Add `for` keyword, parse header structure, and compile into loop jump TAC. |
| **Arrays** | Lexer, Parser, AST, Symbol Table, IR | Add bracket operators, register array bounds, and handle index offsets in TAC. |
| **Pointers** | Lexer, Parser, AST, Symbol Table, IR | Add dereference `*` and address-of `&` operators, handle pointer type semantics. |
| **LLVM Backend** | Backend (Replaces C generator) | Replace `generate_c` emitter with an LLVM IR builder emitting LLVM assembly (`.ll`). |

---

## Learning Outcomes

This compiler serves as a study reference, demonstrating concrete implementations of the following compiler construction topics:

*   **Flex (Lexer Generator)**: Pattern matching, regex mapping, and parser token integration.
*   **Bison (Parser Generator)**: LALR(1) parsing, grammar formulation, and operator precedence resolution.
*   **Abstract Syntax Trees**: Formulating tree structures in C and executing recursive tree traversals.
*   **Symbol Tables**: Managing variables, function definitions, parameter offsets, and scope lookups.
*   **Type Systems**: Enforcing compile-time type matching and diagnostics.
*   **Three Address Code**: Flattening tree-structured logic into a linear instruction sequence.
*   **Compiler Optimization**: Multi-pass algorithms for data flow analysis, constant fold transformations, and dead code removal.
*   **Code Generation**: Transpiling intermediate instruction lists to standard C target files.

---

## Repository Statistics

*   **Source Files**: 7 compiler source files (`lexer.l`, `parser.y`, `ast.h`, `ast.c`, `symbol.h`, `symbol.c`, `ir.c`)
*   **Test Suite Scripts**: 2 testing files (`run_tests.py`, `run_tests.sh`)
*   **Approximate Lines of Code**: ~2,050 lines of C/Lex/Yacc compiler code and ~300 lines of Python/Bash scripts
*   **Compiler Stages**: 6 stages (Lexing, Parsing, Semantic Checking, IR Generation, Optimization, C Generation)
*   **Automated Regression Tests**: 39 test cases

---

## License

This repository does not contain an explicit license file and is public for open-source educational use.
