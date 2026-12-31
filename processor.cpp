/*instruction set layout 1bit of immediate argumentflag 2 bit of padding 5 bit of opcode 4 bit for each of three registers arguments and 4 bytes of immediate literal argument*/



#include <iostream>
#include <cstdint>
#include "globals.h"
#include "memory"
#include "instruction.h"
#include "processor.h"


memory::memory(uint8_t *bios, std::size_t bios_size, std::size_t size_of_memory_in_megabytes, uint32_t page_size_in_512_bytes){
    std::size_t size_of_memory_in_bytes = 1024ULL * 1024ULL * size_of_memory_in_megabytes;
    bytes = new uint8_t[size_of_memory_in_bytes];

    size = size_of_memory_in_bytes;
    size_megabytes = size_of_memory_in_megabytes;
    page_size = page_size_in_512_bytes;

    for(int i=0; i < bios_size; i++){ //copies bios into ram
        bytes[i] = bios[i];
    }
}

processor::processor(){
    
    for(int i = 0; i < register_count; i++){
        gregister[i] = 0;
    }

    pc = 0;
    stack_pointer = 0;

    carry_flag = false;
    zero_flag = false;
    overflow_flag = false;
    running = true;
    wfi = false;
    branching = false;
}


void processor::execute_halt(instruction& inst, memory& ram){
    running = false;
    std::cout<<"HALT executed"<<std::endl;
    
}

void processor::execute_nop(instruction& inst, memory& ram){
    std::cout<<"NOP executed"<<std::endl;
}

void processor::execute_ld(instruction& inst, memory& ram){
    gregister[inst.dest] = (inst.imm_flag) ? ram[inst.imm_src] : ram[gregister[inst.src1]];
}

void processor::execute_mov(instruction& inst, memory& ram){
    gregister[inst.dest] = inst.imm_flag ? inst.imm_src : gregister[inst.src1];
}

void processor::execute_str(instruction& inst, memory& ram){
    if(inst.imm_flag == 1){
        ram[inst.imm_src] = gregister[inst.dest]; //destination and sources are flipped gor store operation
    }
    else{
        ram[gregister[inst.src1]] = gregister[inst.dest];
    }
}

void processor::execute_add(instruction& inst, memory& ram){
    uint32_t operand2 = inst.imm_flag? inst.imm_src : gregister[inst.src2];

    carry_flag = (0xFFFFFFFF - gregister[inst.src1] < operand2) ? true : false;    
    gregister[inst.dest] = gregister[inst.src1] + operand2;
    overflow_flag = ( ((operand2 & 0x80000000) == (gregister[inst.src1] & 0x80000000)) && ((operand2 & 0x80000000) != (gregister[inst.dest] & 0x80000000))) ? true : false;

}

void processor::execute_sub(instruction& inst, memory& ram){
    uint32_t operand2 = inst.imm_flag? inst.imm_src : inst.src2;
    //work in progress
    
    
}

void processor::execute_mul(instruction& inst, memory& ram){}
void processor::execute_imul(instruction& inst, memory& ram){}
void processor::execute_div(instruction& inst, memory& ram){}
void processor::execute_idiv(instruction& inst, memory& ram){}
void processor::execute_sft(instruction& inst, memory& ram){}
void processor::execute_cmp(instruction& inst, memory& ram){}
void processor::execute_not(instruction& inst, memory& ram){}
void processor::execute_and(instruction& inst, memory& ram){}
void processor::execute_or(instruction& inst, memory& ram){}
void processor::execute_jump(instruction& inst, memory& ram){}
void processor::execute_push(instruction& inst, memory& ram){}
void processor::execute_pop(instruction& inst, memory& ram){}
void processor::execute_call(instruction& inst, memory& ram){}
void processor::execute_wfi(instruction& inst, memory& ram){}

void processor::execute_print(instruction& inst, memory& ram){
    std::cout<<"Register "<<static_cast<int>(inst.dest)<<" value: "<<gregister[inst.dest]<<std::endl;
}




void processor::start(memory& ram){


    while(running == true){
        branching = false;
        instruction current_instruction(ram, pc);

        uint8_t op = ram[pc] & 0b00011111; //get the opcode from the instruction and use it to call executing functiom
        if(op >= sizeof(get_op)/sizeof(get_op[0])){
            std::cout<<"ERROR::out of bounds opcode access"<<std::endl;
            op = 0; //wrap around to HALT if opcode is out of bounds as out of bounds memory access is undefined behaviour
        } 
        

        ( this ->* get_op[op].execute )(current_instruction, ram);


        if(running == true && branching == false) pc += 6; //increment program counter by 6 bytes as each instruction is 6 bytes long

        if(pc >= ram.capacity()){
            std::cout<<"ERROR::out of bounds memory access"<<std::endl;
            ( this ->* get_op[0].execute )(current_instruction, ram); //halt if pc is out of bounds as out of bounds memory access is undefined behaviour
        }
    }
}

int main(){
    uint8_t bios[] = {
        0b10000011, 0b00000000, 0, 0, 0, 15, //MOV R0 15
        0b10000011, 0b00010000, 0, 0, 0, 20, //MOV R1 20
        0b00000101, 0b00100000, 0b00010000, 0, 0, 0, //ADD R2 R0 R1
        0b00010101, 0b00100000, 0, 0, 0, 0, //PRINT R2
        0, 0, 0, 0, 0, 0 //HALT
    };
    memory megabyte_100(bios, sizeof(bios)/sizeof(bios[0]), 100);
    processor bit_32;
    bit_32.start(megabyte_100);
}
