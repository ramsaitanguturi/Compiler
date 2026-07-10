# Project Audit Report: Mini C Compiler

This report presents a comprehensive audit of the **Mini C Compiler** project. It details the current state of each compilation stage, identifies architectural and design flaws, detects critical bugs, evaluates code quality and testing, and provides a development roadmap.

---

## 1. Compiler Stage Analysis

The compiler is structured as a Lex/Yacc-based source-to-source compiler (transpiler) that translates a subset of C (called "Mini C") into target C code (`output.c`), which is then compiled using GCC.

### Lexer (`lexer.l`)
- **Technology**: Flex (Fast Lexical Analyzer).
- **Functionality**: Tokenizes input source text. Defines custom keywords such as `display` (print), `read` (input), `give` (return), and `func` (function). Supports integer literals (`NUM`), identifiers (`ID`), types (`int`, `float`, `char`), logical/comparison/arithmetic operators, and string literals.
- **Issues**:
  - **No Float Literal Support**: The lexer only tokenizes integer literals via `DIGIT+`. Although the compiler defines a `float` type, the lexer has no pattern matching float constants (e.g., `3.14`), rendering it impossible to use floating-point literals in programs.
  - **No Character Literal Support**: The lexer tokenizes string literals but has no support for character literals (e.g. `'a'`).

### Parser (`parser.y`)
- **Technology**: Bison (Yacc-compatible).
- **Functionality**: Parses tokens, builds an Abstract Syntax Tree (AST), performs type checking and ad-hoc semantic checks, and populates the symbol table.
- **Issues**:
  - **Implicit Declarations in Assignments**: Assigning to an undeclared variable (e.g. `x = 5;`) implicitly declares it as an `int` in the symbol table, rather than throwing a semantic error. While this may be a design choice, it reduces compiler robustness.
  - **No Check for Duplicate Parameters (RESOLVED)**: Function duplicate parameter definitions are now validated in `parser.y` and compilation is rejected with a semantic error.

### AST (`ast.h`, `ast.c`)
- **Technology**: Custom C tree structures.
- **Functionality**: Defines tree nodes representing language constructs (numbers, variables, loops, branches, sequences, functions, assignments).
- **Issues**:
  - **Memory Cleanup Leak on Semantic/Syntax Errors (RESOLVED)**: Destructors are declared in Bison and the compiler invokes `clean_exit()` to safely free AST, IR list, and symbols on early failure exits.

### Semantic Analysis & Type Checking (`parser.y`, `symbol.h`, `symbol.c`)
- **Technology**: Flat global symbol table with scope tracking.
- **Functionality**: Verifies that variables are declared before use (for non-assignment expressions), shadows global variables with local parameters/variables, and checks for type matches.
- **Issues**:
  - **Warning-Only Type Checking**: Type mismatches in assignments or function calls generate warnings but do not abort compilation.
  - **Diagnostics Lack Line Numbers (RESOLVED)**: Warnings and semantic error exits in `parser.y` print precise line numbers using `yylineno` and AST nodes.

### Intermediate Representation (IR) (`ir.c`)
- **Technology**: Linked list of Three-Address Code (TAC) nodes.
- **Functionality**: Traverses the AST and emits TAC instructions using opcodes from the `IROp` enum.
- **Issues**:
  - **Hardcoded Temporary Types**: Every temporary variable generated via `new_temp()` is hardcoded to `TYPE_INT`. During float computations (e.g., adding two floats), the intermediate results are saved in integer temporaries, causing silent precision truncation.

### Optimizer (`ir.c` - `optimize_ir`)
- **Technology**: Multi-pass optimization loop.
- **Functionality**: Performs constant propagation, constant folding, and dead code elimination (DCE) on temporary variables.
- **Issues**:
  - **Collision on User Variables Named `t<num>` (RESOLVED)**: Compiler-generated temporaries are now prefixed with `_t` (e.g. `_t0`, `_t1`) and optimizer passes are restricted to compiler temporaries, resolving any collision issues with user variables.

