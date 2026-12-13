# TINY Parser — Function Assignment and Technical Plan

This document is the technical counterpart to `Team_Roles_and_Responsibilities.md`.
It describes the existing scanner, the shared interfaces, the EBNF grammar, the
AST, every parser function, the file layout, and the integration/testing plan.

> **Status of this codebase:** all shared infrastructure is implemented: token
> definitions, AST helpers, token loading/validation, parser state and error
> handling, the `parse()` entry point, `parseStatement()` dispatch, the
> expression call chain, the GUI pipeline, and generic AST tree rendering.
> The **recursive-descent grammar-recognition algorithms are deliberately left
> as TODO stubs** for the six owners. The GUI loads and validates token files
> now; pressing Parse reports an honest "not implemented yet" error until
> `parseProgram()` and the grammar functions are completed.

---

## 1. Project overview

The assignment is to add a **recursive-descent parser** for the TINY language to
the existing TINY scanner project.

The finished application must:

1. Accept a token list (pasted into a GUI textbox or loaded from a file).
2. Validate the token list format.
3. Decide whether the tokens form a syntactically valid TINY program.
4. Build a complete syntax tree (AST).
5. Display the tree in the mandatory desktop GUI.
6. Report syntax and input errors clearly.

The implementation is split into a GUI-independent parser core and a thin SDL2
GUI layer. Six students own disjoint files and functions.

The original scanner is console-only and had no GUI framework. **SDL2** is the
only added library; the GUI font is an embedded public-domain 8x8 bitmap, so no
runtime asset files are needed. This keeps the dependency set small and the
project portable to Windows and Linux.

---

## 2. Existing scanner analysis

The repository originally contained a single-file scanner, `main.cpp`.

### 2.1 Scanner structure (observed, unchanged)

| Item | Detail |
| --- | --- |
| Globals | `std::string src;` and `int pos = 0;` |
| Token types | `enum TokenType` (now in `Parser/include/Token.h`) |
| Token struct | `struct Token { TokenType type; std::string value; };` |
| Token name helper | `tokenName(TokenType)` |
| Next-token function | `Token getToken()` |
| Identifier/keyword scan | `Token scanIdentifier()` |
| Number scan | `Token scanNumber()` |
| Operators/punctuation scan | `Token scanSpecial()` |
| Comment skip | `bool skipComment()` |
| Public entry | `std::vector<Token> scanner()` |
| Program entry | `int main(int argc, char** argv)` |

`getToken()` skips whitespace, recognises keywords, identifiers, integers,
single-character operators/punctuation, the two-character `:=`, `{ ... }`
comments, and invalid input. `scanner()` repeatedly calls `getToken()` and
returns the collected tokens.

### 2.2 Behaviour that the parser must respect

* **`scanner()` never returns an `ENDOFFILE` token.** It stops when
  `getToken()` reports `ENDOFFILE`. Therefore the parser must treat
  "`current index == tokens.size()`" as end of input.
* **The scanner can return `ERROR` tokens.** Examples: `@`, `$`, `>`, decimal
  numbers such as `1.2`, identifiers containing digits such as `number123`, `:`
  alone, and an unclosed comment (value `"Syntax error"`). `ERROR` is not a
  grammar terminal.
* **Token names and case are fixed.** The enum order is:
  `SEMICOLON, IF, THEN, ELSE, END, REPEAT, UNTIL, IDENTIFIER, ASSIGN, READ,
  WRITE, LESSTHAN, EQUAL, PLUS, MINUS, MULT, DIV, OPENBRACKET, CLOSEDBRACKET,
  NUMBER, ERROR, ENDOFFILE`.
* **The textual token format is** `value, TYPE` per line, for example
  `x, IDENTIFIER`, `:=, ASSIGN`, `4, NUMBER`, `;, SEMICOLON`.
* **Observed lexical rules** (do not change them):
  * keywords are matched case-insensitively (`iF` becomes `IF`);
  * identifiers are letters only — an identifier followed by a digit produces
    `ERROR`;
  * numbers are integers only — a decimal point produces `ERROR`;
  * `{ ... }` comments may nest;
  * whitespace/newlines/tabs/carriage returns are skipped.

### 2.3 Scanner regression check

`main.cpp` was refactored **only** to include the shared `Token.h` instead of
redefining `TokenType`, `Token` and `tokenName`. After this refactor all eight
regression cases in `test_cases/` produced byte-identical output to
`test_results/*.actual.txt`. Behaviour has not changed.

---

## 3. Scanner–parser integration

### 3.1 Shared token definition

`Parser/include/Token.h` is the single authoritative token definition:

```cpp
enum TokenType { /* exactly the original order */ };
struct Token { TokenType type; std::string value; };
inline std::string tokenName(TokenType t);
inline bool tokenTypeFromName(const std::string& name, TokenType& out);
```

Both the scanner (`main.cpp`) and the parser include this header. There is no
second, incompatible `TokenType`.

### 3.2 Data flow

```text
scanner source ──► scanner() ──┐
                               ├──► std::vector<Token> ──► Parser ──► ParseResult ──► GUI
pasted text / file ──► loadTokensFromText/File ──┘                          │
                                                                            └──► ASTNode* ──► TreeRenderer
```

* The parser constructor takes `const std::vector<Token>&`.
* The GUI never tokenises or parses; it calls `loadTokensFromText()` /
  `loadTokensFromFile()` and then `Parser::parse()`.
* If the team later wants to parse source code directly, it can call the
  existing `scanner()` and pass its vector to `Parser` — the types match.
* The parser treats end of vector as EOF, so a missing `ENDOFFILE` is safe.
* `ERROR` tokens are rejected by `TokenLoader` during input validation. If an
  `ERROR` token nevertheless reaches the parser, it is treated as an
  unexpected token and produces a syntax error.

---

## 4. TINY grammar in EBNF

### 4.1 Assumption

The official grammar document was not part of the repository. The grammar below
is the **standard Louden TINY grammar** and is an **assumption to be confirmed
against the course material**. It is not a silently invented grammar: if the
course handout differs, the team must update this section *and* the parser
together before implementation.

EBNF operators: `{ X }` = zero or more, `[ X ]` = optional, `|` = choice,
`"..."` = literal terminal, `UPPERCASE` = token type.

