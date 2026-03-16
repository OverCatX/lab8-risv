#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../src/instr_table.h"

void test_r_type_instructions() {
    const InstrSpec *spec = lookup_instruction("add");
    assert(spec != NULL);
    assert(spec->format == FMT_R);
    assert(spec->opcode == 0x33);
    assert(spec->funct3 == 0x0);
    assert(spec->funct7 == 0x00);
    
    spec = lookup_instruction("sub");
    assert(spec != NULL);
    assert(spec->format == FMT_R);
    assert(spec->funct7 == 0x20);
    
    printf("✓ R-type instructions test passed\n");
}

void test_i_type_instructions() {
    const InstrSpec *spec = lookup_instruction("addi");
    assert(spec != NULL);
    assert(spec->format == FMT_I);
    assert(spec->opcode == 0x13);
    
    spec = lookup_instruction("lw");
    assert(spec != NULL);
    assert(spec->format == FMT_I);
    assert(spec->opcode == 0x03);
    
    printf("✓ I-type instructions test passed\n");
}

void test_s_type_instructions() {
    const InstrSpec *spec = lookup_instruction("sw");
    assert(spec != NULL);
    assert(spec->format == FMT_S);
    assert(spec->opcode == 0x23);
    
    printf("✓ S-type instructions test passed\n");
}

void test_b_type_instructions() {
    const InstrSpec *spec = lookup_instruction("beq");
    assert(spec != NULL);
    assert(spec->format == FMT_B);
    assert(spec->opcode == 0x63);
    assert(spec->funct3 == 0x0);
    
    spec = lookup_instruction("bne");
    assert(spec != NULL);
    assert(spec->funct3 == 0x1);
    
    printf("✓ B-type instructions test passed\n");
}

void test_j_type_instructions() {
    const InstrSpec *spec = lookup_instruction("jal");
    assert(spec != NULL);
    assert(spec->format == FMT_J);
    assert(spec->opcode == 0x6F);
    
    printf("✓ J-type instructions test passed\n");
}

void test_invalid_instruction() {
    const InstrSpec *spec = lookup_instruction("invalid");
    assert(spec == NULL);
    
    spec = lookup_instruction(NULL);
    assert(spec == NULL);
    
    printf("✓ Invalid instruction test passed\n");
}

int main() {
    printf("Running instruction table tests...\n");
    test_r_type_instructions();
    test_i_type_instructions();
    test_s_type_instructions();
    test_b_type_instructions();
    test_j_type_instructions();
    test_invalid_instruction();
    printf("\n✓ All instruction table tests passed!\n");
    return 0;
}
