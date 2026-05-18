#pragma once

#include <vector>
#include <memory>

#include "ast.h"
#include "bytecode.h"

class Compiler {
private:
    std::vector<Instruction> instructions;

public:
    std::vector<Instruction> compile(
        const std::vector<std::shared_ptr<Stmt>>& statements
    );

private:
    void compileStatement(std::shared_ptr<Stmt> stmt);

    void compileExpression(std::shared_ptr<Expr> expr);
};