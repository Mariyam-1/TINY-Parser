#ifndef TINY_TOKEN_H
#define TINY_TOKEN_H

// ===========================================================================
// Token.h  --  SHARED INTERFACE (owned by Member 1)
//
// This is the single authoritative definition of the TINY token types.
// It is extracted from the original scanner (main.cpp) without changing the
// enum order, spelling or capitalisation. The scanner and the parser BOTH
// include this header, so there is only one TokenType in the whole project.
//
// DO NOT reorder the enum values: tokenName() depends on this exact order and
// the existing scanner relies on the original definition.
// ===========================================================================

#include <string>
#include <vector>
#include <cstddef>

enum TokenType {
    SEMICOLON,
    IF,
    THEN,
    ELSE,
    END,
    REPEAT,
    UNTIL,
    IDENTIFIER,
    ASSIGN,
    READ,
    WRITE,
    LESSTHAN,
    EQUAL,
    PLUS,
    MINUS,
    MULT,
    DIV,
    OPENBRACKET,
    CLOSEDBRACKET,
    NUMBER,
    ERROR,
    ENDOFFILE
};

struct Token {
    TokenType type;
    std::string value;
};

// MEMBER 1
// Returns the exact textual name of a token type ("SEMICOLON", "IF", ...).
// Preserved from the original scanner so its output format does not change.
inline std::string tokenName(TokenType t) {
    static const char* names[] = {
        "SEMICOLON", "IF", "THEN", "ELSE", "END", "REPEAT", "UNTIL",
        "IDENTIFIER", "ASSIGN", "READ", "WRITE", "LESSTHAN", "EQUAL",
        "PLUS", "MINUS", "MULT", "DIV", "OPENBRACKET", "CLOSEDBRACKET",
        "NUMBER", "ERROR", "ENDOFFILE"
    };
    const int count = static_cast<int>(sizeof(names) / sizeof(names[0]));
    const int index = static_cast<int>(t);
    if (index < 0 || index >= count) {
        return "UNKNOWN";
    }
    return names[index];
}

// MEMBER 1
// Formats a token for diagnostics, e.g. 'x' (IDENTIFIER) or "end of input".
inline std::string describeToken(const Token& token) {
    if (token.type == ENDOFFILE) {
        return "end of input";
    }
    return "'" + token.value + "' (" + tokenName(token.type) + ")";
}

// MEMBER 1
// Converts a token-type name (as written in a token file) to a TokenType.
// Case sensitive, matching the required spelling from the assignment.
// Returns false for an unknown name.
inline bool tokenTypeFromName(const std::string& name, TokenType& out) {
    static const struct { const char* name; TokenType type; } table[] = {
        {"SEMICOLON", SEMICOLON},
        {"IF", IF},
        {"THEN", THEN},
        {"ELSE", ELSE},
        {"END", END},
        {"REPEAT", REPEAT},
        {"UNTIL", UNTIL},
        {"IDENTIFIER", IDENTIFIER},
        {"ASSIGN", ASSIGN},
        {"READ", READ},
        {"WRITE", WRITE},
        {"LESSTHAN", LESSTHAN},
        {"EQUAL", EQUAL},
        {"PLUS", PLUS},
        {"MINUS", MINUS},
        {"MULT", MULT},
        {"DIV", DIV},
        {"OPENBRACKET", OPENBRACKET},
        {"CLOSEDBRACKET", CLOSEDBRACKET},
        {"NUMBER", NUMBER},
        {"ERROR", ERROR},
        {"ENDOFFILE", ENDOFFILE}
    };
    const int count = static_cast<int>(sizeof(table) / sizeof(table[0]));
    for (int i = 0; i < count; ++i) {
        if (name == table[i].name) {
            out = table[i].type;
            return true;
        }
    }
    return false;
}

#endif // TINY_TOKEN_H
