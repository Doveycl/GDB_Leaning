#include <stdio.h>

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int main() {
    int x = 10;
    int y = 5;
    int result;

    printf("x = %d, y = %d\n", x, y);

    result = add(x, y);
    printf("add: %d + %d = %d\n", x, y, result);

    result = subtract(x, y);
    printf("subtract: %d - %d = %d\n", x, y, result);

    // Bug: 应该是乘法但写成了加法
    result = add(x, y);
    printf("multiply: %d * %d = %d\n", x, y, result);

    return 0;
}
