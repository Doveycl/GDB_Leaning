#include <stdio.h>
#include "math_utils.h"
#include "string_utils.h"

int main() {
    printf("Testing math functions:\n");
    printf("add(5, 3) = %d\n", add(5, 3));
    printf("multiply(5, 3) = %d\n", multiply(5, 3));

    printf("\nTesting string functions:\n");
    char str[] = "Hello, World!";
    printf("Original: %s\n", str);
    to_uppercase(str);
    printf("Uppercase: %s\n", str);

    return 0;
}
