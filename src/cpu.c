#include "cpu.h"
#include "instruction.h"
#include "register.h"

#include <string.h>
#include <assert.h>


void cpu_init(struct Cpu* self, uint8_t* memory, uint32_t memory_size) {
    memset(self, 0, sizeof *self);
    self->memory = memory;
    self->registers[Reg_sp].as.u32 = memory_size - 4;
}


static inline int32_t sign_extend(uint16_t imm) {
    return (int32_t) *(int16_t*) &imm;
}

static inline uint8_t* cpu_memory_at(struct Cpu* cpu, struct Register* ptr, uint16_t offset) {
    int32_t index = ptr->as.i32 + sign_extend(offset);
    return cpu->memory + index;
}

static inline void cpu_jump_offset(struct Cpu* cpu, uint16_t imm) {
    cpu->pc.as.i32 += (sign_extend(imm) << 2) - 4;
}


#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#define R_INST(_name) static inline void cpu_execute_R_##_name(struct Cpu* cpu, struct Register* rs, struct Register* rt, struct Register* rd, struct RInst inst)
#define J_INST(_name) static inline void cpu_execute_J_##_name(struct Cpu* cpu, struct JInst inst)
#define I_INST(_name) static inline void cpu_execute_I_##_name(struct Cpu* cpu, struct Register* rs, struct Register* rt, struct IInst inst)

// TODO: CPU exceptions


R_INST(add) {
    rd->as.i32 = rs->as.i32 + rt->as.i32;
}

R_INST(addu) {
    rd->as.u32 = rs->as.u32 + rt->as.u32;
}

R_INST(and) {
    rd->as.u32 = rs->as.u32 & rt->as.u32;
}

R_INST(div) {
    cpu->hilo.lo.as.i32 = rs->as.i32 / rt->as.i32;
    cpu->hilo.hi.as.i32 = rs->as.i32 % rt->as.i32;
}

R_INST(divu) {
    cpu->hilo.lo.as.u32 = rs->as.u32 / rt->as.u32;
    cpu->hilo.hi.as.u32 = rs->as.u32 % rt->as.u32;
}

R_INST(jalr) {
    rd->as.u32 = cpu->pc.as.u32 + 4;
    cpu->pc = *rs;
}

R_INST(jr) {
    cpu->pc = *rs;
}

R_INST(mfhi) {
    rd->as.u32 = cpu->hilo.hi.as.u32;
}

R_INST(mthi) {
    cpu->hilo.hi.as.u32 = rs->as.u32;
}

R_INST(mflo) {
    rd->as.u32 = cpu->hilo.lo.as.u32;
}

R_INST(mtlo) {
    cpu->hilo.lo.as.u32 = rs->as.u32;
}

R_INST(mult) {
    cpu->hilo.as_u64 = (uint64_t) rs->as.u32 * (uint64_t) rt->as.u32;
}

R_INST(multu) {
    cpu->hilo.as_i64 = (int64_t) rs->as.i32 * (int64_t) rt->as.i32;
}

R_INST(nor) {
    rd->as.u32 = ~(rs->as.u32 | rt->as.u32);
}

R_INST(xor) {
    rd->as.u32 = rs->as.u32 ^ rt->as.u32;
}

R_INST(or) {
    rd->as.u32 = rs->as.u32 | rt->as.u32;
}

R_INST(slt) {
    rd->as.i32 = rs->as.i32 < rt->as.i32;
}

R_INST(sltu) {
    rd->as.u32 = rs->as.u32 < rt->as.u32;
}

R_INST(sll) {
    rd->as.u32 = rt->as.u32 << inst.shamt;
}

R_INST(sllv) {
    rd->as.u32 = rt->as.u32 << rs->as.u32;
}

R_INST(srl) {
    rd->as.u32 = rt->as.u32 >> inst.shamt;
}

R_INST(srlv) {
    rd->as.u32 = rt->as.u32 >> rs->as.u32;
}

R_INST(sra) {
    rd->as.i32 = rt->as.i32 >> inst.shamt;
}

R_INST(srav) {
    rd->as.i32 = rt->as.i32 >> rs->as.u32;
}

R_INST(sub) {
    rd->as.i32 = rs->as.i32 - rt->as.i32;
}

R_INST(subu) {
    rd->as.u32 = rs->as.u32 - rt->as.u32;
}

R_INST(sysc) {
    assert(false && "todo");
}



J_INST(j) {
    cpu->pc.as.u32 = (cpu->pc.as.u32 & 0xf0000000) | inst.address << 2;
}

J_INST(jal) {
    cpu->registers[Reg_ra] = cpu->pc;
    cpu->pc.as.u32 = (cpu->pc.as.u32 & 0xf0000000) | inst.address << 2;
}



I_INST(addi) {
    rt->as.i32 = rs->as.i32 + sign_extend(inst.imm);
}

I_INST(addiu) {
    rt->as.i32 = rs->as.i32 + sign_extend(inst.imm);
}

I_INST(andi) {
    rt->as.u32 = rs->as.u32 & inst.imm;
}

I_INST(beq) {
    // PC is already incremented by 4, so if jump then undo the increment
    if (rs->as.u32 == rt->as.u32) cpu_jump_offset(cpu, inst.imm);
}

