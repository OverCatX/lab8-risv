#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../src/assembler.h"

void create_test_file(const char *filename, const char *content) {
    FILE *f = fopen(filename, "w");
    if (f) {
        fprintf(f, "%s", content);
        fclose(f);
    }
}

void test_simple_program() {
    const char *test_asm = 
        "start:\n"
        "    addi x1, x0, 5\n"
        "    addi x2, x0, 10\n"
        "loop:\n"
        "    add x3, x1, x2\n"
        "    beq x1, x2, done\n"
        "    addi x1, x1, 1\n"
        "    jal x1, loop\n"
        "done:\n";
    
    create_test_file("test_simple.s", test_asm);
    
    int result = assemble_file("test_simple.s", "test_simple.out");
    assert(result == 0);
    
    FILE *output = fopen("test_simple.out", "r");
    assert(output != NULL);
    
    char line[256];
    int count = 0;
    while (fgets(line, sizeof(line), output)) {
        count++;
    }
    fclose(output);
    
    assert(count == 6);
    
    printf("✓ Simple program test passed\n");
}

int main() {
    printf("Running assembler tests...\n");
    test_simple_program();
    printf("\n✓ All assembler tests passed!\n");
    return 0;
}
