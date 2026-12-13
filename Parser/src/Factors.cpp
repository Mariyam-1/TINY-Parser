// ===========================================================================
// Factors.cpp  --  OWNER: MEMBER 6 (Factors and GUI)
//
// Grammar production implemented here:
//   factor -> '(' exp ')' | number | identifier
//
// This is the base of the expression call chain:
//   parseExpression -> parseSimpleExpression -> parseTerm -> parseFactor
// ===========================================================================

#include "Parser.h"

// MEMBER 6
// factor -> '(' exp ')' | NUMBER | IDENTIFIER
// Expected AST:
//   NUMBER      -> makeNode(NodeKind::Number, value)      value = digits
//   IDENTIFIER  -> makeNode(NodeKind::Identifier, value)  value = name
//   '(' exp ')' -> return the inner expression node directly (no extra node)
//                  after consuming both brackets.
// Use check()/match()/advance(), currentToken().value, parseExpression(),
// expect(CLOSEDBRACKET, ...), makeNode() and freeTree() on failure.
ASTNode* Parser::parseFactor() {
    // TODO(MEMBER 6): implement the production described above.
    error("parseFactor is not implemented yet (Member 6).");
    return nullptr;
}
