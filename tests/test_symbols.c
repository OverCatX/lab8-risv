#include <stdio.h>
#include <assert.h>
#include "../src/symbols.h"

void test_init() {
    SymbolTable table;
    symbols_init(&table);
    assert(table.count == 0);
    printf("✓ Init test passed\n");
}

void test_add_and_find() {
    SymbolTable table;
    symbols_init(&table);
    
    assert(symbols_add(&table, "start", 0) == 0);
    assert(symbols_add(&table, "loop", 12) == 0);
    assert(symbols_add(&table, "done", 24) == 0);
    assert(table.count == 3);
    
    uint32_t addr;
    assert(symbols_find(&table, "start", &addr) == 0);
    assert(addr == 0);
    
    assert(symbols_find(&table, "loop", &addr) == 0);
    assert(addr == 12);
    
    assert(symbols_find(&table, "done", &addr) == 0);
    assert(addr == 24);
    
    printf("✓ Add and find test passed\n");
}

void test_duplicate_label() {
    SymbolTable table;
    symbols_init(&table);
    
    assert(symbols_add(&table, "loop", 0) == 0);
    assert(symbols_add(&table, "loop", 12) == -1);
    
    printf("✓ Duplicate label test passed\n");
}

void test_not_found() {
    SymbolTable table;
    symbols_init(&table);
    
    symbols_add(&table, "start", 0);
    
    uint32_t addr;
    assert(symbols_find(&table, "nonexistent", &addr) == -1);
    
    printf("✓ Not found test passed\n");
}

int main() {
    printf("Running symbol table tests...\n");
    test_init();
    test_add_and_find();
    test_duplicate_label();
    test_not_found();
    printf("\n✓ All symbol table tests passed!\n");
    return 0;
}
