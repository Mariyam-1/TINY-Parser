# TINY Parser — Team Roles and Responsibilities

This document distributes the parser implementation across exactly **six**
members. It matches the starter code in `Parser/` and the technical plan in
`Parser_Function_Assignment.md`.

Read this file first, choose a role slot, then open only the files you own.

> **Status:** the starter project compiles and the GUI launches. All shared
> infrastructure is implemented: token helpers, AST helpers, token
> loading/validation, parser state/errors, `parse()` orchestration,
> `parseStatement()` dispatch, the expression call chain, the GUI pipeline,
> and generic AST tree rendering. Only the **grammar-recognition functions**
> marked `TODO` remain. Each member implements only the functions listed in
> their section. The starter never falsely accepts a program: until the TODOs
> are done, Parse reports an honest "not implemented yet" error.

---

## Team roster and role selection

The scanner-project report lists the six team members. The role slots below are
**self-selected**: any member may choose any slot by team agreement. Write the
chosen name/ID into the mapping table before starting.

| Student name (from scanner report) | Student ID |
| --- | --- |
| Ibrahim Atef Ibrahim | 2200614 |
| Jumana Waleed Elsayed Muhamed | 2200362 |
| Mostafa mohamed mahmoud | 2200624 |
| Maya ahmed farahat | 2200144 |
| Mariyam Muhammad ElSayed | 2200373 |
| Perriehan Hussam Mahmoud | 2200133 |

| Role slot | Chosen student (fill in) |
| --- | --- |
| Member 1 — Parser Core and Shared Architecture | |
| Member 2 — Control Statements | |
| Member 3 — Basic Statements | |
| Member 4 — Expression Parsing | |
| Member 5 — Terms and Token Input | |
| Member 6 — Factors and GUI | |

> **Everyone may choose one assignment.** If a slot is too heavy or too light,
> the team may swap slots, but every function must keep exactly one owner and
> the ownership tables here and in `Parser_Function_Assignment.md` must be
> updated to match.

---

## Member 1 — Parser Core and Shared Architecture

### Overall responsibility

Own the parser's state, token consumption, error reporting, AST interface, and
the program entry point. The token/AST helpers and `parse()` orchestration are
already provided; Member 1 finishes `parseProgram()` and verifies the end-to-end
entry.

### Files owned

```text
Parser/include/Token.h          shared token definition
Parser/include/AST.h            shared AST definition
Parser/include/Parser.h         shared parser interface
Parser/src/ParserCore.cpp       AST helpers + parser core + parseProgram
Parser/main.cpp                 application entry (calls runGui)
CMakeLists.txt                  build configuration
```

`Parser/include/Token.h` and the existing scanner `main.cpp` were pre-integrated
by the starter. The scanner must not be redesigned.

### Functions implemented

| Function | Purpose | Starter |
| --- | --- | --- |
| `Parser::advance()` | move to next token, never past end | provided |
| `Parser::match(TokenType)` | consume the token if it has the type | provided |
| `Parser::expect(TokenType, context)` | require and consume a token; report a clear error | provided |
| `Parser::parseProgram()` | `program → statement-sequence`; wrap in `Program` | **TODO** |
| `Parser::parse()` | orchestrates parsing, leftover-token check, error result | provided |
| `Parser::currentToken()` / `peekToken(int)` | safe current token / lookahead access | provided |
| `Parser::isAtEnd()` / `check(TokenType)` | EOF test / non-consuming type test | provided |
| `Parser::error(const std::string&)` | record the first error | provided |
| `makeNode`, `addChild`, `freeTree`, `nodeKindName`, `nodeLabel` | shared AST helpers | provided |
| `tokenName`, `describeToken`, `tokenTypeFromName` | shared token helpers | provided |

All helpers and `parse()` orchestration are provided. The only **TODO**
function in this section is `parseProgram()`.

### Expected behaviour

* `advance()` increments the cursor only when not at end (provided).
* `match()` consumes on a type match and returns whether it consumed
  (provided).
* `expect()` consumes on a match; otherwise calls `error()` with
  `"Expected <TOKEN> <context> but found ..."` using `describeToken()`, and
  returns `false` (provided).
* `addChild()` attaches a child and transfers ownership; it is null-safe
  (provided).
* `parseProgram()` builds `Program -> StmtSequence` with `addChild()`, frees
  the partial tree, and returns `nullptr` after an error (**TODO**).
