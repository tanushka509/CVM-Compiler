#include "compiler.h"

std::vector<Instruction> Compiler::compile(
    const std::vector<std::shared_ptr<Stmt>>& statements
) {

    for(auto stmt : statements) {
        compileStatement(stmt);
    }

    instructions.push_back(
        Instruction(OpCode::HALT)
    );

    return instructions;
}
void Compiler::compileExpression(
    std::shared_ptr<Expr> expr
) {
        if(auto num =
        std::dynamic_pointer_cast<NumberExpr>(expr))
    {
        instructions.push_back(
            Instruction(
                OpCode::PUSH,
                std::to_string(num->value)
            )
        );

        return;
    }
        if(auto var =
        std::dynamic_pointer_cast<Variable>(expr))
    {
        instructions.push_back(
            Instruction(
                OpCode::LOAD,
                var->name
            )
        );

        return;
    }
        if(auto bin =
        std::dynamic_pointer_cast<BinaryExpr>(expr))
    {
               compileExpression(bin->left); 
                compileExpression(bin->right);
                        if(bin->op == "+")
            instructions.push_back(
                Instruction(OpCode::ADD)
            );

        else if(bin->op == "-")
            instructions.push_back(
                Instruction(OpCode::SUB)
            );

        else if(bin->op == "*")
            instructions.push_back(
                Instruction(OpCode::MUL)
            );

        else if(bin->op == "/")
            instructions.push_back(
                Instruction(OpCode::DIV)
            );
                }
}
void Compiler::compileStatement(
    std::shared_ptr<Stmt> stmt
) {
        if(auto letStmt =
        std::dynamic_pointer_cast<LetStmt>(stmt))
    {
        compileExpression(letStmt->value);

        instructions.push_back(
            Instruction(
                OpCode::STORE,
                letStmt->name
            )
        );

        return;
    }
        if(auto printStmt =
        std::dynamic_pointer_cast<PrintStmt>(stmt))
    {
        compileExpression(printStmt->expression);

        instructions.push_back(
            Instruction(OpCode::PRINT)
        );

        return;
    }
}