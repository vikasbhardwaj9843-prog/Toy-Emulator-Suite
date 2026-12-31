#ifndef MEMORY_H
#define MEMORY_H

#include <cstdint>
#include "globals.h"

class memory{ //defines memory of 100 megabyte
    uint8_t *bytes;
    uint32_t size_megabytes; //in megabytes
    std::size_t size; //in bytes
    uint32_t page_size; //in bytes

    public:
    memory(uint8_t *bios, std::size_t bios_size, std::size_t size_of_memory_in_megabytes = 100, uint32_t page_size_in_512_bytes = 512);

    uint8_t& operator[](uint32_t index){
        return bytes[index%size];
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

#endif