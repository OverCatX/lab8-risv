#ifndef PARSER_H
#define PARSER_H

#define MAX_OPERANDS 5
#define MAX_LINE_LENGTH 256
#define MAX_LABEL_LENGTH 64
#define MAX_MNEMONIC_LENGTH 16
#define MAX_OPERAND_LENGTH 32

typedef struct {
    char label[MAX_LABEL_LENGTH];
    char mnemonic[MAX_MNEMONIC_LENGTH];
    char operands[MAX_OPERANDS][MAX_OPERAND_LENGTH];
    int operand_count;
    int is_empty;
} ParsedLine;

ParsedLine parse_line(const char *line);
void trim_whitespace(char *str);
int is_blank_or_comment(const char *line);

#endif
