#include "registers.h"
#include <string.h>
#include <ctype.h>

int parse_register(const char *name) {
    if (name == NULL || name[0] == '\0') {
        return -1;
    }
    
    if (name[0] == 'x') {
        int reg_num = 0;
        int i = 1;
        
        if (!isdigit(name[i])) {
            return -1;
        }
        
        while (isdigit(name[i])) {
            reg_num = reg_num * 10 + (name[i] - '0');
            i++;
        }
        
        if (name[i] != '\0') {
            return -1;
        }
        
        if (reg_num >= 0 && reg_num <= 31) {
            return reg_num;
        }
    }
    
    return -1;
}
