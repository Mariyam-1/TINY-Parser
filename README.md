# TINY Parser

A C++17 implementation of a recursive-descent parser for the TINY programming language. The project combines the existing TINY scanner, a parser with AST construction, token-list input, and an SDL2 desktop GUI.

## Features

- TINY lexical scanner
- Recursive-descent parser for TINY programs
- AST construction and syntax-tree rendering
- Token input through pasted text or a token file
- SDL2 desktop GUI
- Scanner and parser test inputs
- Team role and implementation plans

## Technologies

- C++17
- CMake 3.16 or newer
- SDL2
- Linux, Windows, or another SDL2-supported desktop environment

## Project structure

```text
.
|-- CMakeLists.txt
|-- main.cpp                 # Scanner executable entry point
|-- input.txt                # Example scanner input
|-- Parser/
|   |-- main.cpp             # GUI executable entry point
|   |-- gui/                 # SDL2 GUI, font, and tree renderer
|   |-- include/             # Token, AST, parser, and loader headers
|   |-- src/                 # Parser implementations and token loader
|   `-- tests/               # Parser token-list test cases
|-- Parser_Plan/
|   |-- Parser_Function_Assignment.md
|   `-- Team_Roles_and_Responsibilities.md
|-- test_cases/              # Scanner input test cases
|-- ParserProjectDescription_2026.pdf
`-- TINY_Scanner_Project_Report.pdf
```

## Requirements

Install a C++17 compiler, CMake, and the SDL2 development package.

### Ubuntu/Debian

```bash
sudo apt update
sudo apt install build-essential cmake libsdl2-dev
```

## Build

From the repository root:

```bash
cmake -S . -B build
cmake --build build
```

This creates:

- `build/tiny_scanner` - command-line scanner
- `build/tiny_parser` - SDL2 GUI parser

## Run the scanner

Use an input source file and optionally an output file:

```bash
./build/tiny_scanner input.txt output.txt
```

If no arguments are provided, the scanner reads `input.txt` and writes `output.txt`.

## Run the GUI

```bash
./build/tiny_parser
```

In the GUI:

1. Paste a token list into the token box in `value, TOKEN_TYPE` format, for example:

   ```text
   x, IDENTIFIER
   :=, ASSIGN
   4, NUMBER
   ```

2. Alternatively, enter or select a path to a token file in the file-path field.
3. Press **Load File** to load tokens from disk or **Parse** to parse the entered text.
4. Successful parses display a syntax tree; rejected input displays the parser error and nearby token.

Blank lines in token input are allowed. Valid token names and examples are documented in `Parser/include/Token.h` and `Parser_Plan/`.

## Run tests

### Scanner test cases

Run the scanner for each file in `test_cases/` and inspect the generated output:

```bash
mkdir -p test-results
for input in test_cases/*.in.txt; do
  name=$(basename "$input" .in.txt)
  ./build/tiny_scanner "$input" "test-results/$name.actual.txt"
done
```

### Parser token tests

The parser test inputs are under `Parser/tests/`. They are token-list files in `value, TOKEN_TYPE` format and can be loaded through the GUI or with the token loader when a test executable is added by the team.

The planning documents describe the intended implementation phases and assigned file ownership:

- `Parser_Plan/Parser_Function_Assignment.md`
- `Parser_Plan/Team_Roles_and_Responsibilities.md`
