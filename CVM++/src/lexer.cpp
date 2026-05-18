#include "lexer.h"
#include<cctype>

Lexer::Lexer(const std::string& input)
    : source(input),position(0){}

char Lexer::currentChar(){
    if(position >=source.length()){return '\0';} 
    return source[position];

}
void Lexer::advance(){position++;}
void Lexer::skipWhitespace(){
    while(isspace(currentChar())){advance();}
}
Token Lexer::readNumber(){
    std::string num;
    while(isdigit(currentChar())){
        num+=currentChar();
        advance();
    }
    return Token(TokenType::NUMBER,num);
}
Token Lexer::readIdentifier(){
    std::string word;

    //isalnum(char) returns true if char = numbers or caharacters, but return flase for +/- or space etc;
    while(isalnum(currentChar())){
        word+=currentChar();
        advance();
    }
   if(word=="let"){
    return Token(TokenType::LET,word);
   } 
   if(word=="print"){
    return Token(TokenType::PRINT,word);
   } 
   return Token(TokenType::IDENTIFIER,word);
}
std::vector<Token> Lexer::tokenize(){
    std::vector<Token> tokens;

    while(currentChar()!='\0'){
        if(isspace(currentChar())){
            skipWhitespace();
            continue;
        }
        if(isdigit(currentChar())){
            tokens.push_back(readNumber());
            continue;
        }
        if(isalnum(currentChar())){
            tokens.push_back(readIdentifier());
            continue;
        }
         switch(currentChar()) {

            case '+':
                tokens.push_back(Token(TokenType::PLUS, "+"));
                break;

            case '-':
                tokens.push_back(Token(TokenType::MINUS, "-"));
                break;

            case '*':
                tokens.push_back(Token(TokenType::STAR, "*"));
                break;

            case '/':
                tokens.push_back(Token(TokenType::SLASH, "/"));
                break;

            case '=':
                tokens.push_back(Token(TokenType::EQUAL, "="));
                break;
            case ';':
                tokens.push_back(
                    Token(TokenType::SEMICOLON, ";")
                );
                advance();
                break;
            default:
                break;
        }

        advance();
    }

    tokens.push_back(Token(TokenType::EOF_TOKEN, ""));

    return tokens;
    }
