# TINY Parser - Function Assignment

This document defines the implementation responsibilities for the TINY recursive-descent parser.

## Shared Architecture

- Member 1 owns shared parser interfaces and parser entry logic.
- Member 2 owns control-statement parsing.
- Member 3 owns basic-statement parsing.
- Member 4 owns expression parsing.
- Member 5 owns term parsing and validates the completed token loader.
- Member 6 owns factor parsing and validates the factor/AST/GUI integration.

## Remaining Function Ownership

| Member | Remaining work | File |
| --- | --- | --- |
| Member 1 | `parseProgram()` | `Parser/src/ParserCore.cpp` |
| Member 2 | `parseStatementSequence()`, `parseIfStmt()`, `parseRepeatStmt()` | `Parser/src/Statements.cpp` |
| Member 3 | `parseAssignStmt()`, `parseReadStmt()`, `parseWriteStmt()` | `Parser/src/BasicStatements.cpp` |
| Member 4 | Comparison branch and `+`/`-` loop | `Parser/src/Expressions.cpp` |
| Member 5 | `*`/`/` loop in `parseTerm()` | `Parser/src/Terms.cpp` |
| Member 6 | `parseFactor()` | `Parser/src/Factors.cpp` |

## Already Implemented

`Parser/include/Token.h`, `Parser/include/AST.h`, `Parser/include/Parser.h`,
the parser constructor/helpers, `Parser::parse()`, `parseStatement()`,
`Parser/src/TokenLoader.cpp`, `Parser/include/TokenLoader.h`, and all
`Parser/gui/*` files are starter infrastructure. They are not member TODOs.

## Independent Work Rule

Every member works only in the assigned parser area. All branches start from the same `main` commit. Members do not edit another member's implementation files.

Runtime parser dependencies are inherent in the TINY grammar, but they do not create branch or file-editing dependencies. The shared starter interfaces are already provided.

## Integration

After member branches are implemented and reviewed, integration should occur through normal pull requests into `main`. Do not force-push or rewrite shared history.
