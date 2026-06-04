# 02 - 段错误调试示例

## Bug 描述

程序中存在一个经典的段错误（Segmentation Fault）：空指针解引用。在 `dangerous_function` 中，指针 `ptr` 被初始化为 `NULL`，然后尝试向其写入数据，这会导致程序崩溃。

**问题代码**:
```c
int *ptr = NULL;
*ptr = 100;  // 段错误：空指针解引用
```

## 编译方法

### 使用 GCC 直接编译

```bash
gcc -g -o main main.c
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

**输出**:
```
Starting program...
About to crash...
Segmentation fault (core dumped)
```

## GDB 调试步骤

### 第 1 步：启动 GDB

```bash
gdb ./main
```

### 第 2 步：运行程序（带参数）

```gdb
(gdb) run
```

程序会崩溃并显示错误信息：
```
Program received signal SIGSEGV, Segmentation fault.
0x0000555555555149 in dangerous_function () at main.c:6
6	    *ptr = 100;
```

### 第 3 步：查看崩溃位置

```gdb
(gdb) backtrace
#0  dangerous_function () at main.c:6
#1  0x0000555555555169 in main () at main.c:12
```

### 第 4 步：查看变量状态

```gdb
(gdb) print ptr
$1 = (int *) 0x0
(gdb) info locals
ptr = (int *) 0x0
```

可以看到 `ptr` 的值是 `0x0`（NULL 指针）。

### 第 5 步：检查寄存器

```gdb
(gdb) info registers
```

查看崩溃时的寄存器状态，可以发现试图向地址 0 写入数据。

### 第 6 步：设置断点进行调试

```gdb
(gdb) break dangerous_function
(gdb) run
(gdb) next
(gdb) next
(gdb) print ptr
```

在崩溃前查看指针状态。

## 预期输出

```
Starting program...
About to crash...
Segmentation fault (core dumped)
```

## 修复建议

### 方案 1：分配内存

```c
void dangerous_function() {
    int *ptr = (int *)malloc(sizeof(int));
    if (ptr == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    *ptr = 100;
    printf("*ptr = %d\n", *ptr);
    free(ptr);
}
```

### 方案 2：使用栈变量

```c
void dangerous_function() {
    int value;
    int *ptr = &value;
    *ptr = 100;
    printf("*ptr = %d\n", *ptr);
}
```

### 方案 3：添加空指针检查

```c
void dangerous_function() {
    int *ptr = NULL;
    if (ptr == NULL) {
        printf("Error: ptr is NULL\n");
        return;
    }
    *ptr = 100;
}
```

## 学习要点

1. **段错误识别**: 学习识别 SIGSEGV 信号和段错误错误信息
2. **崩溃定位**: 使用 `backtrace` 命令找到崩溃的具体位置
3. **变量检查**: 学习检查指针变量的值（特别是 NULL 和无效地址）
4. **内存管理**: 理解指针必须指向有效内存才能使用
