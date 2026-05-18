#pragma once

#include<string>
#include<vector>
#include "token.h"

class Lexer{
    private:
    std::string source;
    int position;

public:
    Lexer(const std::string& input);

    std::vector<Token> tokenize();

private:
    char currentChar();
    void advance();
    void skipWhitespace();

    Token readNumber();
    Token readIdentifier();

};