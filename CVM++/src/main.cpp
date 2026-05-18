#include<iostream>
#include "token.h"
#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include "vm.h"
#include "compiler.h"
#include <fstream>
#include <sstream>

std::string opcodeToString(OpCode op) {

    switch(op) {

        case OpCode::PUSH: return "PUSH";
        case OpCode::ADD: return "ADD";
        case OpCode::SUB: return "SUB";
        case OpCode::MUL: return "MUL";
        case OpCode::DIV: return "DIV";

        case OpCode::STORE: return "STORE";
        case OpCode::LOAD: return "LOAD";

        case OpCode::PRINT: return "PRINT";

        case OpCode::HALT: return "HALT";
    }

    return "";
}
void printIndent(int n) {

    for(int i = 0; i < n; i++)
        std::cout << "  ";
}
void printExpr(
    std::shared_ptr<Expr> expr,
    int indent
) {

    if(auto num =
        std::dynamic_pointer_cast<NumberExpr>(expr))
    {
        printIndent(indent);

        std::cout
            << "NumberExpr("
            << num->value
            << ")\n";

        return;
    }

    if(auto var =
        std::dynamic_pointer_cast<Variable>(expr))
    {
        printIndent(indent);

        std::cout
            << "VariableExpr("
            << var->name
            << ")\n";

        return;
    }

    if(auto bin =
        std::dynamic_pointer_cast<BinaryExpr>(expr))
    {
        printIndent(indent);

        std::cout
            << "BinaryExpr("
            << bin->op
            << ")\n";

        printExpr(bin->left, indent + 1);

        printExpr(bin->right, indent + 1);

        return;
    }
}
void printStmt(
    std::shared_ptr<Stmt> stmt
) {

    if(auto letStmt =
        std::dynamic_pointer_cast<LetStmt>(stmt))
    {
        std::cout
            << "LetStmt\n";

        std::cout
            << "  Variable: "
            << letStmt->name
            << std::endl;

        printExpr(letStmt->value, 1);

        return;
    }

    if(auto printStmt =
        std::dynamic_pointer_cast<PrintStmt>(stmt))
    {
        std::cout
            << "PrintStmt\n";

        printExpr(
            printStmt->expression,
            1
        );

        return;
    }
}
int main(){

std::ifstream file("E:/CVM++/tests/overall_showcase_test.cvm");

std::stringstream buffer;

buffer << file.rdbuf();

std::string code = buffer.str();

Lexer lexer(code);
auto tokens = lexer.tokenize();

Parser parser(tokens);

auto ast = parser.parse();

std::cout << "\nAST:\n";

for(auto stmt : ast) {
    printStmt(stmt);
}

Compiler compiler;

auto bytecode = compiler.compile(ast);

VM vm(bytecode);

std::cout << "\nBYTECODE:\n";

for(const auto& instr : bytecode) {

    std::cout
        << opcodeToString(instr.opcode)
        << " "
        << instr.operand
        << std::endl;
}


std::cout<<"\nVM OUTPUT::\n"<<std::endl;
vm.run();
}