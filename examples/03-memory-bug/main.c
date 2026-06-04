#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 内存泄漏示例
void memory_leak() {
    char *str = (char *)malloc(100);
    strcpy(str, "Hello, World!");
    printf("%s\n", str);
    // 忘记 free(str)
}

// 数组越界示例
void array_out_of_bounds() {
    int arr[5] = {1, 2, 3, 4, 5};
    printf("arr[10] = %d\n", arr[10]);  // 越界访问
}

// 野指针示例
void dangling_pointer() {
    int *ptr = (int *)malloc(sizeof(int));
    *ptr = 42;
    free(ptr);
    printf("*ptr = %d\n", *ptr);  // 释放后使用
}

int main() {
    printf("Testing memory bugs...\n");
    memory_leak();
    array_out_of_bounds();
    dangling_pointer();
    return 0;
}
