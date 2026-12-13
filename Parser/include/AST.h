#ifndef TINY_AST_H
#define TINY_AST_H

// ===========================================================================
// AST.h  --  SHARED INTERFACE (owned by Member 1)
//
// The one and only syntax-tree representation used by the parser AND the GUI.
// The GUI never builds its own tree; it renders the ASTNode* returned by the
// parser.
//
// Node shape (see Parser_Function_Assignment.md for the full table):
//   kind      : what the node represents
//   value     : identifier name, number literal, or operator symbol
//   children  : ordered list of child nodes
//
// A TINY program never needs sibling pointers because every node stores its
// children in a std::vector. This keeps ownership simple: a node owns its
// children recursively.
//
// MEMORY OWNERSHIP:
//   - makeNode() allocates a node with `new`.
//   - freeTree() deletes a whole tree recursively.
//   - The parser transfers ownership of the root to the caller (ParseResult).
//   - The GUI must call freeTree() on the previous root before replacing it.
// ===========================================================================

#include <string>
#include <vector>

enum class NodeKind {
    Program,        // root of a complete program
    StmtSequence,   // ordered list of statements
    IfStmt,         // if ... then ... [else ...] end
    RepeatStmt,     // repeat ... until ...
    AssignStmt,     // identifier := expression
    ReadStmt,       // read identifier
    WriteStmt,      // write expression
    BinaryOp,       // arithmetic or comparison operator (value holds "+","-",...,"<","=")
    Number,         // integer literal (value holds the digits)
    Identifier      // variable name (value holds the name)
};

struct ASTNode {
    NodeKind kind;
    std::string value;
    std::vector<ASTNode*> children;

    ASTNode() : kind(NodeKind::Program) {}
    ASTNode(NodeKind k, const std::string& v) : kind(k), value(v) {}
};

// Allocates a new node, or returns nullptr if kind is invalid.
ASTNode* makeNode(NodeKind kind, const std::string& value = std::string());

// Appends `child` to `parent->children` and transfers ownership of the child
// to the parent tree. Does nothing if either pointer is null.
void addChild(ASTNode* parent, ASTNode* child);

// Recursively deletes a tree. Safe to call with nullptr.
void freeTree(ASTNode* node);

// "Program", "StmtSequence", "BinaryOp", ...
const char* nodeKindName(NodeKind kind);

// Human readable label used by the tree renderer, e.g.
//   BinaryOp (+)   Identifier (x)   Number (5)   IfStmt
// For nodes without a value it is identical to nodeKindName().
std::string nodeLabel(const ASTNode* node);

#endif // TINY_AST_H
