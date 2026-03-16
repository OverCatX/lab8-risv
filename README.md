# RISC-V Assembler

A two-pass assembler for a subset of the RISC-V RV32I instruction set, built as part of Lab 8-4 for Computer System Laboratory (219223).

## Features

- Supports RV32I base instruction set
- Two-pass assembly for label resolution
- Modular design with separate components
- Comprehensive test suite
- Machine code output in hexadecimal format

## Supported Instructions

### Arithmetic (R-type)
`add`, `sub`, `and`, `or`, `xor`, `sll`, `srl`, `sra`, `slt`, `sltu`

### Immediate Arithmetic (I-type)
`addi`, `andi`, `ori`, `xori`, `slli`, `srli`, `srai`, `slti`, `sltiu`

### Memory Operations
- **Load**: `lb`, `lbu`, `lh`, `lhu`, `lw`
- **Store**: `sb`, `sh`, `sw`

### Control Flow
- **Branches**: `beq`, `bne`, `blt`, `bge`, `bltu`, `bgeu`
- **Jumps**: `jal`, `jalr`

## Project Structure

```
riscv-assembler-lab/
├── Makefile              # Build configuration
├── README.md             # This file
├── src/                  # Source code
│   ├── main.c            # Program entry point
│   ├── assembler.c/h     # Two-pass assembler pipeline
│   ├── parser.c/h        # Assembly line parser
│   ├── registers.c/h     # Register name parser
│   ├── instr_table.c/h   # Instruction specification table
│   ├── symbols.c/h       # Symbol table for labels
│   └── encode.c/h        # Machine code encoder
├── tests/                # Unit tests
│   ├── test_registers.c
│   ├── test_parser.c
│   ├── test_instr_table.c
│   ├── test_symbols.c
│   ├── test_encode.c
│   └── test_assembler.c
└── examples/             # Test programs
    ├── test_20_lines.s
    ├── test_50_lines.s
    └── test_120_lines.s
```

## Module Responsibilities

| Module | Purpose |
|--------|---------|
| `main` | Program entry point, command-line argument handling |
| `assembler` | Coordinates two-pass assembly pipeline |
| `parser` | Parses assembly lines into structured data |
| `registers` | Converts register names (x0-x31) to numbers |
| `instr_table` | Lookup table for instruction specifications |
| `symbols` | Symbol table for label address resolution |
| `encode` | Encodes instructions into 32-bit machine code |

## Building

### Build the assembler
```bash
make
```

### Build and run all tests
```bash
make tests
```

### Build individual test modules
```bash
make test_registers
make test_parser
make test_instr_table
make test_symbols
make test_encode
make test_assembler
```

### Clean build artifacts
```bash
make clean
```

## Usage

```bash
./assembler <input.s> [output.txt]
```

**Arguments:**
- `input.s` - RISC-V assembly source file
- `output.txt` - Machine code output file (optional, default: output.txt)

**Example:**
```bash
./assembler examples/test_20_lines.s output.txt
```

## Assembly Format

### Basic Instruction
```assembly
add x1, x2, x3
```

### Instruction with Label
```assembly
loop: add x1, x2, x3
```

### Branch to Label
```assembly
beq x1, x2, loop
```

### Memory Operations
```assembly
lw x5, 0(x10)      # Load word from address in x10
sw x5, 4(x10)      # Store word to address in x10 + 4
```

### Comments
```assembly
addi x1, x0, 5     # This is a comment
# This entire line is a comment
```

## Two-Pass Assembly Process

### Pass 1: Build Symbol Table
- Read each line of assembly
- Record labels and their addresses
- Calculate program counter (PC) for each instruction

### Pass 2: Encode Instructions
- Parse each instruction
- Look up instruction specification
- Resolve register names to numbers
- Resolve label references to offsets
- Encode into 32-bit machine code
- Write to output file

## Instruction Encoding Formats

The assembler implements all RISC-V instruction formats:

- **R-type**: Register-register operations
- **I-type**: Immediate and load operations
- **S-type**: Store operations
- **B-type**: Branch operations
- **U-type**: Upper immediate operations (not yet implemented)
- **J-type**: Jump operations

## Testing

The project includes comprehensive tests:

1. **Unit Tests**: Test each module independently
   - Register parsing
   - Line parsing
   - Instruction lookup
   - Symbol table operations
   - Instruction encoding

2. **Integration Tests**: Test complete assembly pipeline
   - Simple programs with labels
   - Branch resolution
   - Memory operations

3. **Example Programs**: Three test cases
   - `test_20_lines.s`: 20+ line program
   - `test_50_lines.s`: 50+ line program
   - `test_120_lines.s`: 120+ line program

## Output Format

The assembler outputs machine code in hexadecimal format, one instruction per line:

```
0x00A00093
0x01400113
0x00100193
...
```

Each line represents a 32-bit RISC-V instruction.

## Error Handling

The assembler detects and reports:
- Unknown instructions
- Invalid register names
- Undefined labels
- Duplicate label definitions
- Invalid operand formats

## Development Notes

This assembler was developed following modular design principles:
- Each module has a single, well-defined responsibility
- Modules can be tested independently
- Clear separation between parsing, lookup, and encoding
- Two-pass design handles forward label references

## Author

Lab 8-4 Implementation
Computer System Laboratory (219223)
March 16, 2026
