# TINY Parser - Team Roles and Responsibilities

The team has six independent implementation roles.

| Role slot | Member |
| --- | --- |
| Member 1 - Parser Core and Shared Architecture | |
| Member 2 - Control Statements | |
| Member 3 - Basic Statements | |
| Member 4 - Expression Parsing | |
| Member 5 - Terms and Token Validation | |
| Member 6 - Factors and AST/GUI Validation | |

## Completed starter components

The following components are already implemented and are not member assignments:

- Token definitions and token-name conversion
- AST helpers and parser helper methods
- `Parser::parse()` and token access/error handling
- Statement dispatch
- Token loading from text and files
- SDL2 GUI, font support, and syntax-tree rendering

## Member 1 - Parser Core and Shared Architecture

Complete `Parser::parseProgram()` in `Parser/src/ParserCore.cpp`.
The shared interfaces and parser helpers are already complete.

## Member 2 - Control Statements

Complete `parseStatementSequence()`, `parseIfStmt()`, and `parseRepeatStmt()` in
`Parser/src/Statements.cpp`.

## Member 3 - Basic Statements

Complete `parseAssignStmt()`, `parseReadStmt()`, and `parseWriteStmt()` in
`Parser/src/BasicStatements.cpp`.

## Member 4 - Expression Parsing

Complete the comparison branch in `parseExpression()` and the `+`/`-` loop in
`parseSimpleExpression()` in `Parser/src/Expressions.cpp`.

## Member 5 - Terms

Complete the `*`/`/` loop in `parseTerm()` in `Parser/src/Terms.cpp`.
Token loading and `TokenLoader.h` are already implemented and may be used,
and should be validated rather than reimplemented.

## Member 6 - Factors

Complete `parseFactor()` in `Parser/src/Factors.cpp`.
The GUI, font, and tree renderer are already implemented and may be used,
and should be validated for factor/AST integration rather than reimplemented.

## Branches

- `member-1-parser-core-shared`
- `member-2-control-statements`
- `member-3-basic-statements`
- `member-4-expression-parsing`
- `member-5-terms-token-input`
- `member-6-factors-gui`

All branches start from the same `main` commit. Each member edits only their assigned implementation area.
