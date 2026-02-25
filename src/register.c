#include "register.h"

const char* get_register_name(enum RegId reg) {
    switch (reg) {
#define REG(_name, _value) case Reg_##_name: return #_name;
REGISTERS
#undef REG
    default: return "<unknown>";
    }
}
