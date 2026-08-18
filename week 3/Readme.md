# Assignment 3 – Lexer for nanoC
### CS348: Implementation of Programming Languages Lab
### IIT Guwahati | Roll No: 230101119

---

## Files Submitted

| File | Description |
|---|---|
| `a3_230101119.l` | Flex specification for the nanoC lexer |
| `Makefile` | Build and run instructions |
| `a3_230101119_test.nc` | Test input covering all lexical rules |
| `Readme.md` | This file |

---

## Instructions to Run

```bash
make          # Compiles the flex spec and builds the lexer binary
make run      # Runs the lexer on the test input file
make clean    # Removes generated files (lexer binary, lex.yy.c, output .txt files)
```

Output files generated after `make run`:
- `a3_230101119_token.txt` — all tokens with line numbers
- `a3_230101119_st.txt` — symbol table of all identifiers

---

## Assumptions

1. **Input character set**: Source programs are provided in standard ASCII. Any character outside the nanoC lexical spec is reported as an unknown token error with its line number.

2. **Keywords**: Exactly the 21 keywords listed in the assignment spec are reserved (`int`, `char`, `float`, `double`, `short`, `long`, `signed`, `unsigned`, `void`, `_Bool`, `if`, `else`, `for`, `while`, `do`, `return`, `break`, `continue`, `case`, `default`, `static`). All other identifier-shaped tokens are treated as identifiers.

3. **Identifiers**: Must begin with a letter (`a–z`, `A–Z`) or underscore `_`, followed by any combination of letters, digits, or underscores. The underscore-only start (`_`) is valid per spec.

4. **Integer constants**: Only the literal `0` and nonzero-leading decimal integers are accepted (e.g., `42`, `1000`). Octal-looking literals like `0123` are not valid in nanoC's grammar — `0` is tokenized as an integer constant and `123` as a separate integer constant.

5. **Floating constants**: Two forms are accepted per spec: `digit-sequence . digit-sequence` (e.g., `3.14`, `0.5`) and `digit-sequence .` (e.g., `100.`). The leading-dot form `.digit-sequence` (e.g., `.5`) is also accepted as `digit-sequenceopt` allows an empty prefix. Exponent notation (`1e10`) and type suffixes (`3.14f`) are outside scope and will produce errors.

6. **Character constants**: A character constant must contain exactly one `c-char` (a single character or a valid escape sequence) between single quotes. Empty constants (`''`) are caught by the unterminated-literal rule. Multi-character constants (`'ab'`, `'abc'`) are explicitly reported as lexical errors and not entered into the symbol table. All 11 escape sequences listed in the spec (`\'`, `\"`, `\?`, `\\`, `\a`, `\b`, `\f`, `\n`, `\r`, `\t`, `\v`) are supported.

7. **String literals**: Strings must terminate on the same line. A newline before the closing `"` produces an "unterminated string literal" error and the line counter is incremented for that newline.

8. **Comments**: `/* ... */` block comments do not nest. An unterminated block comment (EOF reached before `*/`) is reported as an error. `//` line comments consume all characters up to (but not including) the next newline.

9. **Lexical errors**: All errors (unknown characters, unterminated literals, unterminated block comments) are written both to `stderr` and inline into `a3_230101119_token.txt` at the line where the error occurred.

10. **Symbol table**: Stores each distinct identifier exactly once, recording its first line of occurrence. Entries are written to `a3_230101119_st.txt` sorted by first occurrence line. Keywords are not entered into the symbol table.

11. **File outputs**: Output files are overwritten on every run. Previous `a3_230101119_token.txt` and `a3_230101119_st.txt` files are replaced each time the lexer is executed.
