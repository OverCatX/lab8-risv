#include "assembler.h"
#include "parser.h"
#include "registers.h"
#include "instr_table.h"
#include "symbols.h"
#include "encode.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static int parse_immediate(const char *str) {
    if (str == NULL || str[0] == '\0') return 0;
    
    int base = 10;
    const char *start = str;
    
    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        base = 16;
        start = str + 2;
    } else if (str[0] == '0' && str[1] == 'b') {
        base = 2;
        start = str + 2;
    }
    
    return (int)strtol(start, NULL, base);
}

static int parse_memory_operand(const char *operand, int *offset, int *base_reg) {
    char buffer[MAX_OPERAND_LENGTH];
    strncpy(buffer, operand, MAX_OPERAND_LENGTH - 1);
    buffer[MAX_OPERAND_LENGTH - 1] = '\0';
    
    char *paren = strchr(buffer, '(');
    if (paren == NULL) {
        return -1;
    }
    
    *paren = '\0';
    *offset = parse_immediate(buffer);
    
    char *reg_start = paren + 1;
    char *close_paren = strchr(reg_start, ')');
    if (close_paren) {
        *close_paren = '\0';
    }
    
    *base_reg = parse_register(reg_start);
    if (*base_reg == -1) {
        return -1;
    }
    
    return 0;
}

static uint32_t encode_instruction(ParsedLine *parsed, const InstrSpec *spec, 
                                   SymbolTable *symbols, uint32_t pc) {
    uint32_t instr = 0;
    
    switch (spec->format) {
        case FMT_R: {
            int rd = parse_register(parsed->operands[0]);
            int rs1 = parse_register(parsed->operands[1]);
            int rs2 = parse_register(parsed->operands[2]);
            
            if (rd == -1 || rs1 == -1 || rs2 == -1) {
                fprintf(stderr, "Error: Invalid register in R-type instruction\n");
                return 0;
            }
            
            instr = encode_r(spec->opcode, spec->funct3, spec->funct7, rd, rs1, rs2);
            break;
        }
        
        case FMT_I: {
            if (strcmp(spec->mnemonic, "jalr") == 0) {
                int rd = parse_register(parsed->operands[0]);
                int offset = 0;
                int rs1 = 0;
                
                if (parsed->operand_count == 3) {
                    offset = parse_immediate(parsed->operands[1]);
                    rs1 = parse_register(parsed->operands[2]);
                } else if (parsed->operand_count == 2) {
                    if (strchr(parsed->operands[1], '(')) {
                        parse_memory_operand(parsed->operands[1], &offset, &rs1);
                    } else {
                        rs1 = parse_register(parsed->operands[1]);
                    }
                }
                
                if (rd == -1 || rs1 == -1) {
                    fprintf(stderr, "Error: Invalid register in JALR instruction\n");
                    return 0;
                }
                
                instr = encode_i(spec->opcode, spec->funct3, rd, rs1, offset);
            }
            else if (spec->opcode == 0x03) {
                int rd = parse_register(parsed->operands[0]);
                int offset = 0;
                int rs1 = 0;
                
                if (parse_memory_operand(parsed->operands[1], &offset, &rs1) != 0) {
                    fprintf(stderr, "Error: Invalid memory operand format\n");
                    return 0;
                }
                
                if (rd == -1 || rs1 == -1) {
                    fprintf(stderr, "Error: Invalid register in load instruction\n");
                    return 0;
                }
                
                instr = encode_i(spec->opcode, spec->funct3, rd, rs1, offset);
            }
            else {
                int rd = parse_register(parsed->operands[0]);
                int rs1 = parse_register(parsed->operands[1]);
                int imm = parse_immediate(parsed->operands[2]);
                
                if (rd == -1 || rs1 == -1) {
                    fprintf(stderr, "Error: Invalid register in I-type instruction\n");
                    return 0;
                }
                
                if (strcmp(spec->mnemonic, "slli") == 0 || 
                    strcmp(spec->mnemonic, "srli") == 0) {
                    imm = imm & 0x1F;
                } else if (strcmp(spec->mnemonic, "srai") == 0) {
                    imm = (imm & 0x1F) | (0x20 << 5);
                }
                
                instr = encode_i(spec->opcode, spec->funct3, rd, rs1, imm);
            }
            break;
        }
        
        case FMT_S: {
            int rs2 = parse_register(parsed->operands[0]);
            int offset = 0;
            int rs1 = 0;
            
            if (parse_memory_operand(parsed->operands[1], &offset, &rs1) != 0) {
                fprintf(stderr, "Error: Invalid memory operand format\n");
                return 0;
            }
            
            if (rs1 == -1 || rs2 == -1) {
                fprintf(stderr, "Error: Invalid register in S-type instruction\n");
                return 0;
            }
            
            instr = encode_s(spec->opcode, spec->funct3, rs1, rs2, offset);
            break;
        }
        
        case FMT_B: {
            int rs1 = parse_register(parsed->operands[0]);
            int rs2 = parse_register(parsed->operands[1]);
            
            if (rs1 == -1 || rs2 == -1) {
                fprintf(stderr, "Error: Invalid register in B-type instruction\n");
                return 0;
            }
            
            uint32_t target_addr;
            if (symbols_find(symbols, parsed->operands[2], &target_addr) != 0) {
                fprintf(stderr, "Error: Undefined label '%s'\n", parsed->operands[2]);
                return 0;
            }
            
            int32_t offset = (int32_t)target_addr - (int32_t)pc;
            instr = encode_b(spec->opcode, spec->funct3, rs1, rs2, offset);
            break;
        }
        
        case FMT_J: {
            int rd = parse_register(parsed->operands[0]);
            
            if (rd == -1) {
                fprintf(stderr, "Error: Invalid register in J-type instruction\n");
                return 0;
            }
            
            uint32_t target_addr;
            if (symbols_find(symbols, parsed->operands[1], &target_addr) != 0) {
                fprintf(stderr, "Error: Undefined label '%s'\n", parsed->operands[1]);
                return 0;
            }
            
            int32_t offset = (int32_t)target_addr - (int32_t)pc;
            instr = encode_j(spec->opcode, rd, offset);
            break;
        }
        
        default:
            fprintf(stderr, "Error: Unknown instruction format\n");
            return 0;
    }
    
    return instr;
}

