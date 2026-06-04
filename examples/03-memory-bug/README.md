# 03 - 内存错误调试示例

## Bug 描述

本示例包含三种常见的内存错误：

### 1. 内存泄漏（Memory Leak）
```c
void memory_leak() {
    char *str = (char *)malloc(100);
    strcpy(str, "Hello, World!");
    printf("%s\n", str);
    // 忘记 free(str) - 内存泄漏！
}
```
动态分配的内存没有被释放，导致内存泄漏。

### 2. 数组越界（Array Out of Bounds）
```c
void array_out_of_bounds() {
    int arr[5] = {1, 2, 3, 4, 5};
    printf("arr[10] = %d\n", arr[10]);  // 越界访问！
}
```
访问数组时超出了数组边界（有效索引 0-4，但访问了索引 10）。

### 3. 野指针/悬挂指针（Dangling Pointer）
```c
void dangling_pointer() {
    int *ptr = (int *)malloc(sizeof(int));
    *ptr = 42;
    free(ptr);
    printf("*ptr = %d\n", *ptr);  // 释放后使用！
}
```
指针指向的内存被释放后，仍然尝试通过该指针访问数据。

## 编译方法

### 使用 GCC 直接编译

```bash
# 基本编译
gcc -g -o main main.c

# 启用 AddressSanitizer（推荐，可以检测内存错误）
gcc -g -fsanitize=address -o main main.c
```

### 使用 CMake 编译（推荐）

```bash
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
```

## 运行程序

```bash
./main
```

**输出**（如果没有使用 AddressSanitizer）:
```
Testing memory bugs...
Hello, World!
arr[10] = 0        # 未定义行为，输出可能是任意值
*ptr = 42          # 未定义行为，可能输出 42 或垃圾值
```

**输出**（使用 AddressSanitizer）:
```
Testing memory bugs...
Hello, World!
=================================================================
==12345==ERROR: AddressSanitizer: stack-buffer-overflow on address...
...
```

## GDB 调试步骤

### 第 1 步：启动 GDB

```bash
gdb ./main
```

### 第 2 步：运行程序

```gdb
(gdb) run
```

### 第 3 步：查看内存泄漏

```gdb
(gdb) break memory_leak
(gdb) run
(gdb) next
(gdb) next
(gdb) print str
$1 = 0x5555556032a0 "Hello, World!"
```

在函数返回前，检查是否有对应的 `free` 调用。

### 第 4 步：调试数组越界

```gdb
(gdb) break array_out_of_bounds
(gdb) run
(gdb) next
(gdb) next
(gdb) print arr
$2 = {1, 2, 3, 4, 5}
(gdb) print &arr[10]
$3 = (int *) 0x7fffffffe060  # 越界地址
```

### 第 5 步：调试野指针

```gdb
(gdb) break dangling_pointer
(gdb) run
(gdb) next
(gdb) next
(gdb) print ptr
$4 = (int *) 0x5555556032b0
(gdb) next
(gdb) print ptr
$5 = (int *) 0x5555556032b0  # 仍然指向已释放的内存
(gdb) print *ptr
$6 = 42  # 可能输出垃圾值
```

### 第 6 步：使用 Valgrind（可选）

```bash
valgrind --leak-check=full ./main
```

## 预期输出

**正常运行**:
```
Testing memory bugs...
Hello, World!
arr[10] = <任意值>
*ptr = <任意值>
```

**使用 AddressSanitizer**:
```
Testing memory bugs...
Hello, World!
=================================================================
==12345==ERROR: AddressSanitizer: stack-buffer-overflow
...
```

## 修复建议

### 1. 修复内存泄漏

```c
void memory_leak() {
    char *str = (char *)malloc(100);
    if (str == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    strcpy(str, "Hello, World!");
    printf("%s\n", str);
    free(str);  // 释放内存
    str = NULL; // 避免野指针
}
```

### 2. 修复数组越界

```c
void array_out_of_bounds() {
    int arr[5] = {1, 2, 3, 4, 5};
    // 检查索引范围
    int index = 10;
    if (index >= 0 && index < 5) {
        printf("arr[%d] = %d\n", index, arr[index]);
    } else {
        printf("Error: index %d out of bounds (0-4)\n", index);
    }
}
```

### 3. 修复野指针

```c
void dangling_pointer() {
    int *ptr = (int *)malloc(sizeof(int));
    if (ptr == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    *ptr = 42;
    printf("*ptr = %d\n", *ptr);  // 在释放前使用
    free(ptr);
    ptr = NULL;  // 设置为 NULL，避免野指针
}
```

## 学习要点

1. **内存泄漏**: 学习识别和修复内存泄漏
2. **数组越界**: 理解数组边界检查的重要性
3. **野指针**: 了解悬挂指针的危害和预防方法
4. **工具使用**: 学习使用 AddressSanitizer 和 Valgrind 检测内存错误
5. **良好实践**: 释放内存后将指针设置为 NULL
