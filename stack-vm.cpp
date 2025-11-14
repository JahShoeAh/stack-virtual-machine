#include "stack-vm.h"

// function
stack_vm::stack_vm() {
    memory.reserve(1000000); // reserves 1000000 stores of memory
}

i32 stack_vm::get_type(i32 instruction) {
    i32 type = 0xc0000000; // every 2 characters is one byte
    /* 
     * clear every bit except header, then shift 30 so that 
     * it can be properly represented in binary
     */
    type = (type & instruction) >> 30;
    return type;
}

i32 stack_vm::get_data(i32 instructions) {
    i32 data = 0x3fffffff; // clear first two bits
    data = data & instructions;
    return data;
}

void stack_vm::fetch() {
    program_counter++;
}

void stack_vm::decode() {
    type_r = get_type(memory[program_counter]);
    data_r = get_data(memory[program_counter]);
}

void stack_vm::execute() {
    if (type_r == 0 || type_r == 2) {
        stack_p++; //  grows from addr 0
        memory[stack_p] = data_r;
    } else { 
        do_primitive();
    }
}

void stack_vm::do_primitive() {
    switch (data_r) {
        case 0: // halt
            std::cout << "halt" << std::endl;
            running = 0; // not running anymore
            break;
        case 1: // add
            std::cout << "add " << memory[stack_p - 1] << " " << memory[stack_p] << std::endl;
            memory[stack_p - 1] = memory[stack_p - 1] + memory[stack_p];
            stack_p--;
            break;
    }
}

void stack_vm::run() {
    program_counter -= 1; // we must fetch every time we run, fetch current instruction
    while (running == 1) {
        fetch();
        decode();
        execute();
        std::cout << "top of stack: " << memory[stack_p] << std::endl;
    }
}

void stack_vm::load_program(std::vector<i32> prog) {
    for (i32 i = 0; i < prog.size(); i++) {
        memory[program_counter + i] = prog[i];
    }
} 