I_INST(blez) {
    // PC is already incremented by 4, so if jump then undo the increment
    if (rs->as.i32 <= 0) cpu_jump_offset(cpu, inst.imm);
}

I_INST(bne) {
    // PC is already incremented by 4, so if jump then undo the increment
    if (rs->as.u32 != rt->as.u32) cpu_jump_offset(cpu, inst.imm);
}

I_INST(bgtz) {
    // PC is already incremented by 4, so if jump then undo the increment
    if (rs->as.i32 > 0) cpu_jump_offset(cpu, inst.imm);
}

I_INST(lb) {
    rt->as.i32 = *(int8_t*)cpu_memory_at(cpu, rs, inst.imm);
}

I_INST(lbu) {
    rt->as.u32 = (uint32_t) *(uint8_t*)cpu_memory_at(cpu, rs, inst.imm) << 24;
}

I_INST(lhu) {
    rt->as.u32 = (uint32_t) *(uint16_t*)cpu_memory_at(cpu, rs, inst.imm) << 16;
}

I_INST(lui) {
    rt->as.u32 = (uint32_t)inst.imm << 16;
}

I_INST(lw) {
    rt->as.u32 = *(uint32_t*)cpu_memory_at(cpu, rs, inst.imm);
}

I_INST(lh) {
    rt->as.u32 = *(uint16_t*)cpu_memory_at(cpu, rs, inst.imm);
}

I_INST(ori) {
    rt->as.u32 = rs->as.u32 | inst.imm;
}

I_INST(xori) {
    rt->as.u32 = rs->as.u32 ^ inst.imm;
}

I_INST(sb) {
    *(uint8_t*)cpu_memory_at(cpu, rs, inst.imm) = rt->as.u32;
}

I_INST(sh) {
    *(uint16_t*)cpu_memory_at(cpu, rs, inst.imm) = rt->as.u32;
}

I_INST(slti) {
    uint16_t imm = inst.imm;
    rt->as.u32 = rs->as.i32 < (int32_t) *(int16_t*)&imm;
}

I_INST(sltiu) {
    rt->as.u32 = rs->as.u32 < (uint32_t) inst.imm;
}

I_INST(sw) {
    *(uint32_t*)cpu_memory_at(cpu, rs, inst.imm) = rt->as.u32;
}


#undef I_INST
#undef J_INST
#undef R_INST
#pragma GCC diagnostic pop

static inline void cpu_execute_r(struct Cpu* self, struct RInst inst) {
    struct Register zero = {0};
    struct Register* rs = inst.rs == Reg_zero ? &zero : &self->registers[inst.rs];
    struct Register* rt = inst.rt == Reg_zero ? &zero : &self->registers[inst.rt];
    struct Register* rd = inst.rd == Reg_zero ? &zero : &self->registers[inst.rd];

    switch (inst.funct) {
#define INST_I(_name, _opcode, _funct)
#define INST_J(_name, _opcode, _funct)
#define INST_R(_name, _opcode, _funct) case Funct_##_name: cpu_execute_R_##_name(self, rs, rt, rd, inst); break;
#define INST(_name, _type, _opcode, _funct) INST_##_type(_name, _opcode, _funct)
INSTRUCTIONS
#undef INST
#undef INST_R
#undef INST_J
#undef INST_I
    default: assert(false && "invalid R instruction");
    }
}

static inline void cpu_execute_j(struct Cpu* self, struct JInst inst) {
    switch (inst.opcode) {
    case Opcode_j: cpu_execute_J_j(self, inst); break;
    case Opcode_jal: cpu_execute_J_jal(self, inst); break;
    default: assert(false && "invalid J instruction");
    }
}

static inline void cpu_execute_i(struct Cpu* self, struct IInst inst) {
    struct Register zero = {0};
    struct Register* rs = inst.rs == Reg_zero ? &zero : &self->registers[inst.rs];
    struct Register* rt = inst.rt == Reg_zero ? &zero : &self->registers[inst.rt];

    switch (inst.opcode) {
#define INST_I(_name, _opcode, _funct) case Opcode_##_name: cpu_execute_I_##_name(self, rs, rt, inst); break;
#define INST_J(_name, _opcode, _funct)
#define INST_R(_name, _opcode, _funct)
#define INST(_name, _type, _opcode, _funct) INST_##_type(_name, _opcode, _funct)
INSTRUCTIONS
#undef INST
#undef INST_R
#undef INST_J
#undef INST_I
    default: assert(false && "invalid I instruction");
    }
}

struct Inst cpu_fetch(struct Cpu* self) {
    struct Inst const inst = self->next_inst;

    void* inst_ptr = self->memory + self->pc.as.u32;
    self->next_inst = *(struct Inst*) inst_ptr;
    self->pc.as.u32 += 4;

    return inst;
}

void cpu_execute(struct Cpu* self, struct Inst inst) {
    if (opcode_is_r(inst.opcode))       cpu_execute_r(self, inst.r);
    else if (opcode_is_j(inst.opcode))  cpu_execute_j(self, inst.j);
    else                                cpu_execute_i(self, inst.i);
}
