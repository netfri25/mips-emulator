#include "instruction.h"
#include "register.h"

#include <assert.h>
#include <stdio.h>

bool opcode_is_i(enum Opcode opcode) {
    return !opcode_is_r(opcode) && !opcode_is_j(opcode);
}

bool opcode_is_j(enum Opcode opcode) {
    return opcode == Opcode_j || opcode == Opcode_jal;
}

bool opcode_is_r(enum Opcode opcode) {
    return opcode == Opcode_R;
}

static inline int print_r_inst(struct RInst inst) {
    const char* funct_name;
    switch (inst.funct) {
#define INST_I(_name, _opcode, _funct)
#define INST_J(_name, _opcode, _funct)
#define INST_R(_name, _opcode, _funct) case Funct_##_name: funct_name = #_name; break;
#define INST(_name, _type, _opcode, _funct) INST_##_type(_name, _opcode, _funct)
INSTRUCTIONS
#undef INST
#undef INST_R
#undef INST_J
#undef INST_I
    default: assert(false && "unknown RInst.funct");
    }

    const char* rd = get_register_name(inst.rd);
    const char* rs = get_register_name(inst.rs);
    const char* rt = get_register_name(inst.rt);
    return printf("%s $%s, $%s, $%s", funct_name, rd, rs, rt);
}

static inline int print_j_inst(struct JInst inst) {
    const char* opcode_name;
    switch (inst.opcode) {
    case Opcode_j: opcode_name = "j"; break;
    case Opcode_jal: opcode_name = "jal"; break;
    default: assert(false && "unknown JInst.opcode");
    }

    return printf("%s 0x%07x", opcode_name, inst.address);
}

static inline int print_i_inst(struct IInst inst) {
    const char* opcode_name;
    switch (inst.opcode) {
#define INST_I(_name, _opcode, _funct) case Opcode_##_name: opcode_name = #_name; break;
#define INST_J(_name, _opcode, _funct)
#define INST_R(_name, _opcode, _funct)
#define INST(_name, _type, _opcode, _funct) INST_##_type(_name, _opcode, _funct)
INSTRUCTIONS
#undef INST
#undef INST_R
#undef INST_J
#undef INST_I
    default: assert(false && "unknown IInst.opcode");
    }

    const char* rs = get_register_name(inst.rs);
    const char* rt = get_register_name(inst.rt);

    return printf("%s $%s, $%s, 0x%04x", opcode_name, rs, rt, inst.imm);
}

int print_inst(struct Inst inst) {
    if (opcode_is_r(inst.opcode))  return print_r_inst(inst.r);
    if (opcode_is_j(inst.opcode))  return print_j_inst(inst.j);
    else                           return print_i_inst(inst.i);
}
