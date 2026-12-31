/*instruction set layout 1bit of immediate argumentflag 2 bit of padding 5 bit of opcode 4 bit for each of three registers arguments and 4 bytes of immediate literal argument*/



#include <iostream>
#include <cstdint>
using namespace std;





const uint8_t register_count = 16; //number of registers in the processor

enum class opcode{ //all the operations allowed in the assembly
    HALT,
    NOP,
    LD, //LD R1 imm loads at address imm and stores value into R1, LD R1 [R2] loads value from memory address in R2 into R1
    MOV, //MOV R1 R2 copies value from R2 into R1, MOV [R1] [R2] copies value from address in R2 into address in R1
    STR,
    ADD,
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


    const uint8_t bios[] = {
        0b10000011, 0b00000000, 0, 0, 0, 15, //MOV R0 15
        0b10000011, 0b00010000, 0, 0, 0, 20, //MOV R1 20
        0b00000101, 0b00100000, 0b00010000, 0, 0, 0, //ADD R2 R0 R1
        0b00010101, 0b00100000, 0, 0, 0, 0 //PRINT R2
    };









class memory{ //defines memory of 100 megabyte
    uint8_t *bytes;
    uint32_t size_megabytes; //in megabytes
    std::size_t size; //in bytes
    uint32_t page_size; //in bytes

    public:
    memory(std::size_t size_of_memory_in_megabytes = 100, uint32_t page_size_in_512_bytes = 512){
        std::size_t size_of_memory_in_bytes = 1024ULL * 1024ULL * size_of_memory_in_megabytes;
        bytes = new uint8_t[size_of_memory_in_bytes];

        size = size_of_memory_in_bytes;
        size_megabytes = size_of_memory_in_megabytes;
        page_size = page_size_in_512_bytes;

        for(int i=0; i < sizeof(bios)/sizeof(bios[0]); i++){ //copies bios into ram
            bytes[i] = bios[i];
        }
    }

    inline uint32_t get_byte(uint32_t address){
        if(address >= size){
            std::cout<<"ERROR::out of bounds memory access"<<std::endl;
        }
        return bytes[address%size]; //memory wrap around as out of bounds memory access is undefined behaviour
       
    }

    inline void store_byte(uint32_t address, uint8_t value){
        if(address >= size){
            std::cout<<"ERROR::out of bounds memory access"<<std::endl;
        }
        bytes[address%size] = value; //memory wrap around as out of bounds memory access is undefined behaviour
       
    }

    void get_info_dump(){
        std::cout<<"Memory size: "<<size_megabytes<<" megabytes"<<std::endl;
        std::cout<<"Page size: "<<page_size<<" bytes"<<std::endl;
        
    }

    uint8_t& operator[](uint32_t index){
        return bytes[index];
    }

    std::size_t capacity(){
        return size;
    }
    memory(const memory&) = delete; 
    
    memory& operator=(const memory&) = delete;

    ~memory(){
        delete[] bytes;
    }
};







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
    class instruction{
        public:
        bool imm_flag;
        
        uint8_t dest;
        
        uint8_t src1;
        
        uint8_t src2;
        uint32_t imm_src;

        void error_instruction(){
            std::cout<<">>>immediate flag: "<<imm_flag;

            std::cout<<" destination register number: "<<static_cast<int>(dest);

            std::cout<<" first source register number: "<<static_cast<int>(src1);

            std::cout<<" second source register number: "<<static_cast<int>(src2);
            std::cout<<" immediate source: "<<imm_src<<std::endl;
        }

        inline instruction(memory& ram, uint32_t pc){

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

    };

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

    processor(){
        pc = 0;
        carry_flag = false;
        zero_flag = false;
        overflow_flag = false;
        for(std::size_t i=0; i<register_count; i++){
            gregister[i] = 0;

        }


        stack_pointer = 0;
        running = true;
        wfi = false;
        branching = false;
    }



    void start(memory& ram);
    
    void execute_halt(instruction& inst, memory& ram){
        running = false;
        std::cout<<"HALT executed"<<std::endl;
        
    }

    void execute_nop(instruction& inst, memory& ram){
        std::cout<<"NOP executed"<<std::endl;
    }

    void execute_ld(instruction& inst, memory& ram){
        if(inst.imm_flag == 1){
            gregister[inst.dest] = ram[inst.imm_src];
        }
        else{
            gregister[inst.dest] = ram[gregister[inst.src1]];
        }
    }

    void execute_mov(instruction& inst, memory& ram){
        if(inst.imm_flag == 1){
            gregister[inst.dest] = inst.imm_src;
        }
        else{
            gregister[inst.dest] = gregister[inst.src1];
        }
    }

    void execute_str(instruction& inst, memory& ram){
        if(inst.imm_flag == 1){
            ram[inst.imm_src] = gregister[inst.src1];
        }
        else{
            ram[gregister[inst.dest]] = gregister[inst.src1];
        }
    }

    void execute_add(instruction& inst, memory& ram){
        if(inst.imm_flag == 1){
            if(0xFFFFFFFF - gregister[inst.src1] < inst.imm_src){
                carry_flag = true;
            } else{
                carry_flag = false;
            }

            
            gregister[inst.dest] = gregister[inst.src1] + inst.imm_src;

            if( ((inst.imm_src & 0x80000000) == (gregister[inst.src1] & 0x80000000)) && ((inst.imm_src & 0x80000000) != (gregister[inst.dest] & 0x80000000))){
                overflow_flag = true;
            } else{
                overflow_flag = false;
            }
        }
        else{
            if(0xFFFFFFFF - gregister[inst.src1] < gregister[inst.src2]){
                carry_flag = true;
            } else{
                carry_flag = false;
            }

            
            gregister[inst.dest] = gregister[inst.src1] + gregister[inst.src2];

            if( ((gregister[inst.src2] & 0x80000000) == (gregister[inst.src1] & 0x80000000)) && ((gregister[inst.src2] & 0x80000000) != (gregister[inst.dest] & 0x80000000))){
                overflow_flag = true;
            } else{
                overflow_flag = false;
            }
        }
    }

    void execute_sub(instruction& inst, memory& ram){
        /*inst.imm_src = ~inst.imm_src + 1; //two's complement of immediate argument?
        execute_add(inst, ram); //subtraction is implemented as addition of two's complement?
        */
    }

    void execute_mul(instruction& inst, memory& ram){}
    void execute_imul(instruction& inst, memory& ram){}
    void execute_div(instruction& inst, memory& ram){}
    void execute_idiv(instruction& inst, memory& ram){}
    void execute_sft(instruction& inst, memory& ram){}
    void execute_cmp(instruction& inst, memory& ram){}
    void execute_not(instruction& inst, memory& ram){}
    void execute_and(instruction& inst, memory& ram){}
    void execute_or(instruction& inst, memory& ram){}
    void execute_jump(instruction& inst, memory& ram){}
    void execute_push(instruction& inst, memory& ram){}
    void execute_pop(instruction& inst, memory& ram){}
    void execute_call(instruction& inst, memory& ram){}
    void execute_wfi(instruction& inst, memory& ram){}
    void execute_print(instruction& inst, memory& ram){
        std::cout<<"Register "<<static_cast<int>(inst.dest)<<" value: "<<gregister[inst.dest]<<std::endl;
    }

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
    memory megabyte_100(100);
    processor bit_32;
    bit_32.start(megabyte_100);
}
