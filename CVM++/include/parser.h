#pragma once

#include <vector>
#include <memory>

#include "token.h"
#include "ast.h"

class Parser {
private:
    std::vector<Token> tokens;
    int position;

public:
    Parser(const std::vector<Token>& t);

    std::vector<std::shared_ptr<Stmt>> parse();

private:
    Token currentToken();
    void advance();

    std::shared_ptr<Stmt> parseStatement();

    std::shared_ptr<Stmt> parseLetStatement();
    std::shared_ptr<Stmt> parsePrintStatement();

    std::shared_ptr<Expr> parseExpression();
    std::shared_ptr<Expr> parseTerm();
    std::shared_ptr<Expr> parseFactor();
};