#pragma once

#include <vector>
#include <string>

enum class OpCode {
    PUSH,
    ADD,
    SUB,
    MUL,
    DIV,

    STORE,
    LOAD,

    PRINT,

    HALT
};
struct Instruction {

    OpCode opcode;

    std::string operand;

    Instruction(
        OpCode op,
        const std::string& val = ""
    )
        : opcode(op), operand(val) {}
};