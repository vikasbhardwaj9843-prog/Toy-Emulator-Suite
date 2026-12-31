#include <iostream>
#include <cstdint>
#include "instruction.h"



void instruction::error_instruction(){
        std::cout<<">>>immediate flag: "<<imm_flag;

        std::cout<<" destination register number: "<<static_cast<int>(dest);

        std::cout<<" first source register number: "<<static_cast<int>(src1);

        std::cout<<" second source register number: "<<static_cast<int>(src2);
        std::cout<<" immediate source: "<<imm_src<<std::endl;
}

instruction::instruction(memory& ram, uint32_t pc){

    imm_flag = static_cast<bool>(ram[pc] & 0b10000000); //first bit of the opcode is the immediate flag
    pc++;
            
    dest = (ram[pc] & 0b11110000)>>4; //first 4 bits of next byte is the destination register number

    if(dest >= register_count){
        std::cout<<"ERROR::out of bounds register access"<<std::endl;
        dest = dest%register_count;  //wrap around to avoid out of bounds register access as out of bounds register access is undefined behaviour
        error_instruction();
    }
            
    src1 = ram[pc] & 0b00001111; //last 4 bits of byte is the first source register number

    if(src1 >= register_count){
        std::cout<<"ERROR::out of bounds register access"<<std::endl;
        src1 = src1%register_count;  
        error_instruction();
    }

    pc++;
        
    if(imm_flag == 0){
        src2 = (ram[pc] & 0b11110000)>>4; //first 4 bits of next byte is the second source register number
        if(src2 >= register_count){
            std::cout<<"ERROR::out of bounds register access"<<std::endl;
            src2 = src2%register_count;  
            error_instruction();
        }

    }
    else{
        imm_src = 0;
        for(int i = 0; i<4; i++){
            imm_src = (imm_src<<8) | static_cast<uint32_t>(ram[pc]);
            pc++;
        }
    }
}



