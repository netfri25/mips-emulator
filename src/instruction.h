#pragma once

#include <stdint.h>
#include "register.h"


#define INSTRUCTIONS \
    INST(addi,I,0x08,NA) \
    INST(addiu,I,0x09,NA) \
    INST(andi,I,0x0C,NA) \
    INST(beq,I,0x04,NA) \
    INST(blez,I,0x06,NA) \
    INST(bne,I,0x05,NA) \
    INST(bgtz,I,0x07,NA) \
    INST(lb,I,0x20,NA) \
    INST(lbu,I,0x24,NA) \
    INST(lhu,I,0x25,NA) \
    INST(lui,I,0x0F,NA) \
    INST(lw,I,0x23,NA) \
    INST(ori,I,0x0D,NA) \
    INST(sb,I,0x28,NA) \
    INST(sh,I,0x29,NA) \
    INST(slti,I,0x0A,NA) \
    INST(sltiu,I,0x0B,NA) \
    INST(sw,I,0x2B,NA) \
    INST(j,J,0x02,NA) \
    INST(jal,J,0x03,NA) \
    INST(add,R,0x00,0x20) \
    INST(addu,R,0x00,0x21) \
    INST(and,R,0x00,0x24) \
    INST(div,R,0x00,0x1A) \
    INST(divu,R,0x00,0x1B) \
    INST(jalr,R,0x00,0x09) \
    INST(jr,R,0x00,0x08) \
    INST(mfhi,R,0x00,0x10) \
    INST(mthi,R,0x00,0x11) \
    INST(mflo,R,0x00,0x12) \
    INST(mtlo,R,0x00,0x13) \
    INST(mult,R,0x00,0x18) \
    INST(multu,R,0x00,0x19) \
    INST(nor,R,0x00,0x27) \
    INST(xor,R,0x00,0x26) \
    INST(or,R,0x00,0x25) \
    INST(slt,R,0x00,0x2A) \
    INST(sltu,R,0x00,0x2B) \
    INST(sll,R,0x00,0x00) \
    INST(srl,R,0x00,0x02) \
    INST(sra,R,0x00,0x03) \
    INST(sub,R,0x00,0x22) \
    INST(subu,R,0x00,0x23) \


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
    enum Opcode opcode : 6;
    enum RegId rs : 5;
    enum RegId rt : 5;
    uint16_t imm : 16;
} __attribute__((packed));


struct RInst {
    enum Opcode : 6;
    enum RegId rs : 5;
    enum RegId rt : 5;
    enum RegId rd : 5;
    uint16_t shamt : 5;
    enum Funct funct : 6;
} __attribute__((packed));


struct JInst {
    enum Opcode opcode : 6;
    uint32_t address : 26;
} __attribute__((packed));


struct Inst {
    union {
        enum Opcode opcode : 6;
        struct JInst j;
        struct IInst i;
        struct RInst r;
    } __attribute__((packed));
} __attribute__((packed));


bool opcode_is_i(enum Opcode opcode);
bool opcode_is_j(enum Opcode opcode);
bool opcode_is_r(enum Opcode opcode);

int print_inst(struct Inst inst);
