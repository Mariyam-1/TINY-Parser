# TINY Parser - Function Assignment

This document defines the implementation responsibilities for the TINY recursive-descent parser.

## Shared Architecture

- Member 1 owns shared parser interfaces and parser entry logic.
- Member 2 owns control-statement parsing.
- Member 3 owns basic-statement parsing.
- Member 4 owns expression parsing.
- Member 5 owns term parsing and token loading.
- Member 6 owns factor parsing and the SDL2 GUI.

## Function Ownership

| Member | Assignment | Files |
| --- | --- | --- |
| Member 1 | Parser core and shared architecture | `Parser/include/Token.h`, `Parser/include/AST.h`, `Parser/include/Parser.h`, `Parser/src/ParserCore.cpp` |
| Member 2 | Control statements | `Parser/src/Statements.cpp` |
| Member 3 | Basic statements | `Parser/src/BasicStatements.cpp` |
| Member 4 | Expression parsing | `Parser/src/Expressions.cpp` |
| Member 5 | Terms and token input | `Parser/src/Terms.cpp`, `Parser/src/TokenLoader.cpp`, `Parser/include/TokenLoader.h` |
| Member 6 | Factors and GUI | `Parser/src/Factors.cpp`, `Parser/gui/*` |

## Independent Work Rule

Every member works only in the assigned parser area. All branches start from the same `main` commit. Members do not edit another member's implementation files.

Runtime parser dependencies are inherent in the TINY grammar, but they do not create branch or file-editing dependencies. The shared starter interfaces are already provided.

## Integration

After member branches are implemented and reviewed, integration should occur through normal pull requests into `main`. Do not force-push or rewrite shared history.
