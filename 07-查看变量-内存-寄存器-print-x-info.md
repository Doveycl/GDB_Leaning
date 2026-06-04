# 第七章：查看变量、内存、寄存器 - print / x / info

## 本章目标

通过本章的学习，您将能够：
- 熟练使用 print 命令查看和修改各种类型的变量
- 掌握 x 命令查看内存内容
- 使用 info 命令查看寄存器、参数、局部变量等信息
- 学会使用 display 命令自动显示变量

---

## 必备前置知识

在学习本章之前，您需要具备以下知识：
1. 已经掌握断点设置和执行控制命令
2. 了解 C 语言的基本数据类型（int, char, float, pointer 等）
3. 理解内存地址和指针的概念
4. 了解十六进制、八进制、二进制表示法

---

## 核心概念

### print 的格式化输出

`print` 命令可以使用不同的格式说明符来控制输出格式：
- `/x` - 十六进制
- `/d` - 十进制（默认）
- `/o` - 八进制
- `/t` - 二进制
- `/f` - 浮点数
- `/c` - 字符
- `/s` - 字符串

### x 命令查看内存

`x` 命令的格式：`x/[长度][格式][单位] 地址`

- 长度：要显示的单元数量
- 格式：x(十六进制), d(十进制), s(字符串), i(指令)
- 单位：b(字节), h(半字), w(字), g(双字)

### info 查看各种信息

`info` 命令是一个信息查询的总命令，可以查看：
- 寄存器值
- 函数参数
- 局部变量
- 断点信息
- 堆栈信息

### display 自动显示

`display` 命令可以在每次程序暂停时自动显示指定表达式的值，避免重复输入 print 命令。

---

## 常用命令详解

### print - 打印变量值

```bash
# 基本打印
print 变量名
print x

# 打印数组
print 变量名@长度
print arr@10          # 打印 arr 的前10个元素

# 格式化输出
print /x 变量名       # 十六进制
print /d 变量名       # 十进制
print /o 变量名       # 八进制
print /t 变量名       # 二进制
print /f 变量名       # 浮点数
print /c 变量名       # 字符
print /s 变量名       # 字符串
print /p 变量名       # 指针

# 地址相关
print &变量名         # 取地址
print *指针           # 解引用

# 修改变量
print 变量名 = 值
set variable 变量名 = 值
```

### x - 查看内存

```bash
# 查看内存内容
x 地址

# 查看10个十六进制单元（4字节为一个单元）
x/10x 地址

# 查看字符串
x/10s 地址

# 查看汇编指令
x/10i 地址

# 更多格式
x/4xb 0x7fffffffe000    # 4个字节，十六进制
x/2wh 0x7fffffffe000    # 2个半字（2字节），十六进制
x/10dw 0x7fffffffe000   # 10个字（4字节），十进制
```

### info - 查看信息

```bash
# 查看所有寄存器
info registers

# 查看特定寄存器
info registers eax
info registers ebx

# 查看函数参数
info args

# 查看局部变量
info locals

# 查看当前帧的异常处理
info catch

# 查看所有浮点寄存器
info float-registers
```

### display - 自动显示

```bash
# 设置自动显示
display 变量名
display x
display/i $pc      # 自动显示当前指令

# 查看自动显示列表
info display

# 取消自动显示
undisplay 编号

# 禁用/启用自动显示
disable display 编号
enable display 编号
```

---

## 示例代码

创建文件 `inspect_demo.c`：

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 全局变量
int global_var = 100;
static int static_var = 200;

// 结构体定义
struct Point {
    int x;
    int y;
};

struct Person {
    char name[50];
    int age;
    float salary;
    struct Point address;
};

// 字符串操作
void string_demo() {
    char str[] = "Hello, GDB!";
    char *ptr = "Pointer String";
    char buffer[100];
    
    strcpy(buffer, str);
    printf("字符串: %s\n", str);
    printf("指针: %s\n", ptr);
}

