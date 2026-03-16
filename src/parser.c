#include "parser.h"
#include <string.h>
#include <ctype.h>
#include <stdio.h>

void trim_whitespace(char *str) {
    if (str == NULL) return;
    
    char *start = str;
    while (isspace(*start)) start++;
    
    if (*start == '\0') {
        str[0] = '\0';
        return;
    }
    
    char *end = start + strlen(start) - 1;
    while (end > start && isspace(*end)) end--;
    
    size_t len = end - start + 1;
    memmove(str, start, len);
    str[len] = '\0';
}

int is_blank_or_comment(const char *line) {
    if (line == NULL) return 1;
    
    while (*line) {
        if (*line == '#') return 1;
        if (!isspace(*line)) return 0;
        line++;
    }
    return 1;
}

ParsedLine parse_line(const char *line) {
    ParsedLine result = {0};
    result.is_empty = 1;
    
    if (line == NULL || is_blank_or_comment(line)) {
        return result;
    }
    
    char buffer[MAX_LINE_LENGTH];
    strncpy(buffer, line, MAX_LINE_LENGTH - 1);
    buffer[MAX_LINE_LENGTH - 1] = '\0';
    
    char *comment = strchr(buffer, '#');
    if (comment) {
        *comment = '\0';
    }
    
    trim_whitespace(buffer);
    if (buffer[0] == '\0') {
        return result;
    }
    
    char *colon = strchr(buffer, ':');
    char *instruction_start = buffer;
    
    if (colon) {
        *colon = '\0';
        strncpy(result.label, buffer, MAX_LABEL_LENGTH - 1);
        result.label[MAX_LABEL_LENGTH - 1] = '\0';
        trim_whitespace(result.label);
        
        instruction_start = colon + 1;
        trim_whitespace(instruction_start);
    }
    
    if (instruction_start[0] == '\0') {
        if (result.label[0] != '\0') {
            result.is_empty = 0;
        }
        return result;
    }
    
    char *token = strtok(instruction_start, " \t,");
    if (token) {
        strncpy(result.mnemonic, token, MAX_MNEMONIC_LENGTH - 1);
        result.mnemonic[MAX_MNEMONIC_LENGTH - 1] = '\0';
        result.is_empty = 0;
        
        while ((token = strtok(NULL, " \t,")) != NULL) {
            if (result.operand_count < MAX_OPERANDS) {
                strncpy(result.operands[result.operand_count], token, MAX_OPERAND_LENGTH - 1);
                result.operands[result.operand_count][MAX_OPERAND_LENGTH - 1] = '\0';
                result.operand_count++;
            }
        }
    }
    
    return result;
}
