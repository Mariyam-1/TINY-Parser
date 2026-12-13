#ifndef TINY_TOKEN_LOADER_H
#define TINY_TOKEN_LOADER_H

// ===========================================================================
// TokenLoader.h  --  owned by Member 5
//
// Turns a textual token list into std::vector<Token>. Both GUI input methods
// (pasting into the textbox and loading a file) go through this module, so
// validation lives in exactly one place.
//
// Expected line format (blank lines are allowed):
//     value , TOKENTYPE
// e.g.
//     x, IDENTIFIER
//     :=, ASSIGN
//     4, NUMBER
//     ;, SEMICOLON
//
// On success `success` is true. On failure `success` is false, no tokens are
// returned, and `errorMessage` / `errorLine` explain the problem.
// ===========================================================================

#include <string>
#include <vector>

#include "Token.h"

struct TokenLoadResult {
    std::vector<Token> tokens;
    bool success;
    std::string errorMessage;
    int errorLine;         // 1-based line number, -1 if not applicable

    TokenLoadResult() : tokens(), success(false), errorMessage(), errorLine(-1) {}
};

// Parses an in-memory token list (from the GUI textbox).
// MEMBER 5
TokenLoadResult loadTokensFromText(const std::string& text);

// Reads a file and forwards its contents to loadTokensFromText().
// Must report invalid paths and read failures via TokenLoadResult.
// MEMBER 5
TokenLoadResult loadTokensFromFile(const std::string& path);

// Serialises tokens back to the canonical "value, TYPE" text format.
// Useful for prefilling the textbox after loading a file.
// MEMBER 5
std::string tokensToText(const std::vector<Token>& tokens);

#endif // TINY_TOKEN_LOADER_H