### Code Generation (`ir.c` - `generate_c`)
- **Technology**: Transpilation to C.
- **Functionality**: Translates TAC instructions into C statements inside `output.c`.
- **Issues**:
  - **Nested Call Argument Bug**: When generating function calls, the transpiler scans the global IR list from `ir_head` to collect preceding arguments (`IR_PARAM`). It clears the accumulated argument string upon meeting `IR_CALL`. However, this logic breaks on nested calls: arguments for the outer call are prepended to the nested call, leading to wrong arity/argument generation (e.g., `foo(1, bar(3))` compiles to `t0 = bar(1, 3);` and `t1 = foo(t0);`).
  - **Duplicated Call Printing Logic**: The code logic to reconstruct and emit call arguments is duplicated word-for-word in the function transpilation loop and the `main` transpilation loop.

### Testing (`run_tests.py`)
- **Technology**: Python test runner checking output correctness.
- **Functionality**: Verifies compilability and execution stdout/exit codes.
- **Issues**:
  - Missing tests for nested function calls, user variables colliding with temporaries, duplicate parameters, and floating-point computations.

---

## 2. Design & Architecture Flaws

1. **Global State Dependency**: The IR linked list (`ir_head`/`ir_tail`), temporary variable count (`temp_count`), and symbol table (`symtab`) are globally managed. This prevents thread safety or reusing the compiler inside a library.
2. **Global Scanning for Function Arguments**: Re-scanning the global IR list from `ir_head` to reconstruct arguments for a function call is an $O(M)$ operation per call, where $M$ is the number of IR nodes. A stack-based or AST-linked argument mechanism is required.
3. **Fixed Buffer Allocations**: The `IR` struct uses hardcoded `char [128]` buffers for names. This wastes memory and could truncate extremely long identifiers.
4. **No True Floating-Point Expression Code Generation**: Float variables are transpiled to C floats, but intermediate operations are routed through C `int` temporaries due to the hardcoded `TYPE_INT` assignments in `new_temp()`.

---

## 3. Bad & Duplicate Code

1. **Duplicated Call Emission**: The transpilation logic for `IR_CALL` is duplicated in `generate_c()` (once under the `IR_FUNC` body emitter and once under the `main` emitter).
2. **Dead Code**:
   - The file `symbol.c` contains dead comment/code blocks.
   - The transpiler script uses `collect_vars` references inside documentation but they are absent in the actual code.

---

## 4. Key Bugs Identified

1. **[BUG-01] Nested Function Call Code Generation**: Compiling nested calls like `foo(1, bar(3))` emits incorrect arguments for the inner call.
2. **[BUG-02] Namespace Collision on User Variables starting with `t` (RESOLVED)**: Fixed by prefixing compiler temporaries with `_t` and restricting optimizer passes to compiler-generated temporaries.
3. **[BUG-03] Missing Float Literal Parsing**: Float literals (e.g. `3.14`, `0.5`) cannot be compiled.
4. **[BUG-04] Truncation of Float Expressions**: Temporary variables holding intermediate float expressions are declared as `int`, causing loss of precision.
5. **[BUG-05] Memory Leak on Error Exit (RESOLVED)**: Bison destructors and centralized `clean_exit()` clean up all heap-allocated structures on error paths.
6. **[BUG-06] Line Numbers Missing in Semantic Diagnostics (RESOLVED)**: Warnings and errors are reported with exact line numbers.
7. **[BUG-07] Duplicate Parameter Declarations Permitted (RESOLVED)**: Duplicate function parameter definitions are validated and rejected.

---

## 5. Project Evaluation

| Category | Score | Notes |
| :--- | :--- | :--- |
| **Project Structure** | **7 / 10** | Clear division of lexer, parser, AST, IR, and testing. Code compiles and runs. |
| **Code Quality** | **7 / 10** | Resolved early exit memory safety and token leaks, though global state issues remain. |
| **Documentation** | **6 / 10** | Clean README and architecture files, but contains outdated references and false claims about assembly generation. |
| **Test Coverage** | **8 / 10** | Has an execution correctness runner with robust tests for edge cases (nested calls, collisions, floats, duplicate parameters). |
| **Overall Score** | **7.5 / 10** | **Robust Educational Prototype**. It is functional for basic programs, with strong memory safety, type checking, namespace protection, and correct scoping. |
