#include "vm.h"

#include <iostream>

VM::VM(const std::vector<Instruction>& instr)
    : instructions(instr),
      instructionPointer(0) {}
void VM::run() {

    while(instructionPointer < instructions.size()) {

        Instruction instr =
            instructions[instructionPointer];
                    switch(instr.opcode) {

            case OpCode::PUSH:
            {
                int value =
                    std::stoi(instr.operand);

                stack.push(value);

                break;
            }
                        case OpCode::ADD:
            {
                int b = stack.top();
                stack.pop();

                int a = stack.top();
                stack.pop();

                stack.push(a + b);

                break;
            }
                        case OpCode::SUB:
            {
                int b = stack.top();
                stack.pop();

                int a = stack.top();
                stack.pop();

                stack.push(a - b);

                break;
            }

            case OpCode::MUL:
            {
                int b = stack.top();
                stack.pop();

                int a = stack.top();
                stack.pop();

                stack.push(a * b);

                break;
            }

            case OpCode::DIV:
            {
                int b = stack.top();
                stack.pop();

                int a = stack.top();
                stack.pop();

                stack.push(a / b);

                break;
            }
                        case OpCode::STORE:
            {
                int value = stack.top();
                stack.pop();

                variables[instr.operand] = value;

                break;
            }
                        case OpCode::LOAD:
            {
                int value =
                    variables[instr.operand];

                stack.push(value);

                break;
            }
                        case OpCode::PRINT:
            {
                int value = stack.top();
                stack.pop();

                std::cout << value << std::endl;

                break;
            }
                        case OpCode::HALT:
            {
                return;
            }
        }
                instructionPointer++;
    }
}