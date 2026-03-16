#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../src/parser.h"

void test_simple_instruction() {
    ParsedLine p = parse_line("add x1, x2, x3");
    assert(strcmp(p.mnemonic, "add") == 0);
    assert(strcmp(p.operands[0], "x1") == 0);
    assert(strcmp(p.operands[1], "x2") == 0);
    assert(strcmp(p.operands[2], "x3") == 0);
    assert(p.operand_count == 3);
    assert(p.is_empty == 0);
    printf("✓ Simple instruction test passed\n");
}

void test_instruction_with_label() {
    ParsedLine p = parse_line("loop: add x1, x2, x3");
    assert(strcmp(p.label, "loop") == 0);
    assert(strcmp(p.mnemonic, "add") == 0);
    assert(strcmp(p.operands[0], "x1") == 0);
    assert(p.operand_count == 3);
    assert(p.is_empty == 0);
    printf("✓ Instruction with label test passed\n");
}

void test_label_only() {
    ParsedLine p = parse_line("start:");
    assert(strcmp(p.label, "start") == 0);
    assert(p.mnemonic[0] == '\0');
    assert(p.operand_count == 0);
    assert(p.is_empty == 0);
    printf("✓ Label only test passed\n");
}

void test_comment_line() {
    ParsedLine p = parse_line("# this is a comment");
    assert(p.is_empty == 1);
    printf("✓ Comment line test passed\n");
}

void test_blank_line() {
    ParsedLine p = parse_line("   ");
    assert(p.is_empty == 1);
    printf("✓ Blank line test passed\n");
}

void test_instruction_with_comment() {
    ParsedLine p = parse_line("addi x1, x0, 5  # load 5 into x1");
    assert(strcmp(p.mnemonic, "addi") == 0);
    assert(strcmp(p.operands[0], "x1") == 0);
    assert(strcmp(p.operands[1], "x0") == 0);
    assert(strcmp(p.operands[2], "5") == 0);
    assert(p.operand_count == 3);
    printf("✓ Instruction with comment test passed\n");
}

void test_branch_instruction() {
    ParsedLine p = parse_line("beq x1, x2, loop");
    assert(strcmp(p.mnemonic, "beq") == 0);
    assert(strcmp(p.operands[0], "x1") == 0);
    assert(strcmp(p.operands[1], "x2") == 0);
    assert(strcmp(p.operands[2], "loop") == 0);
    assert(p.operand_count == 3);
    printf("✓ Branch instruction test passed\n");
}

void test_memory_instruction() {
    ParsedLine p = parse_line("lw x5, 0(x10)");
    assert(strcmp(p.mnemonic, "lw") == 0);
    assert(strcmp(p.operands[0], "x5") == 0);
    assert(strcmp(p.operands[1], "0(x10)") == 0);
    assert(p.operand_count == 2);
    printf("✓ Memory instruction test passed\n");
}

int main() {
    printf("Running parser tests...\n");
    test_simple_instruction();
    test_instruction_with_label();
    test_label_only();
    test_comment_line();
    test_blank_line();
    test_instruction_with_comment();
    test_branch_instruction();
    test_memory_instruction();
    printf("\n✓ All parser tests passed!\n");
    return 0;
}