```ebnf
program             ::= statement-sequence ;

statement-sequence  ::= statement { ";" statement } ;

statement           ::= if-statement
                      | repeat-statement
                      | assign-statement
                      | read-statement
                      | write-statement ;

if-statement        ::= "if" expression "then" statement-sequence
                        [ "else" statement-sequence ] "end" ;

repeat-statement    ::= "repeat" statement-sequence "until" expression ;

assign-statement    ::= IDENTIFIER ":=" expression ;

read-statement      ::= "read" IDENTIFIER ;

write-statement     ::= "write" expression ;

expression          ::= simple-expression [ comparison-op simple-expression ] ;

comparison-op       ::= "<" | "=" ;

simple-expression   ::= term { add-op term } ;

add-op              ::= "+" | "-" ;

term                ::= factor { mul-op factor } ;

mul-op              ::= "*" | "/" ;

factor              ::= "(" expression ")" | NUMBER | IDENTIFIER ;
```

### 4.2 Token terminals used by the grammar

| Grammar terminal | TokenType | Example value |
| --- | --- | --- |
| `;` | `SEMICOLON` | `;` |
| `if` | `IF` | `if` |
| `then` | `THEN` | `then` |
| `else` | `ELSE` | `else` |
| `end` | `END` | `end` |
| `repeat` | `REPEAT` | `repeat` |
| `until` | `UNTIL` | `until` |
| identifier | `IDENTIFIER` | `x`, `abc` |
| `:=` | `ASSIGN` | `:=` |
| `read` | `READ` | `read` |
| `write` | `WRITE` | `write` |
| `<` | `LESSTHAN` | `<` |
| `=` | `EQUAL` | `=` |
| `+` | `PLUS` | `+` |
| `-` | `MINUS` | `-` |
| `*` | `MULT` | `*` |
| `/` | `DIV` | `/` |
| `(` | `OPENBRACKET` | `(` |
| `)` | `CLOSEDBRACKET` | `)` |
| integer | `NUMBER` | `12`, `289` |
| invalid | `ERROR` | rejected input |
| end of input | `ENDOFFILE` | not produced by `scanner()` |

---

## 5. Assumptions and ambiguities (must be confirmed)

1. **Grammar source.** The Louden grammar above is assumed. Confirm with the
   course material before members start; if it differs, update this document
   and `Parser.h` first.
2. **`else` is supported.** The scanner enum recognises `ELSE` and the standard
   TINY grammar has an optional `else`. The assignment's token table omits
   `ELSE`, but the scanner is authoritative and includes it.
3. **Statement sequences have at least one statement.** `statement-sequence`
   is `statement { ";" statement }`, so an empty program is **not** valid.
   The GUI also rejects empty input with a clear message.
4. **`;` is a separator, not a terminator.** A trailing semicolon after the
   last statement requires a following statement and is therefore a syntax
   error under this grammar. If the course grammar treats `;` as a terminator,
   change the production (and this document) explicitly.
5. **No unary minus.** `factor` has no unary `-`. `x := -1;` is invalid unless
   the course grammar is changed.
6. **No chained comparisons.** `expression` allows at most one comparison
   operator. `a = b = c` is a syntax error.
7. **Precedence and associativity.** `*` and `/` bind tighter than `+` and `-`;
   both arithmetic levels are left-associative. The single comparison is
   lowest precedence.
8. **No other statements or expressions.** No `for`, `while`, boolean
   operators, strings, floats, function calls, arrays, etc.
9. **Error recovery is not required.** The parser stops at the first syntax
   error and reports it; it does not attempt to resynchronise.
10. **Input token types follow the assignment table.** `TokenLoader` rejects
   `ERROR` and `ENDOFFILE` lines. `ERROR` is a scanner diagnostic, not input;
   `ENDOFFILE` is implicit at the end of the vector and is not a grammar
   terminal. The loader validates the *format* and token type spelling, not
   the lexical contents of values (the scanner already did that).

---

## 6. Parser architecture

The parser is a deliberately small recursive-descent parser.

### 6.1 State

```cpp
class Parser {
private:
    std::vector<Token> tokens_;   // copy of the input token list
    int current_;                 // index of the current token
    bool hadError_;               // true after the first error
    std::string errorMessage_;    // first error message
    int errorIndex_;              // token index of the first error

public:
    explicit Parser(const std::vector<Token>& tokens);
    ParseResult parse();
    // token helpers + one function per grammar production
};
```

This is the simplest reasonable state: the token vector plus an integer cursor.
No symbol table, no visitor pattern, no parser objects hierarchy.

### 6.2 Call chain

```text
parse
└── parseProgram
    └── parseStatementSequence
        └── parseStatement
            ├── parseIfStmt     ──► parseExpression ──► parseSimpleExpression
            ├── parseRepeatStmt ──►        │                    │
            ├── parseAssignStmt ──►        │                    ▼
            ├── parseReadStmt              │                  parseTerm
            └── parseWriteStmt ────────────┘                    │
                                                                 ▼
                                                            parseFactor
```

The call chain encodes precedence: `parseExpression` → `parseSimpleExpression`
→ `parseTerm` → `parseFactor`.

### 6.3 Error strategy

* `error()` records only the **first** error (message + token index).
* Production functions return `nullptr` on failure.
* `expect()` reports a missing token with context and returns `false`.
* `parse()` frees a partial tree and returns a failed `ParseResult`.
* `parse()` also rejects leftover tokens after the program.

---

## 7. AST structure

The AST is defined once in `Parser/include/AST.h` and used by the parser and
the GUI.

```cpp
enum class NodeKind {
    Program, StmtSequence, IfStmt, RepeatStmt,
    AssignStmt, ReadStmt, WriteStmt,
    BinaryOp, Number, Identifier
};

struct ASTNode {
    NodeKind kind;
    std::string value;
    std::vector<ASTNode*> children;
};
```

### 7.1 Node table

