// ===========================================================================
// Expressions.cpp  --  OWNER: MEMBER 4 (Expression Parsing)
//
// Grammar productions implemented here:
//   exp        -> simple-exp [ comparison-op simple-exp ]
//   comparison-op -> < | =
//   simple-exp -> term { addop term }
//   addop      -> + | -
//
// Precedence is encoded by the call chain:
//   parseExpression -> parseSimpleExpression -> parseTerm -> parseFactor
// so that `x + y * 5` becomes `+(x, *(y, 5))`.
//
// All arithmetic and comparison nodes are NodeKind::BinaryOp with the operator
// symbol stored in `value` ("+", "-", "<", "="). The two children are the left
// and right operands, in that order.
// ===========================================================================

#include "Parser.h"

// MEMBER 4
// exp -> simple-exp [ ( '<' | '=' ) simple-exp ]
// Expected AST: the simple-expression node, or a BinaryOp with value "<" or
// "=" whose children are the left and right simple expressions.
// The call to parseSimpleExpression() is already wired. The optional
// comparison branch is the remaining TODO.
ASTNode* Parser::parseExpression() {
    ASTNode* left = parseSimpleExpression();
    if (left == nullptr) {
        return nullptr;
    }

    if (check(LESSTHAN) || check(EQUAL)) {
        // TODO(MEMBER 4): capture the operator value, advance(), parse the
        // right simple expression, and wrap both sides in a BinaryOp node.
        // Use freeTree(left) if the right side fails.
        freeTree(left);
        error("parseExpression comparison is not implemented yet (Member 4).");
        return nullptr;
    }

    return left;
}

// MEMBER 4
// simple-exp -> term { ( '+' | '-' ) term }
// Expected AST: a left-associative chain of BinaryOp nodes with value "+" or
// "-"; each node has [left, right] children.
// The call to parseTerm() is already wired. The operator loop is the remaining
// TODO.
ASTNode* Parser::parseSimpleExpression() {
    ASTNode* left = parseTerm();
    if (left == nullptr) {
        return nullptr;
    }

    if (check(PLUS) || check(MINUS)) {
        // TODO(MEMBER 4): loop while the current token is PLUS or MINUS;
        // capture the operator, advance(), parse the right term, and wrap the
        // accumulated tree and the new term in a BinaryOp node.
        // Use freeTree(left) if a right-hand term fails.
        freeTree(left);
        error("parseSimpleExpression '+'/'-' loop is not implemented yet (Member 4).");
        return nullptr;
    }

    return left;
}
