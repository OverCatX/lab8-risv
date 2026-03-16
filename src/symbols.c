#include "symbols.h"
#include <string.h>
#include <stdio.h>

void symbols_init(SymbolTable *table) {
    if (table == NULL) return;
    table->count = 0;
    memset(table->symbols, 0, sizeof(table->symbols));
}

int symbols_add(SymbolTable *table, const char *name, uint32_t address) {
    if (table == NULL || name == NULL || name[0] == '\0') {
        return -1;
    }
    
    if (table->count >= MAX_SYMBOLS) {
        fprintf(stderr, "Error: Symbol table full\n");
        return -1;
    }
    
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->symbols[i].name, name) == 0) {
            fprintf(stderr, "Error: Duplicate label '%s'\n", name);
            return -1;
        }
    }
    
    strncpy(table->symbols[table->count].name, name, MAX_SYMBOL_NAME - 1);
    table->symbols[table->count].name[MAX_SYMBOL_NAME - 1] = '\0';
    table->symbols[table->count].address = address;
    table->count++;
    
    return 0;
}

int symbols_find(SymbolTable *table, const char *name, uint32_t *address) {
    if (table == NULL || name == NULL || address == NULL) {
        return -1;
    }
    
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->symbols[i].name, name) == 0) {
            *address = table->symbols[i].address;
            return 0;
        }
    }
    
    return -1;
}