| NodeKind | `value` | Children (in order) | Meaning |
| --- | --- | --- | --- |
| `Program` | empty | `[0]` `StmtSequence` | root of a complete program |
| `StmtSequence` | empty | statements, in source order | block / sequence of statements |
| `IfStmt` | empty | `[0]` condition expression, `[1]` then `StmtSequence`, `[2]` else `StmtSequence` (only if `else` present) | if statement |
| `RepeatStmt` | empty | `[0]` body `StmtSequence`, `[1]` until-condition expression | repeat statement |
| `AssignStmt` | empty | `[0]` `Identifier` target, `[1]` expression | assignment |
| `ReadStmt` | empty | `[0]` `Identifier` | read statement |
| `WriteStmt` | empty | `[0]` expression | write statement |
| `BinaryOp` | operator: `+ - * / < =` | `[0]` left operand, `[1]` right operand | arithmetic or comparison |
| `Number` | integer digits | none | number literal |
| `Identifier` | variable name | none | identifier |

**Presence of `else`:** `IfStmt` has two children when there is no `else` and
three children when there is one. The GUI/tree renderer must branch on
`children.size()`.

**Sibling relationships:** none. Children are stored in `std::vector`. This
avoids first-child/next-sibling pointer handling and keeps ownership simple.

### 7.2 Operators and precedence

Operators are `NodeKind::BinaryOp` nodes whose `value` is the operator symbol.
Precedence is encoded structurally, not stored as a number. For `x + y * 5`:

```text
        BinaryOp (+)
        /           \
 Identifier (x)   BinaryOp (*)
                  /           \
           Identifier (y)   Number (5)
```

### 7.3 Memory ownership

* `makeNode()` allocates with `new`.
* A node owns its children recursively. `addChild(parent, child)` transfers
  ownership of `child` to `parent`; do not attach the same child twice.
* `freeTree()` deletes the whole tree and is safe with `nullptr`.
* Production functions return a freshly allocated node and never delete it
  after returning.
* `ParseResult::root` is owned by the caller. On failure it is `nullptr`.
* The GUI must call `freeTree(state.root)` before replacing the tree and on
  shutdown.

---

## 8. Complete function list

Legend for **Starter**: `provided` = implemented shared infrastructure;
`TODO` = grammar-recognition work that the owner must implement;
`partial` = the subordinate call is pre-wired, but the grammar branch (operator
loop/comparison) is still TODO and currently reports an honest error.

### 8.1 Shared token helpers (`Parser/include/Token.h`, Member 1)

| Function | Signature | Owner | Production | Depends on | Starter |
| --- | --- | --- | --- | --- | --- |
| `tokenName` | `std::string tokenName(TokenType t)` | Member 1 | — | enum order | provided |
| `tokenTypeFromName` | `bool tokenTypeFromName(const std::string&, TokenType&)` | Member 1 | — | exact token names | provided |
| `describeToken` | `std::string describeToken(const Token&)` | Member 1 | — | `tokenName` | provided |

### 8.2 AST helpers (`Parser/include/AST.h`, `Parser/src/ParserCore.cpp`, Member 1)

| Function | Signature | Owner | Production | Depends on | Starter |
| --- | --- | --- | --- | --- | --- |
| `makeNode` | `ASTNode* makeNode(NodeKind, const std::string& = "")` | Member 1 | — | `ASTNode` | provided |
| `addChild` | `void addChild(ASTNode* parent, ASTNode* child)` | Member 1 | — | `ASTNode` | provided |
| `freeTree` | `void freeTree(ASTNode* node)` | Member 1 | — | `ASTNode` | provided |
| `nodeKindName` | `const char* nodeKindName(NodeKind)` | Member 1 | — | `NodeKind` | provided |
| `nodeLabel` | `std::string nodeLabel(const ASTNode*)` | Member 1 | — | `nodeKindName` | provided |

### 8.3 Parser core (`Parser/src/ParserCore.cpp`, Member 1)

| Function | Signature | Owner | Production | Depends on | Starter |
| --- | --- | --- | --- | --- | --- |
| `Parser::Parser` | `Parser(const std::vector<Token>&)` | Member 1 | — | `Token` | provided |
| `Parser::parse` | `ParseResult parse()` | Member 1 | `program` (entry) | `parseProgram`, helpers | provided |
| `Parser::currentToken` | `const Token& currentToken() const` | Member 1 | — | `tokens_`, `current_` | provided |
| `Parser::peekToken` | `const Token& peekToken(int offset) const` | Member 1 | — | `tokens_`, `current_` | provided |
| `Parser::isAtEnd` | `bool isAtEnd() const` | Member 1 | — | `tokens_.size()` | provided |
| `Parser::check` | `bool check(TokenType) const` | Member 1 | — | `currentToken` | provided |
| `Parser::match` | `bool match(TokenType)` | Member 1 | — | `check`, `advance` | provided |
| `Parser::expect` | `bool expect(TokenType, const std::string& context)` | Member 1 | — | `check`, `advance`, `describeToken`, `error` | provided |
| `Parser::advance` | `void advance()` | Member 1 | — | `isAtEnd` | provided |
| `Parser::error` | `void error(const std::string& message)` | Member 1 | — | first-error state | provided |
| `Parser::parseProgram` | `ASTNode* parseProgram()` | Member 1 | `program` | `parseStatementSequence` | **TODO** |

### 8.4 Control statements (`Parser/src/Statements.cpp`, Member 2)

| Function | Signature | Owner | Production | Depends on | Starter |
| --- | --- | --- | --- | --- | --- |
| `Parser::parseStatementSequence` | `ASTNode* parseStatementSequence()` | Member 2 | `statement-sequence` | `parseStatement`, helpers | **TODO** |
| `Parser::parseStatement` | `ASTNode* parseStatement()` | Member 2 | `statement` | the five statement parsers | provided (dispatch) |
| `Parser::parseIfStmt` | `ASTNode* parseIfStmt()` | Member 2 | `if-statement` | `parseExpression`, `parseStatementSequence` | **TODO** |
| `Parser::parseRepeatStmt` | `ASTNode* parseRepeatStmt()` | Member 2 | `repeat-statement` | `parseStatementSequence`, `parseExpression` | **TODO** |

### 8.5 Basic statements (`Parser/src/BasicStatements.cpp`, Member 3)

| Function | Signature | Owner | Production | Depends on | Starter |
| --- | --- | --- | --- | --- | --- |
| `Parser::parseAssignStmt` | `ASTNode* parseAssignStmt()` | Member 3 | `assign-statement` | `parseExpression`, helpers | **TODO** |
| `Parser::parseReadStmt` | `ASTNode* parseReadStmt()` | Member 3 | `read-statement` | helpers | **TODO** |
| `Parser::parseWriteStmt` | `ASTNode* parseWriteStmt()` | Member 3 | `write-statement` | `parseExpression`, helpers | **TODO** |

