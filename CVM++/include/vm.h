#pragma once

#include <vector>
#include <stack>
#include <unordered_map>

#include "bytecode.h"

class VM {
private:

    std::vector<Instruction> instructions;

    std::stack<int> stack;

    std::unordered_map<std::string, int> variables;

    int instructionPointer;

public:

    VM(const std::vector<Instruction>& instr);

    void run();
};