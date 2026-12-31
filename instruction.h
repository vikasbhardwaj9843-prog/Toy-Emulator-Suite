#ifndef INS_H
#define INS_H

#include "memory.h"
enum class opcode{ //all the operations allowed in the assembly, no real purpose except readability
    HALT, //shut down operation
    NOP, //no operation
    LD, //LD R1 imm loads at address imm and stores value into R1, LD R1 [R2] loads value from memory address in R2 into R1
    MOV, //MOV R1 R2 copies value from R2 into R1, MOV [R1] [R2] copies value from address in R2 into address in R1
    STR, //STR R1 R2 stores the vale of R1 to the memory address in R2
    ADD, //ADD R1 R2 R3 addes R2 and R3 and stores it in R1
    SUB,
    MUL,
    IMUL,
    DIV,
    IDIV,
    SFT,
    CMP,
    NOT,
    AND,
    OR,
    JUMP,
    PUSH,
    POP,
    CALL,
    WFI,
    PRINT
};

class instruction{
    public:
    bool imm_flag;
        
    uint8_t dest;
        
    uint8_t src1;
        
    uint8_t src2;
    uint32_t imm_src;

    void error_instruction();

    instruction(memory& ram, uint32_t pc);

};

#endif