// 数组操作
void array_demo() {
    int arr[10];
    for (int i = 0; i < 10; i++) {
        arr[i] = i * i;
    }
    
    printf("数组: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// 指针操作
void pointer_demo() {
    int a = 42;
    int *p = &a;
    int **pp = &p;
    
    printf("a = %d\n", a);
    printf("p = %p, *p = %d\n", p, *p);
    printf("pp = %p, *pp = %p, **pp = %d\n", pp, *pp, **pp);
}

// 结构体操作
void struct_demo() {
    struct Person person = {
        "张三",
        25,
        8500.50,
        {100, 200}
    };
    
    printf("姓名: %s\n", person.name);
    printf("年龄: %d\n", person.age);
    printf("工资: %.2f\n", person.salary);
    printf("地址: (%d, %d)\n", person.address.x, person.address.y);
}

// 动态内存
void dynamic_demo() {
    int *dynamic_arr = malloc(5 * sizeof(int));
    if (dynamic_arr == NULL) {
        return;
    }
    
    for (int i = 0; i < 5; i++) {
        dynamic_arr[i] = (i + 1) * 10;
    }
    
    printf("动态数组: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", dynamic_arr[i]);
    }
    printf("\n");
    
    free(dynamic_arr);
}

int main() {
    printf("=== 变量查看演示 ===\n\n");
    
    // 局部变量
    int local_var = 300;
    float float_var = 3.14159;
    char char_var = 'A';
    
    // 演示各种数据类型
    printf("全局变量: %d\n", global_var);
    printf("静态变量: %d\n", static_var);
    printf("局部变量: %d\n", local_var);
    printf("浮点变量: %f\n", float_var);
    printf("字符变量: %c\n", char_var);
    
    // 调用各个演示函数
    string_demo();
    array_demo();
    pointer_demo();
    struct_demo();
    dynamic_demo();
    
    // 指针演示
    int *heap_ptr = malloc(sizeof(int));
    *heap_ptr = 999;
    printf("\n堆内存值: %d\n", *heap_ptr);
    printf("堆内存地址: %p\n", heap_ptr);
    free(heap_ptr);
    
    return 0;
}
```

---

## 实际调试步骤

### 步骤1：编译和启动

```bash
gcc -g -o inspect_demo inspect_demo.c
gdb ./inspect_demo
```

### 步骤2：使用 print 查看基本变量

```bash
# 在变量定义后设置断点
(gdb) break 83
(gdb) run

# 查看整数
(gdb) print local_var
$1 = 300

# 查看不同格式
(gdb) print /x local_var
$2 = 0x12c

(gdb) print /o local_var
$3 = 0454

(gdb) print /t local_var
$4 = 100101100

# 查看浮点数
(gdb) print float_var
$5 = 3.14158988

(gdb) print /f float_var
$6 = 3.14158988

# 查看字符
(gdb) print char_var
$7 = 65 'A'

(gdb) print /c char_var
$8 = 65 'A'
```

### 步骤3：查看全局和静态变量

```bash
(gdb) print global_var
$9 = 100

(gdb) print static_var
$10 = 200

# 查看地址
(gdb) print &global_var
$11 = (int *) 0x60104c <global_var>
```

### 步骤4：查看数组

```bash
# 在 array_demo 函数设置断点
(gdb) break array_demo
(gdb) run

# 运行到数组赋值完成后
(gdb) break 36
(gdb) continue

# 查看整个数组
(gdb) print arr
$12 = {0, 1, 4, 9, 16, 25, 36, 49, 64, 81}

# 查看数组前5个元素
(gdb) print arr@5
$13 = {0, 1, 4, 9, 16}

# 使用 x 命令查看数组内存
(gdb) x/10dw &arr[0]
0x7fffffffe2a0: 0       1       4       9
0x7fffffffe2b0: 16      25      36      49
0x7fffffffe2c0: 64      81
```

### 步骤5：查看字符串

```bash
# 在 string_demo 函数设置断点
(gdb) break string_demo
(gdb) run

# 查看字符串
(gdb) print str
$14 = "Hello, GDB!"

(gdb) print ptr
$15 = 0x4007f4 "Pointer String"

# 查看内存中的字符串
(gdb) x/s &str
0x7fffffffe2b0: "Hello, GDB!"

(gdb) x/20cb &str
0x7fffffffe2b0: 72 'H'   101 'e'   108 'l'   108 'l'   111 'o'   44 ','   32 ' '   71 'G'
0x7fffffffe2b8: 68 'D'   66 'B'   33 '!'   0 '\000' 32 ' '   80 'P'   111 'o'   105 'i'
0x7fffffffe2c0: 110 'n'  116 't'  101 'e'   114 'r'   32 ' '   83 'S'   116 't'   114 'r'
```

### 步骤6：查看指针

```bash
# 在 pointer_demo 函数设置断点
(gdb) break pointer_demo
(gdb) run

(gdb) break 54
(gdb) continue

# 查看指针值
(gdb) print a
$16 = 42

(gdb) print p
$17 = (int *) 0x7fffffffe2ac

(gdb) print *p
$18 = 42

(gdb) print pp
$19 = (int **) 0x7fffffffe2a0

(gdb) print **pp
$20 = 42

# 查看地址
(gdb) print &a
$21 = (int *) 0x7fffffffe2ac
```

### 步骤7：查看结构体

```bash
# 在 struct_demo 函数设置断点
(gdb) break struct_demo
(gdb) run

(gdb) break 67
(gdb) continue

# 查看整个结构体
(gdb) print person
$22 = {name = "张三", '\000' <repeats 47 times>, age = 25, salary = 8500.5, address = {x = 100, y = 200}}

# 查看结构体成员
(gdb) print person.name
$23 = "张三"

(gdb) print person.age
$24 = 25

(gdb) print person.salary
$25 = 8500.5

(gdb) print person.address
$26 = {x = 100, y = 200}

(gdb) print person.address.x
$27 = 100
```

### 步骤8：使用 info 命令

```bash
# 查看寄存器
(gdb) info registers
rax            0x0                 0
rbx            0x0                 0
rcx            0x4007f4            4196340
rdx            0x7fffffffe3a8      140737488348072
rsi            0x1                 1
rdi            0x7fffffffe398      140737488348056
rbp            0x7fffffffe2d0      0x7fffffffe2d0
rsp            0x7fffffffe2b0      0x7fffffffe2b0
...

# 查看特定寄存器
(gdb) info registers rax
rax            0x0                 0

# 查看函数参数
(gdb) info args
No args.

# 查看局部变量
(gdb) info locals
str = "Hello, GDB!", '\000' <repeats 49 times>
ptr = 0x4007f4 "Pointer String"
buffer = "Hello, GDB!", '\000' <repeats 98 times>
```

### 步骤9：使用 display 自动显示

```bash
# 设置自动显示
(gdb) display str
1: str = "Hello, GDB!"

(gdb) display ptr
2: ptr = 0x4007f4 "Pointer String"

# 查看自动显示列表
(gdb) info display
Auto-display expressions now in effect:
Num Enb Expression
1:   y   str
2:   y   ptr

# 单步执行时会自动显示
(gdb) next
26         printf("字符串: %s\n", str);
1: str = "Hello, GDB!"
2: ptr = 0x4007f4 "Pointer String"

# 禁用自动显示
(gdb) disable display 1

# 取消自动显示
(gdb) undisplay 2
```

### 步骤10：修改变量值

```bash
# 修改变量
(gdb) print local_var = 500
$28 = 500

# 使用 set variable
(gdb) set variable local_var = 600
(gdb) print local_var
$29 = 600

# 修改数组元素
(gdb) print arr[0] = 999
$30 = 999
(gdb) print arr
$31 = {999, 1, 4, 9, 16, 25, 36, 49, 64, 81}
```

---

## 常见错误

### 错误1：查看未初始化的变量

```bash
# 变量未初始化时查看
(gdb) print uninit_var
$1 = 0              # 可能是0，也可能是随机值

# 或者更糟的情况
(gdb) print uninit_ptr
$2 = (int *) 0x4005a0   # 未初始化的指针可能是无效地址
```

**解决方案**：确保变量已初始化后再查看。

### 错误2：指针解引用错误

```bash
# 错误：解引用无效指针
(gdb) print *invalid_ptr
Cannot access memory at address 0x0

# 错误：类型不匹配
(gdb) print *int_ptr
$1 = 42

(gdb) print *(float*)int_ptr
$2 = 2.88752819e-43    # 数据被错误解释
```

**解决方案**：确保指针有效且类型正确。

### 错误3：查看超出范围的数组

```bash
# 错误：查看数组越界
(gdb) print arr[100]
$1 = 0     # 可能是0，但这是未定义行为

# 使用 x 命令时超出范围
(gdb) x/100dw arr
# 可能导致段错误或显示垃圾数据
```

**解决方案**：始终注意数组边界。

### 错误4：混淆地址和值

```bash
# 打印地址
(gdb) print &x
$1 = (int *) 0x7fffffffe2ac

# 打印值
(gdb) print x
$2 = 42

# 解引用指针
(gdb) print *ptr
$3 = 42
```

**解决方案**：明确您要查看的是地址还是值。

---

## 本章练习

### 练习1：基本数据类型查看

编写一个程序，定义各种基本数据类型（int, float, char, double, short, long），然后使用 GDB 的 print 命令以不同格式查看它们的值。

**要求：**
- 使用 /x, /d, /o, /t 格式查看整数
- 使用 /f, /e 格式查看浮点数
- 使用 /c 格式查看字符
- 查看每个变量的内存地址

### 练习2：数组和字符串操作

编写一个程序，包含数组和字符串操作，然后使用 GDB 查看内存内容。

**要求：**
- 使用 `print arr@N` 查看数组
- 使用 `x` 命令查看数组内存
- 使用 `x/s` 查看字符串
- 使用 `x/4xb` 查看字节内容

### 练习3：结构体和指针

编写一个包含嵌套结构体和指针的程序，然后使用 GDB 深入查看结构体内容。

**要求：**
- 定义包含指针成员的结构体
- 使用 `print` 查看整个结构体
- 使用 `print` 查看结构体成员
- 使用 `x` 命令查看结构体内存布局
- 使用 `display` 自动显示结构体变化

---

## 小结

本章我们学习了 GDB 中查看和修改程序状态的核心命令：

| 命令 | 功能 |
|------|------|
| `print` | 打印变量值，支持格式化输出 |
| `x` | 查看内存内容 |
| `info registers` | 查看寄存器值 |
| `info args` | 查看函数参数 |
| `info locals` | 查看局部变量 |
| `display` | 设置自动显示 |
| `undisplay` | 取消自动显示 |
| `set variable` | 修改变量值 |

掌握这些命令可以让您深入了解程序的运行状态，快速定位问题所在。记住常用的格式化选项：
- `/x` 十六进制
- `/d` 十进制
- `/s` 字符串
- `/i` 指令

在下一章中，我们将学习如何查看和分析函数调用栈，这对于理解程序的执行流程和调试崩溃问题非常重要。
