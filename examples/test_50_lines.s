# Test Case 2: 50+ lines
# Comprehensive test of arithmetic, memory, and control instructions

main:
    addi x1, x0, 0       # counter = 0
    addi x2, x0, 100     # limit = 100
    addi x3, x0, 0       # sum = 0
    addi x10, x0, 0      # base address for array
    
init_loop:
    sw x1, 0(x10)        # store counter to array
    addi x10, x10, 4     # increment address
    addi x1, x1, 1       # counter++
    slti x4, x1, 10      # x4 = (x1 < 10)
    bne x4, x0, init_loop # if x4 != 0, continue
    
    addi x1, x0, 0       # reset counter
    addi x10, x0, 0      # reset base address
    
sum_loop:
    lw x5, 0(x10)        # load from array
    add x3, x3, x5       # sum += value
    addi x10, x10, 4     # increment address
    addi x1, x1, 1       # counter++
    slti x4, x1, 10      # x4 = (x1 < 10)
    bne x4, x0, sum_loop # if x4 != 0, continue
    
    addi x6, x0, 5       # x6 = 5
    addi x7, x0, 3       # x7 = 3
    
arithmetic_test:
    add x8, x6, x7       # x8 = 5 + 3 = 8
    sub x9, x6, x7       # x9 = 5 - 3 = 2
    and x11, x6, x7      # x11 = 5 & 3
    or x12, x6, x7       # x12 = 5 | 3
    xor x13, x6, x7      # x13 = 5 ^ 3
    
    slli x14, x6, 2      # x14 = 5 << 2 = 20
    srli x15, x6, 1      # x15 = 5 >> 1 = 2
    srai x16, x6, 1      # x16 = 5 >> 1 (arithmetic)
    
    slt x17, x7, x6      # x17 = (3 < 5) = 1
    sltu x18, x7, x6     # x18 = (3 < 5) unsigned = 1
    slti x19, x6, 10     # x19 = (5 < 10) = 1
    sltiu x20, x6, 10    # x20 = (5 < 10) unsigned = 1
    
branch_test:
    beq x6, x6, equal_branch  # should branch
    addi x21, x0, 99     # should not execute
    
equal_branch:
    bne x6, x7, not_equal_branch  # should branch
    addi x22, x0, 99     # should not execute
    
not_equal_branch:
    blt x7, x6, less_branch  # 3 < 5, should branch
    addi x23, x0, 99     # should not execute
    
less_branch:
    bge x6, x7, greater_equal_branch  # 5 >= 3, should branch
    addi x24, x0, 99     # should not execute
    
greater_equal_branch:
    bltu x7, x6, less_unsigned_branch  # 3 < 5 unsigned, should branch
    addi x25, x0, 99     # should not execute
    
less_unsigned_branch:
    bgeu x6, x7, done    # 5 >= 3 unsigned, should branch
    addi x26, x0, 99     # should not execute
    
done:
    jal x1, finish       # jump to finish
    
finish:
