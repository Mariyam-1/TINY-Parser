---
name: tiny-parser-member
description: Work in this TINY Parser repository according to the active team member branch. Use for implementing the remaining parser TODO, preserving independent file ownership, and preparing branch changes.
---

# TINY Parser Member Workflow

Detect the active member role from the current Git branch before making changes.
Do not modify shared interfaces or another member's implementation area.

## Member detection

| Branch | Member | Implementation scope |
| --- | --- | --- |
| `member-1-parser-core-shared` | Member 1 | `Parser/src/ParserCore.cpp`: implement `Parser::parseProgram()` |
| `member-2-control-statements` | Member 2 | `Parser/src/Statements.cpp`: implement `parseStatementSequence()`, `parseIfStmt()`, and `parseRepeatStmt()` |
| `member-3-basic-statements` | Member 3 | `Parser/src/BasicStatements.cpp`: implement `parseAssignStmt()`, `parseReadStmt()`, and `parseWriteStmt()` |
| `member-4-expression-parsing` | Member 4 | `Parser/src/Expressions.cpp`: implement comparison and `+`/`-` expression loops |
| `member-5-terms-token-input` | Member 5 | `Parser/src/Terms.cpp`: implement the `*`/`/` term loop |
| `member-6-factors-gui` | Member 6 | `Parser/src/Factors.cpp`: implement `parseFactor()` |

If the branch is `main`, work only on shared repository preparation or review.
Do not implement parser functions on `main`.
If the branch is detached or has another name, inspect it before editing and stop
if the member role cannot be identified safely.

## Before editing

1. Run `git status --short --branch`.
2. Confirm the branch and preserve existing changes.
3. Read the current member's assigned source file and relevant headers.
4. List the exact TODO functions or behavior that belong to this member.
5. Do not edit the parser headers, CMake, GUI, token loader, AST helpers, or
   another member's source file unless a member explicitly asks and the change
   is a shared repository decision outside normal implementation work.

## Completed infrastructure

Treat these parts as already implemented starter code:

- Token definitions and conversion helpers
- AST helpers
- Parser construction and token/error helpers
- `Parser::parse()`
- `parseStatement()` dispatch
- TokenLoader implementation
- SDL2 GUI and syntax-tree renderer

Do not reimplement or redistribute this infrastructure.

## Implementation rules

- Make surgical changes only inside the active member's assigned file.
- Preserve public interfaces and AST node shapes.
- Use existing helpers such as `makeNode()`, `addChild()`, `freeTree()`,
  `match()`, `expect()`, `advance()`, `check()`, and `error()`.
- Return freshly allocated AST nodes on success.
- Free partial trees on failure.
- Record the first parser error only.
- Do not add runtime dependencies on code owned by another member.
- Do not change parser behavior outside the assigned TODO.

## Validation

For implementation changes:

1. Run `cmake -S . -B build`.
2. Run `cmake --build build`.
3. Use existing parser test inputs in `Parser/tests/` where applicable.
4. Verify that no files outside the member's scope changed.

Do not build scanner executables or add scanner files; this repository is
parser-only.

## Git and branch rules

- Never reset, discard, rebase, force-push, or rewrite history.
- Preserve existing commits and uncommitted user changes.
- Commit only the active member's intended source change and required tests.
- Push only the active member branch.
- Do not update `main` with member implementation work.
- Keep all member branches aligned with the shared `main` base until team
  integration is intentionally performed.