* `parse()` frees partial trees, rejects leftover tokens, and transfers the root
  to the caller on success (provided).

### Depends on

* Member 2's `parseStatementSequence()` (called by `parseProgram`).
* Everyone uses the helpers Member 1 already provided.

### Shared interfaces to follow

* `Parser/include/Token.h` enum order and spelling are frozen.
* `Parser/include/AST.h` node kinds and child order are frozen.
* `Parser/include/Parser.h` signatures are frozen; only Member 1 edits them.

### Files not to modify

Member 2–6 `.cpp` files, `Parser/gui/*`, `Parser/include/TokenLoader.h`,
`Parser/tests/*` owned by others. The existing scanner source is frozen (run
the regression suite if `Token.h` ever changes).

### Testing responsibilities

* Helpers (provided): `match`/`expect` at start/middle/end, `expect` message,
  `describeToken`, `addChild`, empty token vector, `currentToken()`/
  `peekToken()` out of range, first-error-only behaviour and error index.
* `parse()` (provided) rejects leftover tokens.
* `parseProgram()` (**TODO**) wraps a statement sequence correctly and frees
  partial trees on failure.
* Scanner regression after any `Token.h` change.

### Expected deliverables

Implement `parseProgram` on top of the provided helpers; keep the stable
`ParseResult` contract; keep the scanner byte-identical on the eight regression
cases; coordinate any interface change with the whole team.

---

## Member 2 — Control Statements

### Overall responsibility

Own statement sequencing and control flow: sequences, dispatch, `if`/`else`,
and `repeat`/`until`.

### Files owned

```text
Parser/src/Statements.cpp
```

### Functions implemented

| Function | Purpose | Starter |
| --- | --- | --- |
| `Parser::parseStatementSequence()` | `statement-sequence → statement { ; statement }` | **TODO** |
| `Parser::parseStatement()` | dispatch on the current token to one of the five statements | provided (dispatch) |
| `Parser::parseIfStmt()` | `if exp then seq [else seq] end` | **TODO** |
| `Parser::parseRepeatStmt()` | `repeat seq until exp` | **TODO** |

### Expected behaviour

* `parseStatementSequence()` parses one statement, then loops on
  `match(SEMICOLON)`; appends children with `addChild()`; frees the partial
  node on failure. At least one statement is required.
* `parseStatement()` maps `IF`, `REPEAT`, `IDENTIFIER`, `READ`, `WRITE`; any
  other token produces a clear "expected a statement" error (provided).
* `parseIfStmt()` produces children `[condition, thenSeq]` or
  `[condition, thenSeq, elseSeq]`.
* `parseRepeatStmt()` produces children `[bodySeq, untilCondition]`.
* Statement parsers never consume a trailing semicolon; the sequence does.

### Depends on

* Member 1: `match`, `expect`, `advance`, `check`, `currentToken`, `error`,
  `makeNode`, `addChild`, `freeTree`.
* Member 3: `parseAssignStmt`, `parseReadStmt`, `parseWriteStmt`.
* Member 4: `parseExpression` for conditions.

### Shared interfaces to follow

`Parser.h` signatures and the AST child order in
`Parser_Function_Assignment.md` section 7.

### Files not to modify

All files except `Parser/src/Statements.cpp`; in particular do not edit
`Parser.h` (request changes from Member 1) or other members' `.cpp` files.

### Testing responsibilities

* Nested `if`/`else` and `repeat`; empty vs non-empty sequences.
* Missing `then`, `end`, `until`; missing condition.
* Statement dispatch for all five statement kinds.
* Semicolon separators and trailing-semicolon behaviour.
* Nested statement sequences render correctly in the GUI.

### Expected deliverables

Implement sequence, `if`, and `repeat` on top of the provided dispatch; valid
nested control-flow programs accepted; invalid control-flow programs rejected
with precise messages.

---

## Member 3 — Basic Statements

### Overall responsibility

Own the three simple statement forms: assignment, read, and write.

### Files owned

```text
Parser/src/BasicStatements.cpp
```

### Functions implemented

| Function | Purpose | Inputs | Output |
| --- | --- | --- | --- |
| `Parser::parseAssignStmt()` | `identifier := exp` | token stream | `AssignStmt` node or `nullptr` |
| `Parser::parseReadStmt()` | `read identifier` | token stream | `ReadStmt` node or `nullptr` |
| `Parser::parseWriteStmt()` | `write exp` | token stream | `WriteStmt` node or `nullptr` |

