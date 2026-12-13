#ifndef TINY_PARSER_H
#define TINY_PARSER_H

// ===========================================================================
// Parser.h  --  SHARED INTERFACE (owned by Member 1)
//
// A recursive-descent parser for the TINY language. The parser consumes the
// std::vector<Token> produced by the scanner (or by TokenLoader) and builds
// an AST (see AST.h).
//
// The scanner currently does NOT push ENDOFFILE into its returned vector, so
// the parser treats "current index == tokens.size()" as end of input.
//
// Every grammar production below has exactly ONE owning member. See the
// comments in the .cpp files and Parser_Function_Assignment.md.
// ===========================================================================

#include <string>
#include <vector>

#include "Token.h"
#include "AST.h"

// Result of a complete parse. On success, `root` is owned by the caller.
// On failure, `root` is nullptr and `errorMessage` is non-empty.
struct ParseResult {
    ASTNode* root;
    bool success;
    std::string errorMessage;
    int errorTokenIndex;   // index into the token vector, -1 if not applicable

    ParseResult()
        : root(nullptr), success(false), errorMessage(), errorTokenIndex(-1) {}
};

class Parser {
public:
    explicit Parser(const std::vector<Token>& tokens);

    // Entry point: parses a complete program and returns the result.
    // MEMBER 1
    ParseResult parse();

    // ----- token access / consumption helpers -----------------------------
    // MEMBER 1
    const Token& currentToken() const;
    const Token& peekToken(int offset) const;
    bool isAtEnd() const;
    bool check(TokenType type) const;
    bool match(TokenType type);
    bool expect(TokenType type, const std::string& context);
    void advance();
    void error(const std::string& message);

    // ----- grammar productions (EBNF in the plan document) ----------------
    // MEMBER 1
    ASTNode* parseProgram();

    // MEMBER 2
    ASTNode* parseStatementSequence();
    // MEMBER 2
    ASTNode* parseStatement();
    // MEMBER 2
    ASTNode* parseIfStmt();
    // MEMBER 2
    ASTNode* parseRepeatStmt();

    // MEMBER 3
    ASTNode* parseAssignStmt();
    // MEMBER 3
    ASTNode* parseReadStmt();
    // MEMBER 3
    ASTNode* parseWriteStmt();

    // MEMBER 4
    ASTNode* parseExpression();
    // MEMBER 4
    ASTNode* parseSimpleExpression();

    // MEMBER 5
    ASTNode* parseTerm();

    // MEMBER 6
    ASTNode* parseFactor();

private:
    std::vector<Token> tokens_;
    int current_;
    bool hadError_;
    std::string errorMessage_;
    int errorIndex_;
};

#endif // TINY_PARSER_H
