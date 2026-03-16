# Test Case 1: 20+ lines
# Tests arithmetic, memory, and control instructions

start:
    addi x1, x0, 10      # x1 = 10
    addi x2, x0, 20      # x2 = 20
    addi x3, x0, 1       # x3 = 1
    
    add x4, x1, x2       # x4 = x1 + x2
    sub x5, x2, x1       # x5 = x2 - x1
    and x6, x1, x2       # x6 = x1 & x2
    or x7, x1, x2        # x7 = x1 | x2
    xor x8, x1, x2       # x8 = x1 ^ x2
    
    sll x9, x1, x3       # x9 = x1 << x3
    srl x10, x2, x3      # x10 = x2 >> x3
    slt x11, x1, x2      # x11 = (x1 < x2)
    
loop:
    addi x1, x1, 1       # x1++
    beq x1, x2, done     # if x1 == x2, goto done
    bne x1, x0, loop     # if x1 != 0, goto loop
    
done:
    sw x4, 0(x0)         # store x4 to memory[0]
    lw x12, 0(x0)        # load from memory[0] to x12
    jal x1, end          # jump to end
    
end:
