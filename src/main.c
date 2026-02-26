#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "cpu.h"
#include "instruction.h"


#define KB 1024
#define MB (1024*KB)
#define MEMORY_SIZE (1*MB)

char* shift_args(int* argc, char*** argv) {
    if (*argc <= 0) return NULL;
    char* arg = **argv;
    *argv += 1;
    *argc -= 1;
    return arg;
}

bool read_file(char* path, uint8_t* target, size_t amount) {
    FILE* file = fopen(path, "rb");
    if (NULL == file) {
        fprintf(stderr, "unable to open %s: %s", path, strerror(errno));
        return false;
    }

    fread(target, amount, 1, file);

    fclose(file);
    return true;
}

int main(int argc, char** argv) {
    char* program_name = shift_args(&argc, &argv);
    char* path = shift_args(&argc, &argv);

    if (path == NULL || argc != 0) {
        fprintf(stderr, "usage: %s <program.bin>\n", program_name);
        return 1;
    }

    uint8_t* memory = calloc(MEMORY_SIZE, sizeof *memory);
    if (!read_file(path, memory, MEMORY_SIZE)) {
        free(memory);
        return 1;
    }

    struct Cpu* cpu = malloc(sizeof *cpu);
    cpu_init(cpu, memory, MEMORY_SIZE);

    uint32_t prev_pc = 0;
    do {
        printf("PC: %04x\n", prev_pc);
        prev_pc = cpu->pc.as.u32;
        struct Inst inst = cpu_fetch(cpu);

        printf("data: ");
        for (size_t i = 0; i < 4; i++) {
            printf("%02x ", inst.bytes[i]);
        }
        putchar('\n');

        printf("inst: ");
        print_inst(inst);
        putchar('\n');

        cpu_execute(cpu, inst);
    } while (EOF != getchar());

    free(cpu);
    free(memory);
    return 0;
}
