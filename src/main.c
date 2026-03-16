#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assembler.h"

void print_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s <input.s> [output.txt]\n", prog_name);
    fprintf(stderr, "  input.s    - RISC-V assembly source file\n");
    fprintf(stderr, "  output.txt - Machine code output file (optional, default: output.txt)\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }
    
    const char *input_file = argv[1];
    const char *output_file = "output.txt";
    
    if (argc >= 3) {
        output_file = argv[2];
    }
    
    printf("RISC-V Assembler\n");
    printf("================\n");
    printf("Input:  %s\n", input_file);
    printf("Output: %s\n\n", output_file);
    
    int result = assemble_file(input_file, output_file);
    
    if (result != 0) {
        fprintf(stderr, "\nAssembly failed!\n");
        return 1;
    }
    
    return 0;
}