### Expected behaviour

* Assignment: `AssignStmt` children `[Identifier(target), expression]`.
* Read: `ReadStmt` child `[Identifier]`.
* Write: `WriteStmt` child `[expression]`.
* Missing identifier, `:=`, or expression produces a clear error; return
  `nullptr` after freeing any partial node.

### Depends on

* Member 1: token helpers and `error`.
* Member 4: `parseExpression` for the right-hand side and write value.
* Member 2 calls these functions from `parseStatement`.

### Shared interfaces to follow

`Parser.h`, `AST.h` (`NodeKind::AssignStmt`, `ReadStmt`, `WriteStmt`,
`Identifier`), and the child order in the technical plan.

### Files not to modify

All files except `Parser/src/BasicStatements.cpp`.

### Testing responsibilities

* Assignment with identifier expression and complex expression.
* Read/write with missing identifiers/values.
* Missing `:=` and wrong token after the target.
* Three statements in a sequence; each renders as the correct AST node.

### Expected deliverables

Three implemented functions; correct accepted/rejected behaviour for basic
statements; correct AST shapes.

---

## Member 4 — Expression Parsing

### Overall responsibility

Own expressions and simple expressions, including comparison, `+`/`-`
associativity, and precedence layering. Also help Member 6 verify that the
rendered expression tree matches the parser's AST (integration help only; no
ownership of GUI files).

### Files owned

```text
Parser/src/Expressions.cpp
```

### Functions implemented

| Function | Purpose | Starter |
| --- | --- | --- |
| `Parser::parseExpression()` | `exp → simple-exp [ (<\|=) simple-exp ]` | **partial** |
| `Parser::parseSimpleExpression()` | `simple-exp → term { (+\|-) term }` | **partial** |

### Expected behaviour

* `parseExpression()` handles at most one comparison; produces a `BinaryOp`
  with `value` `"<"` or `"="`. The call to `parseSimpleExpression()` is
  provided; the comparison branch is **TODO** and currently reports an honest
  error when `<`/`=` is present.
* `parseSimpleExpression()` loops over `+`/`-`, wrapping the accumulated left
  tree and the new right term in `BinaryOp` (left-associative). The call to
  `parseTerm()` is provided; the operator loop is **TODO** and currently
  reports an honest error when `+`/`-` is present.
* Precedence comes from calling `parseTerm()` inside the simple-expression
  loop, so `x + y * 5` becomes `+(x, *(y, 5))`.
* Operator symbols are stored verbatim in `BinaryOp::value`.

### Depends on

* Member 1: token helpers.
* Member 5: `parseTerm`.
* Member 4 is depended on by Members 2, 3, and 6 (parentheses).

### Shared interfaces to follow

`Parser.h`; `NodeKind::BinaryOp`, `Number`, `Identifier`; child order
`[left, right]`.

### Files not to modify

All files except `Parser/src/Expressions.cpp`; GUI files belong to Member 6 and
are read-only for Member 4 (assist only).

### Testing responsibilities

* `a + b * c` vs `a * b + c` tree shapes.
* Left associativity of `-` and `/`.
* Comparisons `<` and `=`, chained comparison rejected.
* Parenthesised expressions (with Member 6).
* Verify the GUI tree matches the AST for these cases.

### Expected deliverables

Implement the comparison and `+`/`-` branches; correct precedence/associativity;
a verified expression-tree visualization with Member 6.

---

## Member 5 — Terms and Token Input

### Overall responsibility

Own multiplication/division parsing and the entire token-input layer used by
both GUI input methods.

### Files owned

```text
Parser/include/TokenLoader.h
Parser/src/Terms.cpp
Parser/src/TokenLoader.cpp
```

### Functions implemented

| Function | Purpose | Starter |
| --- | --- | --- |
| `Parser::parseTerm()` | `term → factor { (*\|/) factor }` | **partial** |
| `loadTokensFromText()` | validate and convert `value, TYPE` text | provided |
| `loadTokensFromFile()` | read a file and delegate to text loader | provided |
| `tokensToText()` | serialise tokens back to canonical text | provided |

### Expected behaviour

* `parseTerm()` loops over `*`/`/`, wrapping left-associatively in `BinaryOp`;
  the call to `parseFactor()` (Member 6) is provided, while the operator loop
  is **TODO** and currently reports an honest error.