### 8.6 Expressions (`Parser/src/Expressions.cpp`, Member 4)

| Function | Signature | Owner | Production | Depends on | Starter |
| --- | --- | --- | --- | --- | --- |
| `Parser::parseExpression` | `ASTNode* parseExpression()` | Member 4 | `expression`, `comparison-op` | `parseSimpleExpression`, helpers | **partial** |
| `Parser::parseSimpleExpression` | `ASTNode* parseSimpleExpression()` | Member 4 | `simple-expression`, `add-op` | `parseTerm`, helpers | **partial** |

### 8.7 Terms and token input (`Parser/src/Terms.cpp`, `Parser/src/TokenLoader.cpp`, Member 5)

| Function | Signature | Owner | Production | Depends on | Starter |
| --- | --- | --- | --- | --- | --- |
| `Parser::parseTerm` | `ASTNode* parseTerm()` | Member 5 | `term`, `mul-op` | `parseFactor`, helpers | **partial** |
| `loadTokensFromText` | `TokenLoadResult loadTokensFromText(const std::string&)` | Member 5 | — | `Token`, `tokenTypeFromName` | provided |
| `loadTokensFromFile` | `TokenLoadResult loadTokensFromFile(const std::string&)` | Member 5 | — | `loadTokensFromText`, `<fstream>` | provided |
| `tokensToText` | `std::string tokensToText(const std::vector<Token>&)` | Member 5 | — | `tokenName` | provided |

### 8.8 Factors and GUI (`Parser/src/Factors.cpp`, `Parser/gui/*`, Member 6)

| Function | Signature | Owner | Production | Depends on | Starter |
| --- | --- | --- | --- | --- | --- |
| `Parser::parseFactor` | `ASTNode* parseFactor()` | Member 6 | `factor` | `parseExpression`, helpers | **TODO** |
| `runGui` | `int runGui()` | Member 6 | — | SDL2, TokenLoader, Parser, TreeRenderer | provided |
| `renderSyntaxTree` | `void renderSyntaxTree(SDL_Renderer*, BitmapFont&, const ASTNode*, const SDL_Rect&, int, int)` | Member 6 | — | `ASTNode`, `BitmapFont` | provided (generic layout) |

### 8.9 GUI text helper (`Parser/gui/UiFont.*`, Member 6)

| Function | Signature | Starter |
| --- | --- | --- |
| `BitmapFont::BitmapFont` | `BitmapFont()` | provided |
| `BitmapFont::~BitmapFont` | `~BitmapFont()` | provided |
| `BitmapFont::init` | `bool init(SDL_Renderer*)` | provided |
| `BitmapFont::shutdown` | `void shutdown()` | provided |
| `BitmapFont::glyphAdvance` | `int glyphAdvance(int scale) const` | provided |
| `BitmapFont::glyphHeight` | `int glyphHeight(int scale) const` | provided |
| `BitmapFont::textWidth` | `int textWidth(const std::string&, int scale) const` | provided |
| `BitmapFont::drawText` | `void drawText(SDL_Renderer*, int, int, const std::string&, int, SDL_Color)` | provided |
| `BitmapFont::drawWrappedText` | `int drawWrappedText(SDL_Renderer*, int, int, int, const std::string&, int, SDL_Color)` | provided |

### 8.10 Application entry (`Parser/main.cpp`, Member 1)

| Function | Signature | Owner | Starter |
| --- | --- | --- | --- |
| `main` | `int main(int argc, char** argv)` | Member 1 | provided |

---

## 9. Function signatures (exact declarations)

```cpp
// Token.h (inline)
std::string tokenName(TokenType t);
std::string describeToken(const Token& token);
bool tokenTypeFromName(const std::string& name, TokenType& out);

// AST.h
ASTNode* makeNode(NodeKind kind, const std::string& value = std::string());
void addChild(ASTNode* parent, ASTNode* child);
void freeTree(ASTNode* node);
const char* nodeKindName(NodeKind kind);
std::string nodeLabel(const ASTNode* node);

// Parser.h
struct ParseResult {
    ASTNode* root;
    bool success;
    std::string errorMessage;
    int errorTokenIndex;
};

class Parser {
public:
    explicit Parser(const std::vector<Token>& tokens);

    ParseResult parse();

    const Token& currentToken() const;
    const Token& peekToken(int offset) const;
    bool isAtEnd() const;
    bool check(TokenType type) const;
    bool match(TokenType type);
    bool expect(TokenType type, const std::string& context);
    void advance();
    void error(const std::string& message);

    ASTNode* parseProgram();

    ASTNode* parseStatementSequence();
    ASTNode* parseStatement();
    ASTNode* parseIfStmt();
    ASTNode* parseRepeatStmt();

    ASTNode* parseAssignStmt();
    ASTNode* parseReadStmt();
    ASTNode* parseWriteStmt();

    ASTNode* parseExpression();
    ASTNode* parseSimpleExpression();

    ASTNode* parseTerm();

    ASTNode* parseFactor();
};

// TokenLoader.h
struct TokenLoadResult {
    std::vector<Token> tokens;
    bool success;
    std::string errorMessage;
    int errorLine;
};

TokenLoadResult loadTokensFromText(const std::string& text);
TokenLoadResult loadTokensFromFile(const std::string& path);
std::string tokensToText(const std::vector<Token>& tokens);

// gui/GuiApp.h
int runGui();

// gui/TreeRenderer.h
void renderSyntaxTree(SDL_Renderer* renderer,
                      BitmapFont& font,
                      const ASTNode* root,
                      const SDL_Rect& area,
                      int scrollX,
                      int scrollY);
```

---

## 10. Detailed function responsibilities

### Member 1 — parser core

* **`Parser::parse()`** — entry point. Calls `parseProgram()`. If an error was
  recorded or the root is `nullptr`, frees any partial tree and returns
  `{nullptr,false,message,index}`. Otherwise checks `isAtEnd()`; leftover
  tokens produce `"Unexpected token after end of program: ..."`. On success
  returns `{root,true,"",-1}` and transfers ownership of `root` to the caller.
