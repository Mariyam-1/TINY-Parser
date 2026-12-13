// ===========================================================================
// Statements.cpp  --  OWNER: MEMBER 2 (Control Statements)
//
// Grammar productions implemented here:
//   statement-sequence -> statement { ; statement }
//   statement          -> if-stmt | repeat-stmt | assign-stmt
//                       | read-stmt | write-stmt
//   if-stmt            -> if exp then statement-sequence [ else statement-sequence ] end
//   repeat-stmt        -> repeat statement-sequence until exp
//
// These functions must return a freshly allocated ASTNode (see AST.h) and use
// Parser::match / expect / currentToken / error. They must never delete nodes
// they created after returning them.
// ===========================================================================

#include "Parser.h"

// MEMBER 2
// statement-sequence -> statement { ; statement }
// At least one statement is required (an empty sequence is invalid).
// Expected AST: StmtSequence whose children are the statement nodes in order.
// Use makeNode(NodeKind::StmtSequence), parseStatement(), match(SEMICOLON),
// addChild() and freeTree() on failure.
ASTNode* Parser::parseStatementSequence() {
    // TODO(MEMBER 2): implement the production described above.
    // Remember: a trailing semicolon must parse another statement, so it is an
    // error unless the grammar is changed to treat ';' as a terminator.
    error("parseStatementSequence is not implemented yet (Member 2).");
    return nullptr;
}

// MEMBER 2
// Dispatches on the current token to the correct statement parser.
// Does NOT consume a trailing SEMICOLON (the sequence handles separators).
ASTNode* Parser::parseStatement() {
    switch (currentToken().type) {
        case IF:         return parseIfStmt();
        case REPEAT:     return parseRepeatStmt();
        case IDENTIFIER: return parseAssignStmt();
        case READ:       return parseReadStmt();
        case WRITE:      return parseWriteStmt();
        default:
            error("Expected a statement (if, repeat, identifier, read or write) but found " +
                  describeToken(currentToken()) + ".");
            return nullptr;
    }
}

// MEMBER 2
// if exp then statement-sequence [ else statement-sequence ] end
// Expected AST:
//   IfStmt -> [0] condition expression
//             [1] then-branch StmtSequence
//             [2] else-branch StmtSequence   (present only if `else` seen)
// Use expect(IF, ...), parseExpression(), expect(THEN, ...),
// parseStatementSequence(), match(ELSE), expect(END, ...), addChild() and
// freeTree() on failure.
ASTNode* Parser::parseIfStmt() {
    // TODO(MEMBER 2): implement the production described above.
    error("parseIfStmt is not implemented yet (Member 2).");
    return nullptr;
}

// MEMBER 2
// repeat statement-sequence until exp
// Expected AST:
//   RepeatStmt -> [0] body StmtSequence
//                 [1] until-condition expression
// Use expect(REPEAT, ...), parseStatementSequence(), expect(UNTIL, ...),
// parseExpression(), addChild() and freeTree() on failure.
ASTNode* Parser::parseRepeatStmt() {
    // TODO(MEMBER 2): implement the production described above.
    error("parseRepeatStmt is not implemented yet (Member 2).");
    return nullptr;
}
