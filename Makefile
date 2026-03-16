CC=gcc
CFLAGS=-Wall -Wextra -Isrc -std=c99

SRC=src/main.c src/assembler.c src/parser.c \
    src/registers.c src/instr_table.c \
    src/symbols.c src/encode.c

all: assembler

assembler: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o assembler

test_registers: tests/test_registers.c src/registers.c
	$(CC) $(CFLAGS) tests/test_registers.c src/registers.c -o test_registers

test_parser: tests/test_parser.c src/parser.c
	$(CC) $(CFLAGS) tests/test_parser.c src/parser.c -o test_parser

test_instr_table: tests/test_instr_table.c src/instr_table.c
	$(CC) $(CFLAGS) tests/test_instr_table.c src/instr_table.c -o test_instr_table

test_symbols: tests/test_symbols.c src/symbols.c
	$(CC) $(CFLAGS) tests/test_symbols.c src/symbols.c -o test_symbols

test_encode: tests/test_encode.c src/encode.c
	$(CC) $(CFLAGS) tests/test_encode.c src/encode.c -o test_encode

test_assembler: tests/test_assembler.c $(SRC)
	$(CC) $(CFLAGS) tests/test_assembler.c src/assembler.c src/parser.c \
	    src/registers.c src/instr_table.c src/symbols.c src/encode.c -o test_assembler

tests: test_registers test_parser test_instr_table test_symbols test_encode test_assembler
	@echo "Running all tests..."
	@echo ""
	@./test_registers
	@echo ""
	@./test_parser
	@echo ""
	@./test_instr_table
	@echo ""
	@./test_symbols
	@echo ""
	@./test_encode
	@echo ""
	@./test_assembler
	@echo ""
	@echo "All tests completed!"

clean:
	rm -f assembler test_registers test_parser test_instr_table \
	      test_symbols test_encode test_assembler \
	      test_simple.s test_simple.out output.txt

.PHONY: all tests clean
