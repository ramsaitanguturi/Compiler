# Changelog

All notable changes to the **Mini C Compiler** project will be documented in this file.

---

## [Unreleased] - 2026-07-10

### Added
- Created `testcases/test36_float_literals.txt` and `testcases/test36_float_literals.json` to verify float arithmetic and display output.
- Created `testcases/test37_float_complex.txt` and `testcases/test37_float_complex.json` to verify float conditional logic.
- Implemented floating-point literal support (`FLOAT_NUM`) in lexer (`lexer.l`), parser (`parser.y`), and AST (`ast.h`, `ast.c`).
- Propagated exact types (`TYPE_FLOAT` / `TYPE_INT`) to intermediate representation temporaries by looking up expression types dynamically using `check_type()` in `ir.c` instead of hardcoding `TYPE_INT`.
- Added dynamic format string checking for scanned inputs (`IR_SCAN`) in transpiler C generator (`ir.c`).
- Created `testcases/test34_nested_calls.txt` and its companion configuration to verify nested function call argument translation.
- Created `testcases/test35_collision.txt` and `testcases/test35_collision.json` to verify that user variables (like `t0`) do not collide with compiler-generated temporaries.
- Tracked parse-time line numbers in AST nodes (`ast.h`, `ast.c`) to report precise error positions during semantic type checking.
- Implemented semantic duplicate parameter validation in `parser.y` function parameter declarations.
- Created `testcases/test38_duplicate_param.txt` and `testcases/test38_duplicate_param.json` to verify compilation rejection and error diagnostics on duplicate parameter definitions.
- Configured fallback builder path detection for `flex` and `bison` under MSYS2 environments on Windows in `run_tests.py`.

### Fixed
- **Compiler Temporary Namespace Collisions**: Changed compiler-generated temporary variables to start with a `_t` prefix (e.g., `_t0`, `_t1`) instead of `t` (e.g., `t0`, `t1`). Since Mini C identifiers cannot start with underscores, this completely prevents name collisions.
- **Optimizer Scope Constraint**: Restricted constant propagation, constant folding, and dead code elimination to run only on compiler-generated temporaries (variables satisfying `is_temp_var()`), avoiding incorrect optimizations on user-defined variables.
- **Nested function call argument translation**: Implemented a backward-skip-counting parameter reconstruction algorithm in [ir.c](file:///c:/Users/ramsa/Desktop/CompilerProject/Compiler/ir.c) (`reconstruct_call_args`). This resolved a critical bug where arguments of nested calls (e.g. `foo(1, bar(3))`) were generated incorrectly.
- **Transpiler code duplication**: Eliminated identical duplicated code blocks in `generate_c()` under the `IR_FUNC` emitter loop and the `main` emitter loop by delegating call argument compilation to the new helper `reconstruct_call_args`.
- **Line Numbers in Semantic Diagnostics**: Added explicit line numbers (derived from `yylineno` or AST node annotations) to all compiler semantic warnings and abort messages.
- **Early Exit Memory Leaks**: Implemented `clean_exit()` to automatically free the AST root, symbol table, and IR list on all lexical, syntax, and semantic error paths, eliminating memory leaks on compilation failures.
- **Token String Leakage**: Freed lexer-allocated temporary token strings (`yylval.str`) in successfully reduced parser rules.
