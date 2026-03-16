#include "encode.h"

uint32_t encode_r(uint32_t opcode, uint32_t funct3, uint32_t funct7,
                  uint32_t rd, uint32_t rs1, uint32_t rs2) {
    uint32_t instr = 0;
    instr |= (opcode & 0x7F);
    instr |= (rd & 0x1F) << 7;
    instr |= (funct3 & 0x7) << 12;
    instr |= (rs1 & 0x1F) << 15;
    instr |= (rs2 & 0x1F) << 20;
    instr |= (funct7 & 0x7F) << 25;
    return instr;
}

uint32_t encode_i(uint32_t opcode, uint32_t funct3, uint32_t rd,
                  uint32_t rs1, int32_t imm) {
    uint32_t instr = 0;
    instr |= (opcode & 0x7F);
    instr |= (rd & 0x1F) << 7;
    instr |= (funct3 & 0x7) << 12;
    instr |= (rs1 & 0x1F) << 15;
    
    if (opcode == 0x13 && (funct3 == 0x1 || funct3 == 0x5)) {
        uint32_t shamt = imm & 0x1F;
        uint32_t funct7 = (imm >> 5) & 0x7F;
        instr |= shamt << 20;
        instr |= funct7 << 25;
    } else {
        instr |= (imm & 0xFFF) << 20;
    }
    
    return instr;
}

uint32_t encode_s(uint32_t opcode, uint32_t funct3, uint32_t rs1,
                  uint32_t rs2, int32_t imm) {
    uint32_t instr = 0;
    instr |= (opcode & 0x7F);
    instr |= (imm & 0x1F) << 7;
    instr |= (funct3 & 0x7) << 12;
    instr |= (rs1 & 0x1F) << 15;
    instr |= (rs2 & 0x1F) << 20;
    instr |= ((imm >> 5) & 0x7F) << 25;
    return instr;
}

uint32_t encode_b(uint32_t opcode, uint32_t funct3, uint32_t rs1,
                  uint32_t rs2, int32_t imm) {
    uint32_t instr = 0;
    instr |= (opcode & 0x7F);
    instr |= ((imm >> 11) & 0x1) << 7;
    instr |= ((imm >> 1) & 0xF) << 8;
    instr |= (funct3 & 0x7) << 12;
    instr |= (rs1 & 0x1F) << 15;
    instr |= (rs2 & 0x1F) << 20;
    instr |= ((imm >> 5) & 0x3F) << 25;
    instr |= ((imm >> 12) & 0x1) << 31;
    return instr;
}

uint32_t encode_u(uint32_t opcode, uint32_t rd, int32_t imm) {
    uint32_t instr = 0;
    instr |= (opcode & 0x7F);
    instr |= (rd & 0x1F) << 7;
    instr |= (imm & 0xFFFFF000);
    return instr;
}

uint32_t encode_j(uint32_t opcode, uint32_t rd, int32_t imm) {
    uint32_t instr = 0;
    instr |= (opcode & 0x7F);
    instr |= (rd & 0x1F) << 7;
    instr |= (imm & 0xFF000);
    instr |= ((imm >> 11) & 0x1) << 20;
    instr |= ((imm >> 1) & 0x3FF) << 21;
    instr |= ((imm >> 20) & 0x1) << 31;
    return instr;
}
