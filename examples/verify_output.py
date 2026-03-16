#!/usr/bin/env python3
"""
Verification script for RISC-V assembler output.
Displays machine code in both hex and binary for manual verification with Venus.
"""

import sys

def format_instruction(hex_str):
    """Format a 32-bit instruction in hex and binary."""
    hex_str = hex_str.strip()
    if hex_str.startswith('0x'):
        hex_str = hex_str[2:]
    
    value = int(hex_str, 16)
    binary = format(value, '032b')
    
    opcode = binary[25:32]
    
    print(f"  Hex:    0x{hex_str.upper()}")
    print(f"  Binary: {binary}")
    print(f"  Opcode: {opcode} ({int(opcode, 2):02X})")
    print()

def main():
    if len(sys.argv) < 2:
        print("Usage: python3 verify_output.py <output_file>")
        sys.exit(1)
    
    filename = sys.argv[1]
    
    print(f"Verifying: {filename}")
    print("=" * 80)
    print()
    
    with open(filename, 'r') as f:
        lines = f.readlines()
    
    print(f"Total instructions: {len(lines)}")
    print()
    
    for i, line in enumerate(lines):
        line = line.strip()
        if line:
            print(f"Instruction {i} (PC=0x{i*4:08X}):")
            format_instruction(line)
    
    print("=" * 80)
    print(f"Verification complete. Total: {len(lines)} instructions")
    print()
    print("To verify with Venus:")
    print("1. Go to https://venus.cs61c.org/")
    print("2. Load the corresponding .s file")
    print("3. Click 'Assemble'")
    print("4. Compare the machine code output")

if __name__ == "__main__":
    main()