int assemble_file(const char *input_filename, const char *output_filename) {
    FILE *input = fopen(input_filename, "r");
    if (input == NULL) {
        fprintf(stderr, "Error: Cannot open input file '%s'\n", input_filename);
        return -1;
    }
    
    SymbolTable symbols;
    symbols_init(&symbols);
    
    char line[MAX_LINE_LENGTH];
    uint32_t pc = 0;
    
    printf("Pass 1: Building symbol table...\n");
    while (fgets(line, sizeof(line), input)) {
        ParsedLine parsed = parse_line(line);
        
        if (parsed.is_empty) {
            continue;
        }
        
        if (parsed.label[0] != '\0') {
            if (symbols_add(&symbols, parsed.label, pc) != 0) {
                fclose(input);
                return -1;
            }
            printf("  Label '%s' at address 0x%08X\n", parsed.label, pc);
        }
        
        if (parsed.mnemonic[0] != '\0') {
            pc += 4;
        }
    }
    
    rewind(input);
    pc = 0;
    
    FILE *output = fopen(output_filename, "w");
    if (output == NULL) {
        fprintf(stderr, "Error: Cannot open output file '%s'\n", output_filename);
        fclose(input);
        return -1;
    }
    
    printf("\nPass 2: Encoding instructions...\n");
    int line_num = 0;
    while (fgets(line, sizeof(line), input)) {
        line_num++;
        ParsedLine parsed = parse_line(line);
        
        if (parsed.is_empty) {
            continue;
        }
        
        if (parsed.mnemonic[0] == '\0') {
            continue;
        }
        
        const InstrSpec *spec = lookup_instruction(parsed.mnemonic);
        if (spec == NULL) {
            fprintf(stderr, "Error: Unknown instruction '%s' at line %d\n", 
                    parsed.mnemonic, line_num);
            fclose(input);
            fclose(output);
            return -1;
        }
        
        uint32_t machine_code = encode_instruction(&parsed, spec, &symbols, pc);
        
        fprintf(output, "0x%08X\n", machine_code);
        printf("  0x%08X: %s\n", pc, parsed.mnemonic);
        
        pc += 4;
    }
    
    fclose(input);
    fclose(output);
    
    printf("\nAssembly complete! Output written to '%s'\n", output_filename);
    return 0;
}
