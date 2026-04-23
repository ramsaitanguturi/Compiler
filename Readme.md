# 🧠 C Compiler Project

A simple **C-like language compiler** built to demonstrate core compiler design concepts including lexical analysis, parsing, and intermediate code generation.

---

## 🚀 Overview

This project implements the fundamental phases of a compiler:

1. **Lexical Analysis (Lexer)** – Converts source code into tokens
2. **Syntax Analysis (Parser)** – Validates structure using grammar rules
3. **Intermediate Representation (IR)** – Generates structured output (e.g., three-address code)

The goal is to understand how high-level code gets transformed into lower-level representations.

---

## ⚙️ Features

* Tokenization of input source code
* Syntax validation based on grammar rules
* Intermediate code generation (e.g., TAC)
* Error detection for invalid syntax
* Modular design (separate phases)

---

## 🏗️ Compiler Architecture

```
Source Code
     ↓
[ Lexer ]
     ↓
Tokens
     ↓
[ Parser ]
     ↓
Syntax Tree / Validation
     ↓
[ Intermediate Code Generator ]
     ↓
Three Address Code (TAC)
```

---

## 📥 Example

### Input

```c
a = b + c;
```

### Output (Intermediate Code)

```
t1 = b + c
a = t1
```

---

## 🛠️ Tech Stack

* Language: C / Python (update based on your implementation)
* Concepts:

  * Finite Automata (Lexing)
  * Context-Free Grammars (Parsing)
  * Syntax Trees
  * Intermediate Code Generation

---

## ▶️ How to Run

### 1. Clone the repository

```bash
git clone https://github.com/ramsaitanguturi/Compiler.git
cd Compiler
```

### 2. Run the compiler

```bash
# Example (update based on your setup)
python main.py
```

### 3. Provide input

* Modify input file OR
* Enter code directly (if supported)

---

## 📂 Project Structure

```
Compiler/
│── lexer/              # Tokenization logic
│── parser/             # Syntax analysis
│── intermediate/       # IR / TAC generation
│── main.py             # Entry point
│── test_cases/         # Sample inputs
```

---

## ❗ Error Handling

The compiler detects:

* Invalid tokens
* Syntax errors
* Unexpected input patterns

Example:

```
Error: Unexpected token '+' at line 1
```

---

## 📌 Future Improvements

* Abstract Syntax Tree (AST) visualization
* Code optimization phase
* Target code generation (assembly)
* Support for more complex expressions
* Better error recovery

---

## 🎯 Learning Outcomes

* Understanding how compilers work internally
* Hands-on implementation of compiler phases
* Bridging theory (automata, grammars) with practice

---

## 📜 License

This project is open-source and available under the MIT License.

---

## ⭐ Acknowledgment

Inspired by compiler design concepts from standard textbooks and academic courses.
