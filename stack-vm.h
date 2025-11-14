#ifndef STACK_VM_H //if not defined
#define STACK_VM_H

#include <iostream>
#include <vector>

// typedef
typedef int32_t i32; // signed int 32 bit

class stack_vm {
    i32 program_counter = 100; // set to addr 100
    i32 stack_p = 0; // stack pointer
    std::vector<i32> memory;
    i32 type_r = 0; // type register
    i32 data_r = 0; // data register 
    i32 running = 1;

    // private functions
    i32 get_type(i32 instruction);
    i32 get_data(i32 instruction);

    // cpu operations
    void fetch();
    void decode();
    void execute();
    // basic execution function
    void do_primitive();

    public:
    // public functions
    stack_vm();
    void run(); // run machine
    void load_program(std::vector<i32> prog); // init memory
};

#endif