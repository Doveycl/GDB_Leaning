#include <stdio.h>
#include <stdlib.h>

void dangerous_function() {
    int *ptr = NULL;
    printf("About to crash...\n");
    *ptr = 100;  // 段错误：空指针解引用
    printf("This line will never execute\n");
}

int main() {
    printf("Starting program...\n");
    dangerous_function();
    printf("Program finished\n");
    return 0;
}
