// ===========================================================================
// Terms.cpp  --  OWNER: MEMBER 5 (Terms and Token Input)
//
// Grammar production implemented here:
//   term   -> factor { mulop factor }
//   mulop  -> * | /
//
// Token input (TokenLoader.h) is also owned by Member 5 and implemented in
// TokenLoader.cpp.
// ===========================================================================

#include "Parser.h"

// MEMBER 5
// term -> factor { ( '*' | '/' ) factor }
// Expected AST: a left-associative chain of BinaryOp nodes with value "*" or
// "/"; each node has [left, right] children.
// The call to parseFactor() is already wired. The operator loop is the
// remaining TODO.
ASTNode* Parser::parseTerm() {
    ASTNode* left = parseFactor();
    if (left == nullptr) {
        return nullptr;
    }

    if (check(MULT) || check(DIV)) {
        // TODO(MEMBER 5): loop while the current token is MULT or DIV;
        // capture the operator, advance(), parse the right factor, and wrap the
        // accumulated tree and the new factor in a BinaryOp node.
        // Use freeTree(left) if a right-hand factor fails.
        freeTree(left);
        error("parseTerm '*'/'/' loop is not implemented yet (Member 5).");
        return nullptr;
    }

    return left;
}