* **`Parser::currentToken()`** — returns `tokens_[current_]`, or a static
  `{ENDOFFILE,""}` when at/over the end or when the vector is empty. Never
  dereferences out of range.
* **`Parser::peekToken(int offset)`** — returns the token at
  `current_ + offset`, or the static EOF token when out of range.
* **`Parser::isAtEnd()`** — `current_ >= (int)tokens_.size()`; this is how the
  missing `ENDOFFILE` from `scanner()` is handled.
* **`Parser::check(TokenType)`** — true iff the current token has that type.
* **`Parser::match(TokenType)`** — provided: if `check(type)` then `advance()`
  and return true; otherwise false.
* **`Parser::expect(TokenType, context)`** — provided: if `check(type)` then
  `advance()` and return true; otherwise call
  `error("Expected <TOKEN> <context> but found ...")` and return false.
  `context` is a short phrase such as `"after 'if' condition"` or
  `"to close 'repeat'"`. The "found" part uses `describeToken()`.
* **`Parser::advance()`** — provided: `if (!isAtEnd()) ++current_;`.
* **`Parser::error(message)`** — records the first error only
  (`hadError_`, `errorMessage_`, `errorIndex_ = current_`). Later errors are
  ignored.
* **`describeToken(token)`** — provided: formats `'x' (IDENTIFIER)` or
  `end of input` for error messages.
* **`addChild(parent, child)`** — provided: appends a child and transfers
  ownership; null-safe.
* **`Parser::parseProgram()`** — TODO: create a `Program` node, call
  `parseStatementSequence()`, attach it with `addChild()`, and return the
  program. Stop, free the partial tree, and return `nullptr` if the sequence
  fails.

### Member 2 — control statements

* **`parseStatementSequence()`** — TODO: create `StmtSequence`, parse one
  statement, then while `match(SEMICOLON)` parse another statement. Append each
  non-null statement with `addChild()`. On a null statement, free the partial
  node and return `nullptr`. At least one statement is required; a trailing
  semicolon is therefore an error.
* **`parseStatement()`** — provided dispatch: `IF`→`parseIfStmt`,
  `REPEAT`→`parseRepeatStmt`, `IDENTIFIER`→`parseAssignStmt`,
  `READ`→`parseReadStmt`, `WRITE`→`parseWriteStmt`. Any other token reports
  `"Expected a statement ..."` and returns `nullptr`. It does not consume a
  trailing semicolon.
* **`parseIfStmt()`** — TODO: expect `IF`; parse condition with
  `parseExpression()`; expect `THEN`; parse the then-branch sequence; if
  `match(ELSE)` parse the else-branch sequence; expect `END`. Return an
  `IfStmt` with 2 or 3 children.
* **`parseRepeatStmt()`** — TODO: expect `REPEAT`; parse body sequence;
  expect `UNTIL`; parse condition expression. Return `RepeatStmt` with body
  and condition children.

### Member 3 — basic statements

* **`parseAssignStmt()`** — expect `IDENTIFIER` (create `Identifier` child with
  its `value`), expect `ASSIGN`, parse expression. Return `AssignStmt` with the
  target and value children.
* **`parseReadStmt()`** — expect `READ`, expect `IDENTIFIER`. Return `ReadStmt`
  with one `Identifier` child.
* **`parseWriteStmt()`** — expect `WRITE`, parse expression. Return
  `WriteStmt` with the expression child.

### Member 4 — expressions

* **`parseExpression()`** — the call to `parseSimpleExpression()` is provided.
  TODO: if the current token is `LESSTHAN` or `EQUAL`, capture its `value`,
  advance, parse the right simple expression, and wrap both in `BinaryOp`.
  Return the resulting node. Until that branch is written, a comparison reports
  an honest "not implemented yet" error; a comparison-free expression works once
  the lower layers are done.
* **`parseSimpleExpression()`** — the call to `parseTerm()` is provided. TODO:
  loop while the current token is `PLUS` or `MINUS`, capture the operator,
  advance, parse the right term, and wrap the accumulated left tree and right
  term in `BinaryOp`. This loop makes `+`/`-` left-associative. Until it is
  written, an add/subtract operator reports an honest error.

### Member 5 — terms and token input

* **`parseTerm()`** — the call to `parseFactor()` is provided. TODO: loop while
  the current token is `MULT` or `DIV`, capture the operator, advance, parse
  the right factor, and wrap in `BinaryOp`. This loop makes `*`/`/`
  left-associative and higher precedence than `+`/`-` because it is deeper in
  the call chain. Until it is written, a `*`/`/` operator reports an honest
  error.
* **`loadTokensFromText()`** — provided: split input into lines; ignore blank
  lines; for each non-blank line split at the **last** comma, trim both sides,
  reject a missing comma, empty value/type, unknown type
  (`tokenTypeFromName` false), `ERROR`, and `ENDOFFILE`. Return
  `{tokens,true,"",-1}` or a failed result with a clear message and 1-based
  `errorLine`. Empty text returns `"Token list is empty."` with `errorLine = -1`.
* **`loadTokensFromFile()`** — provided: reject an empty path
  (`"No file path provided."`), open the file, reject an unreadable/missing path
  (`"Cannot open file: <path>"` / `"Cannot read file: <path>"`), read the
  contents, and delegate to `loadTokensFromText()`.
* **`tokensToText()`** — provided: serialise each token as
  `value + ", " + tokenName(type)` separated by `'\n'` with no trailing newline,
  used to prefill the GUI textbox after loading a file.

### Member 6 — factors and GUI

* **`parseFactor()`** — if `match(OPENBRACKET)`, parse an expression, then
  expect `CLOSEDBRACKET`, and return the inner expression directly (no wrapper
  node). If the current token is `NUMBER`, create a `Number` node with the
  token value and advance. If `IDENTIFIER`, create an `Identifier` node and
  advance. Otherwise report
  `"Expected a number, identifier or '(' ..."` and return `nullptr`.
* **`runGui()`** — initialise SDL2, create a resizable window and renderer,
  initialise `BitmapFont`, run the event/render loop, free the AST, and shut
  down cleanly. Returns 0 on normal exit, non-zero on initialisation failure.
