#include <stdio.h>


#include "instruction.h"


int main(void) {
    struct Inst inst_i = {
        .i = {
            .opcode = Opcode_lhu,
            .rs = Reg_a0,
            .rt = Reg_a1,
            .imm = 0x1234,
        },
    };
    print_inst(inst_i);
    putchar('\n');

    struct Inst inst_r = {
        .opcode = Opcode_R,
        .r = {
            .rd = Reg_a0,
            .rs = Reg_a1,
            .rt = Reg_a2,
            .funct = Funct_xor,
        }
    };
    print_inst(inst_r);
    putchar('\n');

    struct Inst inst_j = {
        .j = (struct JInst) {
            .opcode = Opcode_jal,
            .address = 0x1234567,
        }
    };
    print_inst(inst_j);
    putchar('\n');

    return 0;
}
