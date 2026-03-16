# Test Case 3: 120+ lines
# Exhaustive test of all supported RISC-V instructions

program_start:
    addi x1, x0, 0       # initialize x1 = 0
    addi x2, x0, 1       # initialize x2 = 1
    addi x3, x0, 2       # initialize x3 = 2
    addi x4, x0, 3       # initialize x4 = 3
    addi x5, x0, 4       # initialize x5 = 4
    addi x6, x0, 5       # initialize x6 = 5
    addi x7, x0, 6       # initialize x7 = 6
    addi x8, x0, 7       # initialize x8 = 7
    addi x9, x0, 8       # initialize x9 = 8
    addi x10, x0, 9      # initialize x10 = 9
    addi x11, x0, 10     # initialize x11 = 10
    addi x12, x0, 11     # initialize x12 = 11
    addi x13, x0, 12     # initialize x13 = 12
    addi x14, x0, 13     # initialize x14 = 13
    addi x15, x0, 14     # initialize x15 = 14
    
section_add:
    add x16, x1, x2      # 0 + 1 = 1
    add x17, x2, x3      # 1 + 2 = 3
    add x18, x3, x4      # 2 + 3 = 5
    add x19, x4, x5      # 3 + 4 = 7
    add x20, x5, x6      # 4 + 5 = 9
    add x21, x6, x7      # 5 + 6 = 11
    add x22, x7, x8      # 6 + 7 = 13
    add x23, x8, x9      # 7 + 8 = 15
    add x24, x9, x10     # 8 + 9 = 17
    add x25, x10, x11    # 9 + 10 = 19
    
section_sub:
    sub x16, x10, x1     # 9 - 0 = 9
    sub x17, x10, x2     # 9 - 1 = 8
    sub x18, x10, x3     # 9 - 2 = 7
    sub x19, x10, x4     # 9 - 3 = 6
    sub x20, x10, x5     # 9 - 4 = 5
    sub x21, x10, x6     # 9 - 5 = 4
    sub x22, x10, x7     # 9 - 6 = 3
    sub x23, x10, x8     # 9 - 7 = 2
    sub x24, x10, x9     # 9 - 8 = 1
    sub x25, x11, x10    # 10 - 9 = 1
    
section_logical:
    and x16, x5, x6      # 4 & 5
    and x17, x6, x7      # 5 & 6
    and x18, x7, x8      # 6 & 7
    and x19, x8, x9      # 7 & 8
    and x20, x9, x10     # 8 & 9
    or x21, x5, x6       # 4 | 5
    or x22, x6, x7       # 5 | 6
    or x23, x7, x8       # 6 | 7
    or x24, x8, x9       # 7 | 8
    or x25, x9, x10      # 8 | 9
    xor x26, x5, x6      # 4 ^ 5
    xor x27, x6, x7      # 5 ^ 6
    xor x28, x7, x8      # 6 ^ 7
    xor x29, x8, x9      # 7 ^ 8
    xor x30, x9, x10     # 8 ^ 9
    
section_shift:
    sll x16, x2, x2      # 1 << 1 = 2
    sll x17, x3, x2      # 2 << 1 = 4
    sll x18, x4, x2      # 3 << 1 = 6
    sll x19, x5, x2      # 4 << 1 = 8
    sll x20, x6, x2      # 5 << 1 = 10
    srl x21, x8, x2      # 7 >> 1 = 3
    srl x22, x9, x2      # 8 >> 1 = 4
    srl x23, x10, x2     # 9 >> 1 = 4
    srl x24, x11, x2     # 10 >> 1 = 5
    srl x25, x12, x2     # 11 >> 1 = 5
    sra x26, x8, x2      # 7 >> 1 = 3 (arithmetic)
    sra x27, x9, x2      # 8 >> 1 = 4 (arithmetic)
    sra x28, x10, x2     # 9 >> 1 = 4 (arithmetic)
    sra x29, x11, x2     # 10 >> 1 = 5 (arithmetic)
    sra x30, x12, x2     # 11 >> 1 = 5 (arithmetic)
    
section_compare:
    slt x16, x2, x5      # 1 < 4 = 1
    slt x17, x5, x2      # 4 < 1 = 0
    slt x18, x3, x6      # 2 < 5 = 1
    slt x19, x6, x3      # 5 < 2 = 0
    slt x20, x4, x7      # 3 < 6 = 1
    sltu x21, x2, x5     # 1 < 4 = 1 (unsigned)
    sltu x22, x5, x2     # 4 < 1 = 0 (unsigned)
    sltu x23, x3, x6     # 2 < 5 = 1 (unsigned)
    sltu x24, x6, x3     # 5 < 2 = 0 (unsigned)
    sltu x25, x4, x7     # 3 < 6 = 1 (unsigned)
    