* **`renderSyntaxTree()`** — provided generic recursive layout: measure
  subtrees, assign top-down positions, draw node boxes using
  `font.drawText(..., nodeLabel(node), ...)`, draw connector lines, centre small
  trees, clamp scroll, and clip to `area`. It consumes `ASTNode*` directly and
  shows `"No syntax tree yet."` for a null root. Member 6 owns tuning/visual
  changes but does not need to write it from scratch.
* **`BitmapFont`** — provided text infrastructure: builds a glyph atlas from
  the embedded public-domain `Font8x8Data.h`, measures text, draws single-line
  and wrapped text.

### GUI support helpers (file-local in `GuiApp.cpp`, Member 6)

These are already implemented and may be extended by Member 6:
`pointIn`, `fillRect`, `strokeRect`, `strokeRectThick`, `trimCopy`, `insertAt`,
`lineHeight`, `caretLineCol`, `lineStartOffset`, `lineEndOffset`, `lineCount`,
`setStatus`, `actionParse`, `actionLoad`, `actionClear`, `computeLayout`,
`toneColor`, `drawButton`, `drawTextBox`, `drawTokenArea`, `drawPathArea`,
`drawStatus`, `renderFrame`.

`actionParse()` already performs the full pipeline:
empty-input check → `loadTokensFromText()` → `Parser::parse()` →
free old tree → store new tree or display the first error. Loader errors
already contain `Line N:` when applicable, so the GUI displays the message
verbatim without appending a second line number.
`actionLoad()` performs: path check → `loadTokensFromFile()` →
`tokensToText()` prefill → status update.

File loading uses a **path textbox + "Load File" button** instead of a native
file dialog. This keeps the dependency set to SDL2 only and still covers every
required case: a valid path loads the file, while an empty or unreadable path is
reported in the status panel. A native dialog can be added later without
changing the parser or loader interfaces.

---

## 11. Function ownership summary

| Member | Functions | File(s) |
| --- | --- | --- |
| Member 1 | `parse`, `parseProgram`, `match`/`expect`/`advance`/`error` (provided), `tokenName`/`tokenTypeFromName`/`describeToken`, AST helpers including `addChild` | `Parser/include/Token.h`, `Parser/include/AST.h`, `Parser/include/Parser.h`, `Parser/src/ParserCore.cpp`, `Parser/main.cpp`, `CMakeLists.txt` |
| Member 2 | `parseStatementSequence`, `parseStatement` (provided dispatch), `parseIfStmt`, `parseRepeatStmt` | `Parser/src/Statements.cpp` |
| Member 3 | `parseAssignStmt`, `parseReadStmt`, `parseWriteStmt` | `Parser/src/BasicStatements.cpp` |
| Member 4 | `parseExpression`, `parseSimpleExpression` (call chain provided, branches TODO) | `Parser/src/Expressions.cpp` |
| Member 5 | `parseTerm` (call provided, loop TODO), `loadTokensFromText`/`loadTokensFromFile`/`tokensToText` (provided) | `Parser/src/Terms.cpp`, `Parser/src/TokenLoader.cpp`, `Parser/include/TokenLoader.h` |
| Member 6 | `parseFactor` (TODO), `runGui`/`renderSyntaxTree`/`BitmapFont` methods/GUI helpers (provided) | `Parser/src/Factors.cpp`, `Parser/gui/GuiApp.*`, `Parser/gui/TreeRenderer.*`, `Parser/gui/UiFont.*`, `Parser/gui/Font8x8Data.h` |

There is exactly one owner per function; no function is implemented twice.

---

## 12. Dependencies between functions

```text
Token.h (M1)
├── AST.h (M1)
│   └── Parser.h (M1)
│       ├── ParserCore.cpp (M1)
│       │   ├── provided helpers (match/expect/advance/error/describeToken/addChild)
│       │   ├── parseProgram (TODO)
│       │   ├── Statements.cpp (M2)
│       │   │   ├── parseIfStmt ──► parseExpression (M4)
│       │   │   └── parseRepeatStmt ──► parseExpression (M4)
│       │   ├── BasicStatements.cpp (M3)
│       │   │   └── parseAssignStmt / parseWriteStmt ──► parseExpression (M4)
│       │   └── Expressions.cpp (M4)
│       │       └── parseSimpleExpression ──► parseTerm (M5)
│       │           └── parseTerm ──► parseFactor (M6)
│       │               └── parseFactor ──► parseExpression (M4, parentheses)
│       └── TokenLoader.h/cpp (M5) ──► Token.h
└── main.cpp scanner (frozen)

GuiApp.cpp (M6) ──► TokenLoader (M5), Parser (M1), AST, TreeRenderer (M6)
TreeRenderer.cpp (M6) ──► AST, UiFont (M6)
```

Notable cycle: `parseFactor` (M6) calls `parseExpression` (M4) for
parenthesised expressions, while `parseExpression` reaches `parseFactor`.
This is normal for recursive descent and is resolved by the declarations in
`Parser.h`, not by a dependency at link time.

---

## 13. Shared interfaces (do not change without team agreement)

1. **`Parser/include/Token.h`** — enum order, token spelling, `Token` fields,
   `tokenName`, `describeToken`, `tokenTypeFromName`. Changing the enum
   invalidates both the scanner and the GUI.
2. **`Parser/include/AST.h`** — `NodeKind` names, `ASTNode` fields, `addChild`,
   child order documented in section 7. Every member builds nodes with this
   shape.
3. **`Parser/include/Parser.h`** — class layout and function signatures.
   Only Member 1 edits this header; everyone else requests changes.
4. **`Parser/include/TokenLoader.h`** — `TokenLoadResult` and loader
   signatures. Only Member 5 edits it.
5. **Calling contract**:
   * Production functions consume tokens and return a new subtree or
     `nullptr` after `error()`.
   * Never delete a node you return.
   * Use `makeNode()` / `addChild()` / `freeTree()`.
   * Use `match`/`expect`/`advance` rather than touching `current_`.
   * Use `error()` rather than printing to the console.

---

## 14. Exact source file locations

