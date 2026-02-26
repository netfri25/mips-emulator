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

    // the next instruction to execute. see `cpu_fetch()` for why this exists.
    struct Inst next_inst;
};


// initialize the CPU
void cpu_init(struct Cpu* self, uint8_t* memory, uint32_t memory_size);

// fetch an instruction. increments PC
// this doesn't actually return the current instruction, but the instruction that was fetched before it.
// this is so that there will be a delay of one instruction between fetching and executing, so that jump instructions
// will behave correctly and the one instruction after a jump instruction will be executed
struct Inst cpu_fetch(struct Cpu* self);

// execute an instruction
void cpu_execute(struct Cpu* self, struct Inst inst);
