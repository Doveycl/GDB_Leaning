#include <stdio.h>
#include <stdlib.h>

void crash_function() {
    int *ptr = NULL;
    printf("About to crash...\n");
    *ptr = 1;  // 触发段错误，产生 Core Dump
}

int main() {
    printf("Program started\n");
    crash_function();
    printf("Program finished\n");
    return 0;
}
