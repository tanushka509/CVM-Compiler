#include "parser.h"


Parser::Parser(const std::vector<Token>& t)
    : tokens(t), position(0) {}
Token Parser::currentToken() {
    return tokens[position];
}
void Parser::advance() {
    position++;
}
std::shared_ptr<Expr> Parser::parseFactor() {

    Token token = currentToken();

    if(token.type == TokenType::NUMBER) {

        advance();

        return std::make_shared<NumberExpr>(
            std::stoi(token.value)
        );
    }

    if(token.type == TokenType::IDENTIFIER) {

        advance();

        return std::make_shared<Variable>(
            token.value
        );
    }

    return nullptr;
}
std::shared_ptr<Expr> Parser::parseTerm() {

    auto left = parseFactor();

    while(
        currentToken().type == TokenType::STAR ||
        currentToken().type == TokenType::SLASH
    ) {

        Token op = currentToken();

        advance();

        auto right = parseFactor();

        left = std::make_shared<BinaryExpr>(
            op.value,
            left,
            right
        );
    }

    return left;
}
std::shared_ptr<Expr> Parser::parseExpression() {

    auto left = parseTerm();

    while(
        currentToken().type == TokenType::PLUS ||
        currentToken().type == TokenType::MINUS
    ) {

        Token op = currentToken();

        advance();

        auto right = parseTerm();

        left = std::make_shared<BinaryExpr>(
            op.value,
            left,
            right
        );
    }

    return left;
}
std::shared_ptr<Stmt> Parser::parsePrintStatement() {

    advance();

    auto expr = parseExpression();

    return std::make_shared<PrintStmt>(expr);
}
std::shared_ptr<Stmt> Parser::parseLetStatement() {

    advance();

    Token name = currentToken();

    advance();

    advance();

    auto value = parseExpression();

    return std::make_shared<LetStmt>(
        name.value,
        value
    );
}
std::shared_ptr<Stmt> Parser::parseStatement() {

    if(currentToken().type == TokenType::LET)
        return parseLetStatement();

    if(currentToken().type == TokenType::PRINT)
        return parsePrintStatement();
    if(currentToken().type == TokenType::SEMICOLON)
    advance();

    return nullptr;
}
std::vector<std::shared_ptr<Stmt>> Parser::parse() {

    std::vector<std::shared_ptr<Stmt>> statements;

    while(currentToken().type != TokenType::EOF_TOKEN) {

        statements.push_back(
            parseStatement()
        );
    }

    return statements;
}