```text
Scanner/                                  (repository root)
├── main.cpp                              existing scanner (token defs extracted)
├── CMakeLists.txt                        build (Member 1)
├── Parser/
│   ├── include/
│   │   ├── Token.h                       Member 1 (shared)
│   │   ├── AST.h                         Member 1 (shared)
│   │   ├── Parser.h                      Member 1 (shared)
│   │   └── TokenLoader.h                 Member 5
│   ├── src/
│   │   ├── ParserCore.cpp                Member 1
│   │   ├── Statements.cpp                Member 2
│   │   ├── BasicStatements.cpp           Member 3
│   │   ├── Expressions.cpp               Member 4
│   │   ├── Terms.cpp                     Member 5
│   │   ├── Factors.cpp                   Member 6
│   │   └── TokenLoader.cpp               Member 5
│   ├── gui/
│   │   ├── GuiApp.h / GuiApp.cpp         Member 6
│   │   ├── TreeRenderer.h / .cpp         Member 6
│   │   ├── UiFont.h / UiFont.cpp         Member 6
│   │   └── Font8x8Data.h                 Member 6 (embedded font data)
│   ├── tests/
│   │   ├── valid_factorial.tokens.txt
│   │   ├── valid_arithmetic.tokens.txt
│   │   ├── invalid_missing_then.tokens.txt
│   │   ├── invalid_unknown_type.tokens.txt
│   │   └── invalid_error_token.tokens.txt
│   └── main.cpp                          Member 1 (calls runGui)
└── Parser_Plan/
    ├── Parser_Function_Assignment.md     this file
    └── Team_Roles_and_Responsibilities.md
```

Build targets: `tiny_parser_core` (static library), `tiny_parser` (GUI
executable), `tiny_scanner` (existing scanner executable).

---

## 15. Implementation order

The order is driven by dependencies, not by member number.

1. **Phase 1 — infrastructure (already done).** `Token.h`, `AST.h`, `Parser.h`,
   `TokenLoader.h`, all shared helpers, `TokenLoader.cpp`, the GUI pipeline,
   and the generic tree renderer are implemented and compile.
2. **Member 6** implements `parseFactor()` first — it is the bottom of the
   expression chain. The GUI/tree work is already provided; tune it if needed.
3. **Member 5** implements the `parseTerm()` operator loop. The token loader is
   already provided and can be tested independently.
4. **Member 4** implements the `+`/`-` loop in `parseSimpleExpression()` then
   the comparison branch in `parseExpression()`.
5. **Member 3** implements the three basic statements.
6. **Member 2** implements `parseIfStmt()`, `parseRepeatStmt()`, and
   `parseStatementSequence()`; `parseStatement()` dispatch is provided.
7. **Member 1** implements `parseProgram()` and verifies `parse()` end-to-end.
8. **All members** integrate, run the acceptance tests, and produce
   screenshots.

---

## 16. Integration instructions

1. Build before and after every change:
   ```bash
   cmake --build build -j
   ```
2. Do not edit another member's `.cpp` file. If a signature must change,
   Member 1 updates `Parser.h` and both documents first.
3. Use only the shared helpers:
   `makeNode`, `addChild`, `freeTree`, `match`, `expect`, `advance`, `check`,
   `currentToken`, `isAtEnd`, `error`, `describeToken`.
4. Return `nullptr` after calling `error()`; never throw.
5. Free partial nodes on failure paths to avoid leaks.
6. The GUI already calls:
   `loadTokensFromText`/`loadTokensFromFile` → `Parser::parse` →
   store `ParseResult::root` → `renderSyntaxTree`. Once the TODOs are
   implemented, the GUI works without changes.
7. Keep `main.cpp` (scanner) frozen. If token definitions must change, edit
   only `Token.h` and re-run the scanner regression suite.
8. Test with `Parser/tests/*.tokens.txt` and the GUI textbox.

---

## 17. Error handling

### 17.1 Token input errors (Member 5; loader provided)

| Situation | Actual behaviour |
| --- | --- |
| Empty/whitespace-only text | `"Token list is empty."`, `errorLine=-1` |
| Blank lines | ignored |
| Missing comma | `"Line N: missing comma between token value and token type."` |
| Empty value or empty type | `"Line N: empty token value/type."` |
| Unknown type spelling | `"Line N: unknown token type '<bad>'."` |
| `ERROR` token supplied | `"Line N: ERROR tokens are not valid input (value '<v>')."` |
| `ENDOFFILE` token supplied | rejected; EOF is implicit, not an input line |
| Empty file path | `"No file path provided."` |
| Missing/unreadable file | `"Cannot open file: <path>"` / `"Cannot read file: <path>"` |
| Empty file | same as empty text |

`TokenLoadResult::errorLine` is 1-based, or `-1` when not line-specific.
`TokenLoader` validates structure and type spelling; it does not re-lex values.

### 17.2 Syntax errors (Members 1–4, 6)

* Unexpected token: report what was found and where.
* Missing expected token: `expect()` reports `tokenName(expected)` plus the
  context string.
* `ERROR` token reaching the parser: unexpected-token error.
* End of input reached early: EOF message with the context.
* Leftover tokens after the program: rejected by `Parser::parse()`.
* Only the first error is reported; the partial tree is freed.

### 17.3 GUI errors (Member 6)

* Empty input is rejected before loading.
* Load failures and malformed token lists are shown in the status panel.
* Parse rejection shows the parser's message and, when available, the nearby
  token (`value, TYPE`).
* Invalid file paths are reported, never crash the app.

The parser and loader never terminate the process on bad input; they always
return a result object.

---

## 18. Testing strategy

### 18.1 Unit / manual tests per member

* **Member 1:** helpers are provided, so test them: `match`/`expect`/`advance`
  at start, middle, end; `expect` message/context; empty token vector;
  `currentToken()` out of range; first-error-only behaviour; `describeToken`;
  `addChild`; leftover-token rejection; implement and test `parseProgram`.
* **Member 2:** `parseStatement` dispatch is provided (test all five branches
  and the invalid-token message); implement nested `if`/`else`, `repeat`,
  nested sequences, missing `then`/`end`/`until`, semicolon handling.
* **Member 3:** assignment/read/write, missing identifier, missing `:=`,
  missing expression.
* **Member 4:** implement the comparison and `+`/`-` loops; test `a + b * c`,
  `a * b + c`, `a - b - c`, `a / b / c`, `a < b + 1`, `a = b`, and reject a
  chained comparison.
