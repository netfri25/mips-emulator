#pragma once

#include "register.h"
#include "instruction.h"

#include <stdint.h>


struct Cpu {
    struct Register registers[REGISTERS_COUNT];

    // registers used in operations such as multiplication and division, where the
    // result may be longer than 32 bits. there are special instructions for moving
    // data to and from these registes
    union {
        struct {
            struct Register lo;
            struct Register hi;
        };

        uint64_t as_u64;
        int64_t as_i64;
    } hilo;

    // program counter
    struct Register pc;

    uint8_t* memory;
};


// initialize the CPU
void cpu_init(struct Cpu* self, uint8_t* memory);

// execute an instruction
void cpu_execute(struct Cpu* self, struct Inst inst);
