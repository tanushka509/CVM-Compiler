# CVM++ — Custom Bytecode Compiler & Virtual Machine

## Overview

CVM++ is a lightweight compiler and stack-based Virtual Machine built completely in C++. The project demonstrates how programming languages work internally by implementing the complete execution pipeline from scratch — from source code to bytecode execution.

Instead of directly executing code, CVM++:

```text
Source Code
    ↓
Lexer
    ↓
Tokens
    ↓
Parser
    ↓
AST
    ↓
Bytecode Compiler
    ↓
Bytecode Instructions
    ↓
Virtual Machine
    ↓
Program Output
```

---

# Key Features

* Custom scripting language
* Handwritten lexer
* Recursive-descent parser
* AST generation
* Custom bytecode compiler
* Stack-based Virtual Machine
* Variable handling
* Arithmetic expressions
* Operator precedence parsing
* AST visualization
* Bytecode visualization
* File-based `.cvm` execution

---

# Example Program

```text
let x = 5 + 2;
let y = x * 3;
print y;
```

---

# Execution Pipeline

## 1. Lexical Analysis

The lexer converts raw source code into tokens.

```text
let x = 5 + 2;
```

becomes:

```text
LET IDENTIFIER(x) EQUAL NUMBER(5) PLUS NUMBER(2)
```

---

## 2. Parsing & AST Generation

The parser converts tokens into an Abstract Syntax Tree.

```text
      (+)
     /   \
    5     2
```

AST Example:

```text
BinaryExpr(+)
  NumberExpr(5)
  NumberExpr(2)
```

---

## 3. Bytecode Compilation

The compiler converts AST nodes into bytecode instructions.

```text
PUSH 5
PUSH 2
ADD
STORE x
```

---

## 4. Virtual Machine Execution

The VM executes bytecode using a stack.

```text
PUSH 5   → [5]
PUSH 2   → [5,2]
ADD      → [7]
```

Final Output:

```text
21
```

---

# Project Structure

```text
CVM++
│
├── include/
│     ├── lexer.h
│     ├── parser.h
│     ├── ast.h
│     ├── compiler.h
│     ├── bytecode.h
│     └── vm.h
│
├── src/
│     ├── main.cpp
│     ├── lexer.cpp
│     ├── parser.cpp
│     ├── compiler.cpp
│     └── vm.cpp
│
├── tests/
├── program.cvm
└── README.md
```

---

# Core Modules

| Module   | Purpose                              |
| -------- | ------------------------------------ |
| Lexer    | Converts characters into tokens      |
| Parser   | Builds AST from tokens               |
| AST      | Structured representation of program |
| Compiler | Generates bytecode                   |
| VM       | Executes bytecode                    |

---

# Bytecode Instruction Set

```text
PUSH   → Push value onto stack
ADD    → Add top two stack values
SUB    → Subtract values
MUL    → Multiply values
DIV    → Divide values
STORE  → Store variable
LOAD   → Load variable
PRINT  → Print value
HALT   → Stop execution
```

---

# Sample AST

Program:

```text
let x = 5 + 2;
```

AST:

```text
LetStmt
  Variable: x
  BinaryExpr(+)
    NumberExpr(5)
    NumberExpr(2)
```

---

# Sample Bytecode

```text
PUSH 5
PUSH 2
ADD
STORE x
LOAD x
PRINT
HALT
```

---

# Build & Run

## Compile

```bash
g++ src/main.cpp src/lexer.cpp src/parser.cpp src/compiler.cpp src/vm.cpp -Iinclude -o cvm
```

## Run

### Windows

```bash
.\cvm.exe
```

### Linux/macOS

```bash
./cvm
```

---

# Concepts Demonstrated

* Compiler architecture
* Lexical analysis
* Recursive-descent parsing
* Abstract Syntax Trees
* Bytecode generation
* Stack-based Virtual Machines
* Runtime execution systems
* Operator precedence handling
* Recursive tree traversal

---

# Future Improvements

* If/Else statements
* While loops
* Functions
* Boolean expressions
* Floating-point numbers
* REPL shell
* Better error handling
* Register-based VM
* JIT compilation

---

# Final Flow

```text
Source Code
    ↓
Tokens
    ↓
AST
    ↓
Bytecode
    ↓
Virtual Machine
    ↓
Execution
```

CVM++ demonstrates the complete lifecycle of how a programming language processes and executes code internally.