* `loadTokensFromText()` ignores blank lines, splits on the last comma, trims,
  rejects missing comma/empty parts/unknown types/`ERROR`/`ENDOFFILE` tokens,
  and reports a 1-based `errorLine` (provided).
* `loadTokensFromFile()` rejects empty and unreadable paths with clear
  messages and delegates reading to the text loader (provided).
* `tokensToText()` emits `value, TYPE` lines with no trailing newline for GUI
  round-tripping (provided).

### Depends on

* Member 1: `Token.h` / `tokenTypeFromName` / `tokenName` / parser helpers.
* Member 6: `parseFactor`.
* The GUI (Member 6) calls the loader functions.

### Shared interfaces to follow

`TokenLoader.h` (`TokenLoadResult`), `Token.h` token names, `Parser.h`.

### Files not to modify

All files except the three owned files. Do not change `Token.h`; request changes
from Member 1. Do not edit GUI files.

### Testing responsibilities

* Implement and test the `*`/`/` loop for associativity and precedence.
* Test the provided loader on all error cases: empty, blank, missing comma,
  empty part, unknown type, `ERROR`/`ENDOFFILE` token, bad path, unreadable
  file.
* File round-trip through `loadTokensFromFile` → `tokensToText` → textbox.
* Line numbers in error messages.

### Expected deliverables

Implement the `parseTerm` operator loop; both GUI input methods already
functional through the provided loader; robust error reporting; correct term
AST shapes.

---

## Member 6 — Factors and GUI

### Overall responsibility

Own the base of the expression chain and the entire desktop GUI: input methods,
status/error display, and syntax-tree visualization. The GUI foundation, text
renderer, and generic tree layout are already provided so this member can focus
on `parseFactor()` and on tuning the visualization if needed.

### Files owned

```text
Parser/src/Factors.cpp
Parser/gui/GuiApp.h
Parser/gui/GuiApp.cpp
Parser/gui/TreeRenderer.h
Parser/gui/TreeRenderer.cpp
Parser/gui/UiFont.h
Parser/gui/UiFont.cpp
Parser/gui/Font8x8Data.h
```

### Functions implemented

| Function | Purpose | Starter |
| --- | --- | --- |
| `Parser::parseFactor()` | `factor → ( exp ) \| number \| identifier` | **TODO** |
| `runGui()` | launch and run the desktop GUI | provided |
| `renderSyntaxTree()` | draw the AST with generic recursive layout | provided |
| `BitmapFont::*` | text atlas, measurement, drawing | provided |

The GUI foundation (`runGui`, input widgets, buttons, scrolling, clipboard,
`BitmapFont`, generic tree layout) is already implemented. The remaining work is
`parseFactor()`; visual/layout tuning is optional. `actionParse()` is already
wired to `TokenLoader` + `Parser` + `freeTree`.

### Expected behaviour

* `parseFactor()` returns `Number`/`Identifier` leaves, and for parentheses
  parses an expression, consumes `)`, and returns the inner node directly.
* `renderSyntaxTree()` (provided) lays out nodes recursively, draws boxes with
  `nodeLabel(node)`, draws parent→child lines, centres/clamps, applies scroll
  offsets, and clips to the tree area. It renders the exact parser AST.
* The GUI shows accepted/rejected status and the first error, supports pasting,
  text entry, file loading, and clearing (provided).

### Depends on

* Member 1: `AST.h`, `Parser.h`, helpers, `freeTree`.
* Member 4: `parseExpression` for parentheses and expression-tree integration
  help.
* Member 5: `TokenLoader` for both input methods.

### Shared interfaces to follow

`AST.h` (render the tree in place), `Parser.h`, `TokenLoader.h`;
`renderSyntaxTree` signature in `TreeRenderer.h`.

### Files not to modify

All parser `.cpp` files except `Parser/src/Factors.cpp`; all shared headers
except the GUI headers listed above; do not edit `Token.h`, `AST.h`,
`Parser.h`, `TokenLoader.h`, or other members' source files.

### Testing responsibilities

* `parseFactor()` for numbers, identifiers, nested parentheses, missing `)`.
* GUI launch, resize, typing, paste, scroll, focus switching (provided).
* Load valid/invalid files and empty paths; verify status and error text.
* Tree layout for: single statement, `if`/`else`, nested `repeat`, and the
  arithmetic precedence example. The generic renderer is provided and was
  verified with a manually constructed AST; tune spacing/style if desired.
