#pragma once

#include <stddef.h>
#include <stdint.h>


#define REGISTERS \
    REG(zero,0x00) \
    REG(at,0x01) \
    REG(v0,0x02) \
    REG(v1,0x03) \
    \
    REG(a0,0x04) \
    REG(a1,0x05) \
    REG(a2,0x06) \
    REG(a3,0x07) \
    \
    REG(t0,0x08) \
    REG(t1,0x09) \
    REG(t2,0x0a) \
    REG(t3,0x0b) \
    REG(t4,0x0c) \
    REG(t5,0x0d) \
    REG(t6,0x0e) \
    REG(t7,0x0f) \
    \
    REG(s0,0x10) \
    REG(s1,0x11) \
    REG(s2,0x12) \
    REG(s3,0x13) \
    REG(s4,0x14) \
    REG(s5,0x15) \
    REG(s6,0x16) \
    REG(s7,0x17) \
    \
    REG(t8,0x18) \
    REG(t9,0x19) \
    \
    REG(k0,0x1a) \
    REG(k1,0x1b) \
    \
    REG(gp,0x1c) \
    REG(sp,0x1d) \
    REG(fp,0x1e) \
    REG(ra,0x1f)


#define REGISTERS_COUNT 32


struct Register {
    union {
        uint8_t bytes[4];
        float f32;
        uint32_t u32;
        int32_t i32;
    } as;
};


enum RegId : uint16_t {
#define REG(_name, _value) Reg_##_name = _value,
REGISTERS
#undef REG
};

const char* get_register_name(enum RegId reg);
