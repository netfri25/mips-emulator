#pragma once

#include <stdint.h>
#include "register.h"


#define INSTRUCTIONS \
    /* data transfer */ \
    INST(lb,I,0x20,NA) \
    INST(lh,I,0x21,NA) \
    INST(lw,I,0x23,NA) \
    INST(lbu,I,0x24,NA) \
    INST(lhu,I,0x25,NA) \
    INST(sb,I,0x28,NA) \
    INST(sh,I,0x29,NA) \
    INST(sw,I,0x2B,NA) \
    /* arithmetic, logical operation, test and set */ \
    INST(addi,I,0x08,NA) \
    INST(addiu,I,0x09,NA) \
    INST(slti,I,0x0A,NA) \
    INST(sltiu,I,0x0B,NA) \
    INST(andi,I,0x0C,NA) \
    INST(ori,I,0x0D,NA) \
    INST(xori,I,0x0E,NA) \
    INST(lui,I,0x0F,NA) \
    INST(beq,I,0x04,NA) \
    INST(blez,I,0x06,NA) \
    INST(bne,I,0x05,NA) \
    INST(bgtz,I,0x07,NA) \
    /* jumps */ \
    INST(j,J,0x02,NA) \
    INST(jal,J,0x03,NA) \
    /* shift operations */ \
    INST(sll,R,0x00,0x00) \
    INST(srl,R,0x00,0x02) \
    INST(sra,R,0x00,0x03) \
    INST(sllv,R,0x00,0x04) \
    INST(srlv,R,0x00,0x06) \
    INST(srav,R,0x00,0x07) \
    /* multiplication unit instructions */ \
    INST(mfhi,R,0x00,0x10) \
    INST(mthi,R,0x00,0x11) \
    INST(mflo,R,0x00,0x12) \
    INST(mtlo,R,0x00,0x13) \
    INST(mult,R,0x00,0x18) \
    INST(multu,R,0x00,0x19) \
    INST(div,R,0x00,0x1A) \
    INST(divu,R,0x00,0x1B) \
    /* arithmetic, logical operations */ \
    INST(add,R,0x00,0x20) \
    INST(addu,R,0x00,0x21) \
    INST(sub,R,0x00,0x22) \
    INST(subu,R,0x00,0x23) \
    INST(and,R,0x00,0x24) \
    INST(or,R,0x00,0x25) \
    INST(xor,R,0x00,0x26) \
    INST(nor,R,0x00,0x27) \
    /* test set operations */ \
    INST(slt,R,0x00,0x2A) \
    INST(sltu,R,0x00,0x2B) \
    /* jumps, system call */ \
    INST(jr,R,0x00,0x08) \
    INST(jalr,R,0x00,0x09) \
    INST(sysc,R,0x00,0x0c) \


enum Opcode : uint16_t {
    Opcode_R = 0x00,
#define INST_I(_name, _opcode, _funct) Opcode_##_name = _opcode,
#define INST_J(_name, _opcode, _funct) INST_I(_name, _opcode, _funct)
#define INST_R(_name, _opcode, _funct)
#define INST(_name, _type, _opcode, _funct) INST_##_type(_name, _opcode, _funct)
INSTRUCTIONS
#undef INST
#undef INST_R
#undef INST_J
#undef INST_I
};


enum Funct : uint16_t {
#define INST_I(_name, _opcode, _funct)
#define INST_J(_name, _opcode, _funct)
#define INST_R(_name, _opcode, _funct) Funct_##_name = _funct,
#define INST(_name, _type, _opcode, _funct) INST_##_type(_name, _opcode, _funct)
INSTRUCTIONS
#undef INST
#undef INST_R
#undef INST_J
#undef INST_I
};


struct IInst {
    uint16_t imm : 16;
    enum RegId rt : 5;
    enum RegId rs : 5;
    enum Opcode opcode : 6;
} __attribute__((packed));


struct RInst {
    enum Funct funct : 6;
    uint16_t shamt : 5;
    enum RegId rd : 5;
    enum RegId rt : 5;
    enum RegId rs : 5;
    enum Opcode : 6;
} __attribute__((packed));


struct JInst {
    uint32_t address : 26;
    enum Opcode opcode : 6;
} __attribute__((packed));


struct Inst {
    union {
        struct {
            uint32_t : 26;
            enum Opcode opcode : 6;
        };
        struct JInst j;
        struct IInst i;
        struct RInst r;
        uint8_t bytes[4];
    } __attribute__((packed));
} __attribute__((packed));


bool opcode_is_r(enum Opcode opcode);
bool opcode_is_j(enum Opcode opcode);

int print_inst(struct Inst inst);
