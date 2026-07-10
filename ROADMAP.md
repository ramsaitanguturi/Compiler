# Mini C Compiler Modernization Roadmap

This document outlines the professional modernization roadmap for the Mini C Compiler codebase. The tasks are structured into milestones, with the first four completed in previous iterations and the subsequent ones targeted at resolving newly discovered correctness, security, and feature compliance issues.

---

## Milestone 1: Security & Correctness Bug Fixes (High Priority) - [x] COMPLETED
*Implemented stack-based/depth-tracked scoping, fixed relational operator precedence, parameter parsing, and initial call argument accumulation.*

---

## Milestone 2: Diagnostics, Modern Testing, & Memory Safety (Medium-High Priority) - [x] COMPLETED
*Added %option yylineno, yyerror diagnostics, yyparse return checking, free_ast/free_ir recursive destructors, and output-correctness Python test runner.*

---

## Milestone 3: IR Refactoring & Code Quality (Medium Priority) - [x] COMPLETED
*Introduced IROp enums instead of string opcodes, dynamically resizing symbol tables, and cleaned up unused variable scraping.*

---

## Milestone 4: Language Extensions & Optimizations (Low Priority) - [x] COMPLETED
*Added logical operators (&&, ||, !), unary minus, standalone function calls, type warnings, and constant folding.*

---

## Milestone 5: Correctness and Robustness of Code Generation (High Priority) - [x] COMPLETED

### Objective
Fix the nested function call argument bug and extract duplicate call-argument printing logic in the C transpiler.

### Why Needed
Nested calls (e.g., `foo(1, bar(3))`) currently generate incorrect code (e.g., `t0 = bar(1, 3);` and `t1 = foo(t0);`) due to the flat scanning of the global IR list from `ir_head` for parameters. This leads to invalid C outputs and compiler errors.

### Affected Files
- [ir.c](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/ir.c)

### Dependencies
Milestones 1-4.

### Estimated Difficulty
**Medium**
Requires structuring how arguments are associated with calls (e.g., tracking current active parameters using a stack or count, or adjusting parameter scanning boundaries).

### Risks
Risk of breaking sequential function calls or nested calls that return void.

### Expected Outcome
- Target C code correctly represents nested function calls (e.g., `t0 = bar(3);` and `t1 = foo(1, t0);`).
- Extracted helper function for call-argument generation removes duplicate code.

### Required Tests
- **Nested Calls Test**: Programs with multiple nested function calls (e.g., `foo(bar(baz(1)), 2)`).

### Documentation Updates
Update comments in `ir.c` detailing function call transpilation.

---

## Milestone 6: Resolve Variable Name Collisions with Compiler Temporaries (High Priority) - [x] COMPLETED

### Objective
Prefix compiler-generated temporaries with a special prefix (like `_t`) to prevent collisions with user-defined variables (like `t0`), and restrict optimizer to only run on compiler-generated temporaries.

### Why Needed
A user declaring variables starting with `t` followed by digits experiences semantic breakage since the compiler treats them as compiler-generated and performs incorrect constant propagation and DCE on them.

### Affected Files
- [ir.c](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/ir.c)

### Dependencies
Milestone 5.

### Estimated Difficulty
**Low**
Requires modifying `new_temp` to output names like `_t0`, `_t1`, and updating `is_temp_var` to match `_t` followed by digits.

### Risks
Very low risk.

### Expected Outcome
- Users can declare and use variables starting with `t` (e.g., `int t0; t0 = 5;`) without them being stripped by dead code elimination.

### Required Tests
- **Namespace Collision Test**: Test case declaring user variables `t0`, `t1`, etc. that undergo updates in loops/conditionals.

### Documentation Updates
None.

---

## Milestone 7: Enable Floating-Point Literals and Propagate Temp Types (Medium Priority) - [x] COMPLETED

### Objective
Add float literal support (e.g., matching `[0-9]+\.[0-9]+`) in the lexer and parser. Propagate the type of expressions to temporary variables (so a temp for float addition is typed `float` rather than hardcoded `int`).

### Why Needed
Currently, the compiler has a `float` type but cannot parse float literals, and all float expression evaluations truncate precision because their temporary variables are declared as `int`.

### Affected Files
- [lexer.l](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/lexer.l)
- [parser.y](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/parser.y)
- [ir.c](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/ir.c)
- [ast.h](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/ast.h)
- [ast.c](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/ast.c)

### Dependencies
Milestone 6.

### Estimated Difficulty
**High**
Requires updating `yylval` union in parser to handle float types (or using string-based token representation), implementing float arithmetic type propagation, and updating `new_temp` to register matching types.

### Risks
Could introduce parser conflicts or float-to-int conversion warnings in the transpiled C code.

### Expected Outcome
- Floating-point literals are parsed correctly.
- Floating-point expressions evaluate with full precision and generate C variables declared as `float` for temporaries.

### Required Tests
- **Float Precision Test**: A program performing floating-point division and addition (e.g., `float x; x = 5.5 / 2.0;`).

### Documentation Updates
Update `Readme.md` to list float literal support.

---

## Milestone 8: Diagnostics, Semantic Enhancements, & Memory Safety on Error Exit (Medium Priority) - [x] COMPLETED

### Objective
- Add line numbers to semantic warnings/errors.
- Check and fail on duplicate parameter names.
- Free memory (AST, IR, Symbol Table) in all error exits instead of calling `exit(1)` immediately.

### Why Needed
Good diagnostics help users locate errors. Memory leaks on failure make the compiler fragile. Duplicate parameters should be illegal.

### Affected Files
- [parser.y](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/parser.y)
- [symbol.c](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/symbol.c)
- [ast.c](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/ast.c)
- [ir.c](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/ir.c)

### Dependencies
Milestone 7.

### Estimated Difficulty
**Medium**
Requires structuring clean exit paths in Bison parser actions or using a clean cleanup handler before exiting on errors.

### Risks
Ensuring all paths clean up memory properly without double-freeing.

### Expected Outcome
- Clean diagnostics containing line numbers.
- No duplicate function parameters are allowed.
- Zero memory leaks under Valgrind even when compiling invalid code.

### Required Tests
- **Duplicate Parameter Test**: Invalid code with duplicate parameter names.
- **Valgrind Early Exit Test**: Running the compiler with invalid syntax/semantics under Valgrind.

### Documentation Updates
Update architecture documentation detailing compiler error diagnostics and memory lifecycle.