section_immediate_ops:
    addi x16, x0, 100    # x16 = 100
    addi x17, x0, 200    # x17 = 200
    addi x18, x0, 300    # x18 = 300
    addi x19, x16, 50    # x19 = 150
    addi x20, x17, 75    # x20 = 275
    addi x21, x18, -50   # x21 = 250
    andi x22, x16, 127   # 100 & 127
    andi x23, x17, 255   # 200 & 255
    ori x24, x16, 15     # 100 | 15
    ori x25, x17, 31     # 200 | 31
    xori x26, x16, 255   # 100 ^ 255
    xori x27, x17, 127   # 200 ^ 127
    
section_shifts_immediate:
    slli x16, x2, 1      # 1 << 1
    slli x17, x2, 2      # 1 << 2
    slli x18, x2, 3      # 1 << 3
    slli x19, x2, 4      # 1 << 4
    slli x20, x2, 5      # 1 << 5
    slli x21, x3, 6      # 2 << 6
    slli x22, x3, 7      # 2 << 7
    srli x23, x20, 1     # shift right
    srli x24, x20, 2     # shift right
    srli x25, x20, 3     # shift right
    srai x26, x20, 1     # arithmetic shift right
    srai x27, x20, 2     # arithmetic shift right
    srai x28, x20, 3     # arithmetic shift right
    
section_compares_immediate:
    slti x16, x1, 50     # 0 < 50 = 1
    slti x17, x10, 5     # 9 < 5 = 0
    slti x18, x11, 15    # 10 < 15 = 1
    sltiu x19, x1, 50    # 0 < 50 = 1 (unsigned)
    sltiu x20, x10, 5    # 9 < 5 = 0 (unsigned)
    sltiu x21, x11, 15   # 10 < 15 = 1 (unsigned)
    
section_memory_operations:
    addi x10, x0, 5000   # base address
    addi x11, x0, 42     # value to store
    addi x12, x0, 84     # another value
    
    sw x11, 0(x10)       # store word
    sw x12, 4(x10)       # store word
    sw x11, 8(x10)       # store word
    sw x12, 12(x10)      # store word
    lw x13, 0(x10)       # load word
    lw x14, 4(x10)       # load word
    lw x15, 8(x10)       # load word
    lw x16, 12(x10)      # load word
    
    sh x11, 16(x10)      # store halfword
    sh x12, 18(x10)      # store halfword
    lh x17, 16(x10)      # load halfword
    lh x18, 18(x10)      # load halfword
    lhu x19, 16(x10)     # load halfword unsigned
    lhu x20, 18(x10)     # load halfword unsigned
    
    sb x11, 20(x10)      # store byte
    sb x12, 21(x10)      # store byte
    lb x21, 20(x10)      # load byte
    lb x22, 21(x10)      # load byte
    lbu x23, 20(x10)     # load byte unsigned
    lbu x24, 21(x10)     # load byte unsigned
    
section_control_flow:
    addi x1, x0, 0       # counter
    addi x2, x0, 10      # limit
    
count_loop:
    addi x1, x1, 1       # increment
    blt x1, x2, count_loop  # loop if counter < limit
    
    addi x3, x0, 5       # x3 = 5
    addi x4, x0, 5       # x4 = 5
    beq x3, x4, equal_label  # should branch
    addi x5, x0, 1       # skip
    
equal_label:
    addi x6, x0, 10      # x6 = 10
    bne x3, x6, not_equal_label  # should branch
    addi x7, x0, 2       # skip
    
not_equal_label:
    bge x6, x3, greater_label  # 10 >= 5, should branch
    addi x8, x0, 3       # skip
    
greater_label:
    bgeu x6, x3, unsigned_greater_label  # should branch
    addi x9, x0, 4       # skip
    
unsigned_greater_label:
    jal x1, function_call  # call function
    
return_point:
    addi x10, x0, 100    # after return
    jal x0, program_exit # jump to exit
    
function_call:
    addi x11, x0, 200    # in function
    jalr x0, 0(x1)       # return
    
program_exit:
    addi x31, x0, 0      # end marker
