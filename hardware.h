#ifndef HARDWARE_H
#define HARDWARE_H

#include <cstdint>
#include "globals.h"
#include "memory"
#include "instruction.h"






class processor{ //32 bit processor with 16 general purpose registers, program counter and stack pointer
  uint32_t gregister[register_count];
  uint32_t pc;
  uint32_t stack_pointer;

  bool carry_flag;
  bool zero_flag;
  bool overflow_flag;
  bool running;
  bool wfi;
  bool branching;
  

  public:

    typedef void (processor::*op_func)(instruction&, memory&);
    class operations{
        public:
            opcode mnemonic;
            op_func execute;

            operations(opcode m, op_func f){
                mnemonic = m;
                execute = f;
            };
    };

    static const operations get_op[]; //function pointer table

    processor();
    void start(memory& ram);
    
    void execute_halt(instruction& inst, memory& ram);
    void execute_nop(instruction& inst, memory& ram);
    void execute_ld(instruction& inst, memory& ram);
    void execute_mov(instruction& inst, memory& ram);
    void execute_str(instruction& inst, memory& ram);
    void execute_add(instruction& inst, memory& ram); //implemented till here

    void execute_sub(instruction& inst, memory& ram);
    void execute_mul(instruction& inst, memory& ram);
    void execute_imul(instruction& inst, memory& ram);
    void execute_div(instruction& inst, memory& ram);
    void execute_idiv(instruction& inst, memory& ram);
    void execute_sft(instruction& inst, memory& ram);
    void execute_cmp(instruction& inst, memory& ram);
    void execute_not(instruction& inst, memory& ram);
    void execute_and(instruction& inst, memory& ram);
    void execute_or(instruction& inst, memory& ram);
    void execute_jump(instruction& inst, memory& ram);
    void execute_push(instruction& inst, memory& ram);
    void execute_pop(instruction& inst, memory& ram);
    void execute_call(instruction& inst, memory& ram);
    void execute_wfi(instruction& inst, memory& ram);
    void execute_print(instruction& inst, memory& ram);

};

const processor::operations processor::get_op[] = {
    {opcode::HALT, &processor::execute_halt}, //0
    {opcode::NOP, &processor::execute_nop},
    {opcode::LD, &processor::execute_ld},
    {opcode::MOV, &processor::execute_mov},
    {opcode::STR, &processor::execute_str},
    {opcode::ADD, &processor::execute_add}, //5
    {opcode::SUB, &processor::execute_sub},
    {opcode::MUL, &processor::execute_mul},
    {opcode::IMUL, &processor::execute_imul},
    {opcode::DIV, &processor::execute_div},
    {opcode::IDIV, &processor::execute_idiv}, //10
    {opcode::SFT, &processor::execute_sft},
    {opcode::CMP, &processor::execute_cmp},
    {opcode::NOT, &processor::execute_not},
    {opcode::AND, &processor::execute_and},
    {opcode::OR, &processor::execute_or}, //15
    {opcode::JUMP, &processor::execute_jump},
    {opcode::PUSH, &processor::execute_push},
    {opcode::POP, &processor::execute_pop},
    {opcode::CALL, &processor::execute_call},
    {opcode::WFI, &processor::execute_wfi}, //20
    {opcode::PRINT, &processor::execute_print}

};

#endif