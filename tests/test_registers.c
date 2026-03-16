#include <stdio.h>
#include <assert.h>
#include "../src/registers.h"

void test_valid_registers() {
    assert(parse_register("x0") == 0);
    assert(parse_register("x1") == 1);
    assert(parse_register("x5") == 5);
    assert(parse_register("x10") == 10);
    assert(parse_register("x31") == 31);
    printf("✓ Valid registers test passed\n");
}

void test_invalid_registers() {
    assert(parse_register("x32") == -1);
    assert(parse_register("x-1") == -1);
    assert(parse_register("") == -1);
    assert(parse_register("a0") == -1);
    assert(parse_register("x") == -1);
    assert(parse_register("x1a") == -1);
    assert(parse_register(NULL) == -1);
    printf("✓ Invalid registers test passed\n");
}

int main() {
    printf("Running register parser tests...\n");
    test_valid_registers();
    test_invalid_registers();
    printf("\n✓ All register tests passed!\n");
    return 0;
}
