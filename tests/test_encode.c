#include <stdio.h>
#include <assert.h>
#include "../src/encode.h"

void test_r_type() {
    uint32_t instr = encode_r(0x33, 0x0, 0x00, 1, 2, 3);
    assert((instr & 0x7F) == 0x33);
    assert(((instr >> 7) & 0x1F) == 1);
    assert(((instr >> 12) & 0x7) == 0x0);
    assert(((instr >> 15) & 0x1F) == 2);
    assert(((instr >> 20) & 0x1F) == 3);
    assert(((instr >> 25) & 0x7F) == 0x00);
    printf("✓ R-type encoding test passed\n");
}

void test_i_type() {
    uint32_t instr = encode_i(0x13, 0x0, 1, 0, 5);
    assert((instr & 0x7F) == 0x13);
    assert(((instr >> 7) & 0x1F) == 1);
    assert(((instr >> 12) & 0x7) == 0x0);
    assert(((instr >> 15) & 0x1F) == 0);
    assert(((instr >> 20) & 0xFFF) == 5);
    printf("✓ I-type encoding test passed\n");
}

void test_s_type() {
    uint32_t instr = encode_s(0x23, 0x2, 10, 5, 8);
    assert((instr & 0x7F) == 0x23);
    assert(((instr >> 7) & 0x1F) == 8);
    assert(((instr >> 12) & 0x7) == 0x2);
    assert(((instr >> 15) & 0x1F) == 10);
    assert(((instr >> 20) & 0x1F) == 5);
    assert(((instr >> 25) & 0x7F) == 0);
    printf("✓ S-type encoding test passed\n");
}

void test_b_type() {
    uint32_t instr = encode_b(0x63, 0x0, 1, 2, 8);
    assert((instr & 0x7F) == 0x63);
    assert(((instr >> 12) & 0x7) == 0x0);
    assert(((instr >> 15) & 0x1F) == 1);
    assert(((instr >> 20) & 0x1F) == 2);
    printf("✓ B-type encoding test passed\n");
}

void test_j_type() {
    uint32_t instr = encode_j(0x6F, 1, 8);
    assert((instr & 0x7F) == 0x6F);
    assert(((instr >> 7) & 0x1F) == 1);
    printf("✓ J-type encoding test passed\n");
}

int main() {
    printf("Running encode tests...\n");
    test_r_type();
    test_i_type();
    test_s_type();
    test_b_type();
    test_j_type();
    printf("\n✓ All encode tests passed!\n");
    return 0;
}
