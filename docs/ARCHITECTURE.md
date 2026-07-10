# Mini C Compiler Architecture

This document describes the compiler pipeline, components, and data structures. It details how source code in the "Mini C" dialect is compiled into a target executable.

---

## 1. High-Level Architecture Diagram

The compiler is organized as a pipeline where each phase transforms the program representation. The following diagram illustrates this flow:

```mermaid
graph TD
    A[Source File .txt] -->|Text Stream| B(Lexer: Flex lexer.l)
    B -->|Tokens: ID, NUM, ASSIGN, etc.| C(Parser: Bison parser.y)
    C -->|Semantic Lookup| D[(Global Symbol Table)]
    C -->|Constructs| E[AST Nodes ast.h/c]
    E -->|AST Tree Root| E1(AST Type Checker parser.y)
    E1 -->|Checked AST| F(IR Generator ir.c)
    F -->|Emits TAC Linked List| G[(IR Linked List)]
    G -->|IR Optimizer optimize_ir| G1[(Optimized IR Linked List)]
    G1 -->|Transpilation| H(C Transpiler generate_c)
    H -->|C Source Code| I[output.c]
    I -->|GCC Compiler| J[Target Machine Executable]
    
    style A fill:#f9f,stroke:#333,stroke-width:2px
    style D fill:#bbf,stroke:#333,stroke-width:2px
    style G fill:#bbf,stroke:#333,stroke-width:2px
    style G1 fill:#bbf,stroke:#333,stroke-width:2px
    style J fill:#bfb,stroke:#333,stroke-width:2px
```

---

## 2. Compilation Stages: Step-by-Step

### Stage 1: Lexical Analysis (`lexer.l`)
- **Input**: Source file character stream.
- **Processing**: The Flex-generated lexer matches regular expressions to produce tokens. It maps keywords (like `display`, `read`, `give`, `func`) to their respective tokens, tracks line numbers using `%option yylineno`, and handles string/numeric literals.
- **Output**: Stream of tokens with semantic values stored in `yylval`.

### Stage 2: Syntactic Analysis & AST Construction (`parser.y` & `ast.c`)
- **Input**: Token stream from the lexer.
- **Processing**: The Bison LALR(1) parser parses the grammar rules and constructs the Abstract Syntax Tree (AST).
  - Leaf nodes represent numbers (`AST_NUM`), variables (`AST_VAR`), and strings (`AST_STRING`).
  - Operators, assignments, control flow, functions, and sequences are internal nodes (e.g., `AST_ADD`, `AST_ASSIGN`, `AST_IF`, `AST_FUNC`, `AST_SEQ`).
- **Output**: A global root AST node pointer named `root`.

### Stage 3: Semantic Checking & Static Type Checking (`symbol.c`, `parser.y`)
- **Input**: AST and identifiers.
- **Processing**:
  - Variable declarations are registered in the global symbol table `symtab`.
  - Type checking is performed by traversing the AST recursively (`semantic_type_check`), matching and validating types (e.g., checking assignments and function parameter counts/types).
- **Output**: Type-validated AST and populated symbol table.

### Stage 4: Intermediate Representation (IR) Generation (`ir.c`)
- **Input**: Validated AST root.
- **Processing**:
  - Traverses the AST and emits a linear sequence of Three-Address Code (TAC) instructions (e.g. `IR_ADD`, `IR_ASSIGN`, `IR_IF_FALSE`, `IR_GOTO`, `IR_LABEL`, `IR_PARAM`, `IR_CALL`).
  - Allocates temporary variables (`_t0`, `_t1`, etc.) for intermediate results.
- **Output**: A linked list of `IR` instruction structs.

### Stage 4b: IR Optimization (`ir.c` - `optimize_ir()`)
- **Input**: TAC instruction list.
- **Processing**:
  - **Constant Propagation**: Propagates constant values of temporary variables.
  - **Constant Folding**: Computes constant subexpressions (e.g., `2 + 3` becomes `5`) at compile-time.
  - **Dead Code Elimination (DCE)**: Removes assignments to temporary variables whose results are never read.
- **Output**: Optimized TAC linked list.

### Stage 5: C Transpilation (`ir.c` - `generate_c()`)
- **Input**: Optimized TAC list.
- **Processing**:
  - Writes C boilerplate (`#include <stdio.h>`).
  - Declares functions with parameters and main function.
  - Declares all local variables and active compiler temporaries.
  - Translates TAC nodes into equivalent C statements (e.g., `PRINT x` becomes `printf("%d\n", x)`).
- **Output**: A target C file named `output.c`.

### Stage 6: Machine Compilation (`run_tests.py`)
- **Input**: `output.c`
- **Processing**: Compiles `output.c` to a native binary using `gcc`.
- **Output**: Final executable binary.

---

## 3. Core Data Structures

### 1. Abstract Syntax Tree (AST)
Defined in [ast.h](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/ast.h):
```c
typedef struct AST {
    NodeType type;        // Node type (AST_NUM, AST_VAR, AST_ADD, etc.)
    struct AST *left;     // Left child (e.g., LHS of expression)
    struct AST *right;    // Right child (e.g., RHS of expression)
    struct AST *third;    // Third child (e.g., else branch of if statement)
    int value;            // Integer value for AST_NUM
    double fvalue;        // Floating-point value for AST_FLOAT_NUM
    char *name;           // Variable/Function name
    char *str;            // String literal value
    int lineno;           // Source line number for diagnostics
} AST;
```

### 2. Symbol Table
Defined in [symbol.h](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/symbol.h):
```c
typedef struct {
    char name[128];       // Symbol identifier name
    SymbolType type;      // SYM_VAR, SYM_FUNC, SYM_PARAM
    char scope_name[128]; // Scope ("" for global, or function name)
    DataType data_type;   // TYPE_INT, TYPE_FLOAT, TYPE_CHAR
} Symbol;
```
Stored as a dynamically resizing global array `symtab` with size `symcount` and capacity `symcap`.

### 3. Intermediate Representation (IR)
Defined in [ir.c](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/ir.c):
```c
typedef struct IR {
    IROp op;              // IR opcode (IR_ADD, IR_ASSIGN, IR_CALL, etc.)
    char result[128];     // Destination variable name
    char arg1[128];       // First operand / source string / function name
    char arg2[128];       // Second operand / label name
    struct IR *next;      // Link to next TAC instruction
} IR;
```
Managed globally via `ir_head` and `ir_tail`.