* Final executable and screenshots for the LMS report.

### Expected deliverables

Implement `parseFactor`; keep the provided GUI/tree rendering working; produce
screenshots of accepted and rejected examples; verify rendering of the
factorial and arithmetic tests.

---

## Comparison table

| Member | Main files | Remaining TODO | Hardest part | Depends on | Est. effort | Complexity |
| --- | --- | --- | --- | --- | --- | --- |
| 1 — Core & Architecture | `Token.h`, `AST.h`, `Parser.h`, `ParserCore.cpp`, `main.cpp`, `CMakeLists.txt` | `parseProgram` | correct integration + error model | Member 2 | 3–5 h | Medium |
| 2 — Control Statements | `Statements.cpp` | 3 functions | sequence/semicolon rules + nesting | 1, 3, 4 | 5–7 h | Medium–High |
| 3 — Basic Statements | `BasicStatements.cpp` | 3 functions | clean AST shapes + error paths | 1, 4 | 4–6 h | Medium |
| 4 — Expressions | `Expressions.cpp` | 2 branches | precedence + associativity | 1, 5 | 3–5 h | Medium |
| 5 — Terms & Token Input | `Terms.cpp`, `TokenLoader.cpp`, `TokenLoader.h` | `parseTerm` loop | associativity; loader already provided | 1, 6 | 2–4 h | Medium |
| 6 — Factors & GUI | `Factors.cpp`, `gui/*` | `parseFactor` | grammar edge cases; GUI/renderer provided | 1, 4, 5 | 3–5 h | Medium–High |

Work is intentionally not "equal number of functions". Member 6 owns the GUI
files and therefore carries review/screenshot responsibility; Member 1 owns the
shared interfaces and final integration. Members 3 and 4 can help with
testing/screenshots. If a member finishes early, help with acceptance tests
without taking another member's file ownership.

---

## Implementation dependencies

```text
Phase 0  (done)      Token.h, AST.h, Parser.h, TokenLoader.h,
                     parser helpers, parse(), parseStatement dispatch,
                     TokenLoader.cpp, GUI pipeline, generic tree renderer
Phase 1                Member 6: parseFactor
Phase 2  (parallel)    Member 6: verify GUI/tree rendering
                       Member 5: parseTerm loop (loader already done)
Phase 3                Member 4: parseSimpleExpression loop, parseExpression
Phase 4                Member 3: parseAssignStmt, parseReadStmt, parseWriteStmt
Phase 5                Member 2: parseIfStmt, parseRepeatStmt,
                              parseStatementSequence (dispatch done)
Phase 6                Member 1: parseProgram + end-to-end verification
Phase 7                Everyone: integration, acceptance tests, screenshots
```

Members 5 and 6 can start immediately because their first tasks sit at the
bottom of the expression chain; Member 1's `parseProgram` finishes last. The
provided infrastructure means no member needs to wait for helpers or GUI wiring.

---

## Shared collaboration rules

1. **One owner per function.** Do not edit another member's `.cpp`.
2. **Headers are contracts.** `Token.h`, `AST.h`, `Parser.h` are frozen except
   for Member 1's coordinated changes. `TokenLoader.h` is frozen except for
   Member 5. GUI headers belong to Member 6.
3. **Return nodes, don't delete them.** Use `makeNode`/`addChild`/`freeTree`;
   report errors with `error()` and return `nullptr`.
4. **Integration and testing are shared.** Every member runs the acceptance
   tests. Bugs are reported to the owning member, who fixes them.
5. **Member 1 is not the team's fixer.** Everyone is responsible for their own
   functions and for keeping the build green.
6. **Tests are shared but files are not overwritten.** Add new files under
   `Parser/tests/` with a member prefix instead of editing another member's
   test.
7. **Commit small and often** with clear messages; do not commit build output.

---

## Final deliverables (team)

* Working desktop GUI executable (`tiny_parser` / `tiny_parser.exe`).
* Screenshots of accepted and rejected examples in the GUI.
* One LMS document listing all six team members (the roster above is the
  source), the executable, and screenshots.
* The two planning documents in `Parser_Plan/` kept in sync with the code.
* Due date: **Tuesday, 15 December 2026**.
