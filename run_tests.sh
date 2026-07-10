#!/bin/bash

# Build compiler
echo "===================================="
echo "Building Compiler"
echo "===================================="

flex lexer.l
bison -d parser.y
gcc lex.yy.c parser.tab.c ast.c ir.c symbol.c -o compiler

if [ ! -f "./compiler" ] && [ ! -f "./compiler.exe" ]; then
    echo "Error: Compiler build failed"
    exit 1
fi

echo ""
# Run tests using the python test runner
python run_tests.py "$@"
