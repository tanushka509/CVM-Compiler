#pragma once
#include <string>
//we use enum class instead of enum because then the values like LET etc are not declared globally and stay in the scope of tokentype
enum class TokenType{
    // Keywords
    LET,
    PRINT,

    // Literals
    IDENTIFIER,
    NUMBER,

    // Operators
    PLUS,
    MINUS,
    STAR,
    SLASH,
    EQUAL,

    // Special
    EOF_TOKEN,
    SEMICOLON
};
struct Token{
    TokenType type;
    std::string value;
    //& is used as reference , so that c++ doesnt make copy of the string v (making copy loss of space ), and uses the string directly
    //const ensures that the string v is not chnaged inside the constructor 
    Token(TokenType t, const std::string& v){
        type=t;value=v;
    }
};
//inline is used so that multiple definations of the same function across various files is allowed;
inline std::string tokenTypeToString(TokenType type) {
    switch(type) {
        case TokenType::LET: return "LET";
        case TokenType::PRINT: return "PRINT";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::NUMBER: return "NUMBER";
        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::STAR: return "STAR";
        case TokenType::SLASH: return "SLASH";
        case TokenType::EQUAL: return "EQUAL";
        case TokenType::EOF_TOKEN: return "EOF";
        default: return "UNKNOWN";
    }
}