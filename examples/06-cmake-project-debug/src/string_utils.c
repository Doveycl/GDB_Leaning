#include "string_utils.h"

void to_uppercase(char *str) {
    while (*str) {
        if (*str >= 'a' && *str <= 'z') {
            *str -= 32;  // 转换为大写
        }
        str++;
    }
}

void to_lowercase(char *str) {
    while (*str) {
        if (*str >= 'A' && *str <= 'Z') {
            *str += 32;  // 转换为小写
        }
        str++;
    }
}

int string_length(const char *str) {
    int length = 0;
    while (*str) {
        length++;
        str++;
    }
    return length;
}