* **Member 5:** loader is provided, so test every error above and token-file
  round-trip; implement the `*`/`/` loop and test associativity.
* **Member 6:** implement `parseFactor`; renderer/GUI are provided, so test
  window launch, text entry, paste, load button, scroll, status messages, and
  tree layout for nested nodes.

### 18.2 Acceptance tests (team)

Sample token files are in `Parser/tests/`. Tests 4, 5, 7, and 9 already pass
with the provided loader. Tests 1, 2, 3, 6, 8, and 10 require the grammar
functions; before they are implemented, Parse reports an honest TODO error
instead of falsely accepting the program.

1. **Factorial (required example)** —
   `Parser/tests/valid_factorial.tokens.txt`: **accepted**. Expected AST:
   `Program → StmtSequence[ ReadStmt(x), IfStmt( BinaryOp(<)(Number 0,
   Identifier x), StmtSequence[ AssignStmt(fact,1), RepeatStmt(StmtSequence[
   AssignStmt(fact, BinaryOp(*)(fact,x)), AssignStmt(x, BinaryOp(-)(x,1)) ],
   BinaryOp(=)(x,0)), WriteStmt(fact) ] ) ]`. No `else` child.
2. **Arithmetic precedence** —
   `Parser/tests/valid_arithmetic.tokens.txt`: **accepted**;
   `x := (y+4)*2/3-1; z := x` must show `+` inside parentheses, then `*`/`/`
   left-associative, then `-` at the top of the right-hand expression.
3. **Missing `then`** — `invalid_missing_then.tokens.txt`: **rejected** with a
   message expecting `THEN`.
4. **Unknown token type** — `invalid_unknown_type.tokens.txt`: **load error**
   (`IDENTIFER` is not a valid type).
5. **`ERROR` token** — `invalid_error_token.tokens.txt`: **load error**
   (input contains `ERROR`).
6. **Empty input:** rejected by the GUI with "Empty input".
7. **Malformed line** (`x IDENTIFIER`, no comma): loader error with line.
8. **Trailing token** (valid program followed by `write, WRITE`): rejected by
   `parse()` as an unexpected token after the program.
9. **Invalid path** (`no_such_file.tokens`): status shows "Cannot open file".
10. **Nested control flow:** `repeat read x; if x < 10 then write x end until
    x = 0` style token lists parse and render correctly.

### 18.3 Regression

Re-run the scanner suite after any change to `Token.h`:

```bash
for f in test_cases/*.in.txt; do
  b=$(basename "$f" .in.txt)
  ./build/tiny_scanner "$f" "/tmp/$b.out.txt"
  diff "/tmp/$b.out.txt" "test_results/$b.actual.txt"
done
```

---

## 19. Build and execution

### 19.1 Linux (verified in this repository)

Requirements: a C++17 compiler, CMake ≥ 3.16, SDL2 development files.

```bash
sudo apt update
sudo apt install -y build-essential cmake libsdl2-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

# GUI (mandatory deliverable)
./build/tiny_parser

# Scanner (unchanged behaviour)
./build/tiny_scanner input.txt output.txt
```

The GUI reads a token list from the textbox or from the file path box, and
shows the status, errors, and syntax tree. The `WIN32` executable keyword is
harmless on Linux. A clean configure/build was verified in a temporary build
directory; the scanner regression and GUI launch were also verified.

### 19.2 Windows (supported by SDL2; not executed in this environment)

The project is prepared for Windows but was not run on Windows here. The
CMake file uses `add_executable(tiny_parser WIN32 ...)` so the GUI starts
without a console window, includes `<SDL.h>` before `GuiApp.h` in
`Parser/main.cpp` so `main` becomes `SDL_main`, and links `SDL2::SDL2main`
**before** `SDL2::SDL2` when the SDL2 CMake package is found (required by
SDL2's Windows setup). It first tries SDL2's CMake package and falls back to
`pkg-config`.

**MSYS2 / MinGW-w64 (dynamic SDL2):**

```bat
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-SDL2
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
build\tiny_parser.exe
```

The executable needs `SDL2.dll` next to it at runtime. It may also need the
MinGW runtime DLLs (`libgcc_s_seh-1.dll`, `libstdc++-6.dll`,
`libwinpthread-1.dll`) unless the runtime is linked statically. Locate them
with `ldd build\tiny_parser.exe` in the MinGW shell, or copy them from the
MinGW `bin` directory. A simple deployment is a folder containing the `.exe`,
`SDL2.dll`, and any missing runtime DLLs.

**vcpkg / MSVC (dynamic):**

```bat
vcpkg install sdl2:x64-windows
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
build\Release\tiny_parser.exe
```

Copy `SDL2.dll` from the vcpkg `installed\x64-windows\bin` directory next to
the `.exe`.

**vcpkg static option (single-folder result, larger build):**

```bat
vcpkg install sdl2:x64-windows-static
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake ^
  -DVCPKG_TARGET_TRIPLET=x64-windows-static
cmake --build build --config Release
```

The static triplet removes the SDL2 DLL dependency; using a static MSVC
runtime (`/MT`) additionally removes the Visual C++ redistributable
requirement. The exact set of runtime files depends on the toolchain, so
verify with `ldd` (MinGW) or `dumpbin /dependents` (MSVC) before submitting a
Windows build. See SDL2's references:
`https://wiki.libsdl.org/SDL2/README-cmake`,
`https://wiki.libsdl.org/SDL2/FAQWindows`.

### 19.3 What works today

* Everything compiles; `tiny_scanner` is fully functional and regression-clean.
* `tiny_parser` launches, accepts typing/pasting, loads the UI, and wires the
  Parse/Load buttons to the real interfaces.
* Token loading/validation, including line-numbered errors and `ENDOFFILE`
  rejection, is implemented and tested.
* The generic tree renderer draws a manually constructed AST correctly
  (verified with a temporary SDL2 harness), and the GUI event/render loop is
  wired to it.
* The expression call chain and statement dispatch are connected. Only the
  grammar functions listed as TODO above remain.
* Until those TODOs are finished, pressing Parse reports an honest error such
  as `"parseProgram is not implemented yet (Member 1)."` or a lower-layer TODO
  message. This is intentional: the starter never falsely accepts a program.
