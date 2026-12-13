# TINY Parser - Team Roles and Responsibilities

The team has six independent implementation roles.

| Role slot | Member |
| --- | --- |
| Member 1 - Parser Core and Shared Architecture | |
| Member 2 - Control Statements | |
| Member 3 - Basic Statements | |
| Member 4 - Expression Parsing | |
| Member 5 - Terms and Token Input | |
| Member 6 - Factors and GUI | |

## Member 1 - Parser Core and Shared Architecture

Own shared parser interfaces, AST helpers, token definitions, and the top-level parser entry.

## Member 2 - Control Statements

Own statement sequences, `if` statements, and `repeat` statements.

## Member 3 - Basic Statements

Own assignment, `read`, and `write` statements.

## Member 4 - Expression Parsing

Own expression and simple-expression parsing.

## Member 5 - Terms and Token Input

Own term parsing and token-list loading from text or files.

## Member 6 - Factors and GUI

Own factor parsing, SDL2 GUI integration, font rendering, and syntax-tree rendering.

## Branches

- `member-1-parser-core-shared`
- `member-2-control-statements`
- `member-3-basic-statements`
- `member-4-expression-parsing`
- `member-5-terms-token-input`
- `member-6-factors-gui`

All branches start from the same `main` commit. Each member edits only their assigned implementation area.
