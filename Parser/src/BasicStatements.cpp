// ===========================================================================
// BasicStatements.cpp  --  OWNER: MEMBER 3 (Basic Statements)
//
// Grammar productions implemented here:
//   assign-stmt -> identifier := exp
//   read-stmt   -> read identifier
//   write-stmt  -> write exp
// ===========================================================================

#include "Parser.h"

// MEMBER 3
// identifier := exp
// Expected AST:
//   AssignStmt -> [0] Identifier node (the target variable, value = name)
//                 [1] expression node
// Use expect(IDENTIFIER, ...), currentToken().value, expect(ASSIGN, ...),
// parseExpression(), makeNode(), addChild() and freeTree() on failure.
ASTNode* Parser::parseAssignStmt() {
    // TODO(MEMBER 3): implement the production described above.
    error("parseAssignStmt is not implemented yet (Member 3).");
    return nullptr;
}

// MEMBER 3
// read identifier
// Expected AST:
//   ReadStmt -> [0] Identifier node (value = name)
// Use expect(READ, ...), expect(IDENTIFIER, ...), makeNode(), addChild() and
// freeTree() on failure.
ASTNode* Parser::parseReadStmt() {
    // TODO(MEMBER 3): implement the production described above.
    error("parseReadStmt is not implemented yet (Member 3).");
    return nullptr;
}

// MEMBER 3
// write exp
// Expected AST:
//   WriteStmt -> [0] expression node
// Use expect(WRITE, ...), parseExpression(), makeNode(), addChild() and
// freeTree() on failure.
ASTNode* Parser::parseWriteStmt() {
    // TODO(MEMBER 3): implement the production described above.
    error("parseWriteStmt is not implemented yet (Member 3).");
    return nullptr;
}
