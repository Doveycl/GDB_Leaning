# 第八章：函数调用栈 - backtrace / frame / up / down

## 本章目标

通过本章的学习，您将能够：
- 理解函数调用栈的概念和工作原理
- 熟练使用 backtrace 命令查看调用栈
- 掌握 frame 命令切换栈帧
- 学会使用 up/down 命令在栈帧间导航
- 能够分析和定位程序崩溃位置

---

## 必备前置知识

在学习本章之前，您需要具备以下知识：
1. 已经掌握前几章的 GDB 基础命令
2. 了解函数调用的基本概念
3. 理解递归函数的工作原理
4. 对内存中的栈有基本认识

---

## 核心概念

### 什么是函数调用栈

函数调用栈（Call Stack）是程序运行时用于管理函数调用的数据结构。每当一个函数被调用时，系统会为该函数创建一个栈帧（Stack Frame），用于存储：
- 函数的参数
- 局部变量
- 返回地址
- 上一个栈帧的指针

### 栈帧的概念

栈帧（Stack Frame）是函数调用栈中的一个单元，每个函数调用对应一个栈帧。栈帧包含：
- 函数参数
- 局部变量
- 保存的寄存器
- 返回地址

栈帧的增长方向是从高地址到低地址（在大多数系统上）。

### 如何定位崩溃位置

当程序崩溃（如段错误）时，使用 `backtrace` 可以显示：
1. 程序崩溃时的完整调用链
2. 每个函数的参数值
3. 崩溃发生的具体位置

### 如何从业务逻辑追踪问题

通过调用栈，您可以：
1. 从高层业务函数追踪到低层实现
2. 查看每层函数的参数和局部变量
3. 理解程序的执行流程

---

## 常用命令详解

### backtrace / bt - 查看调用栈

```bash
# 查看完整的调用栈
backtrace
bt

# 查看调用栈和局部变量
backtrace full
bt full

# 查看前 n 帧
backtrace n
bt 5          # 只显示前5帧

# 以更详细的格式显示
backtrace -frame-arguments full
```

### frame - 切换栈帧

```bash
# 切换到第 n 帧（从0开始计数）
frame n
frame 0       # 切换到当前帧（崩溃点）
frame 1       # 切换到调用当前函数的函数
frame 2       # 再上一层

# 切换到指定函数
frame 函数名
frame main    # 切换到 main 函数的栈帧

# 查看当前帧信息
frame
```

### up / down - 在栈帧间移动

```bash
# 向上移动 n 帧（向调用者方向）
up
up 2

# 向下移动 n 帧（向被调用者方向）
down
down 2
```

### info frame - 查看帧信息

```bash
# 查看当前帧的详细信息
info frame

# 查看指定地址的帧信息
info frame 地址
info frame 0x7fffffffe2d0
```

### info args / info locals - 查看帧内容

```bash
# 查看当前函数的参数
info args

# 查看当前函数的局部变量
info locals

# 查看当前帧的异常处理
info catch
```

---

## 示例代码

创建文件 `stack_demo.c`：

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 层级1：底层处理函数
void process_data(int data, char *buffer) {
    int result = data * 2;
    char local_buf[100];
    
    sprintf(local_buf, "Processed: %d", result);
    strcpy(buffer, local_buf);
    
    printf("处理完成: %s\n", buffer);
}

// 层级2：中间业务逻辑
int calculate(int a, int b, int operation) {
    int result;
    
    switch (operation) {
        case 1:
            result = a + b;
            break;
        case 2:
            result = a - b;
            break;
        case 3:
            result = a * b;
            break;
        case 4:
            if (b != 0) {
                result = a / b;
            } else {
                result = 0;
            }
            break;
        default:
            result = 0;
    }
    
    return result;
}

// 层级3：高层业务函数
void business_logic(void) {
    int x = 10, y = 5;
    int operations[] = {1, 2, 3, 4};
    char result_str[100];
    
    for (int i = 0; i < 4; i++) {
        int result = calculate(x, y, operations[i]);
        process_data(result, result_str);
    }
}

// 递归函数示例
long factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

// 递归函数示例2：斐波那契
long fibonacci(int n) {
    if (n <= 0) {
        return 0;
    }
    if (n == 1) {
        return 1;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// 故意制造崩溃的函数
void crash_demo(void) {
    int *invalid_ptr = NULL;
    *invalid_ptr = 42;  // 这里会崩溃
}

// 多层调用示例
void level3(void) {
    printf("在 level3 中\n");
    int *ptr = NULL;
    *ptr = 100;  // 崩溃点
}

void level2(void) {
    printf("在 level2 中\n");
    level3();
}

void level1(void) {
    printf("在 level1 中\n");
    level2();
}

int main(int argc, char *argv[]) {
    printf("=== 函数调用栈演示 ===\n\n");
    
    // 演示1：基本调用栈
    printf("演示1：基本调用栈\n");
    business_logic();
    
    // 演示2：递归调用栈
    printf("\n演示2：递归调用栈\n");
    long fact_result = factorial(5);
    printf("5! = %ld\n", fact_result);
    
    long fib_result = fibonacci(5);
    printf("fibonacci(5) = %ld\n", fib_result);
    
    // 演示3：多层调用
    printf("\n演示3：多层调用\n");
    level1();
    
    // 注意：下面的代码会导致崩溃，取消注释可以测试
    // crash_demo();
    
    return 0;
}
```

---

## 实际调试步骤

### 步骤1：编译和启动

```bash
gcc -g -o stack_demo stack_demo.c
gdb ./stack_demo
```

### 步骤2：查看基本调用栈

```bash
# 在 business_logic 函数设置断点
(gdb) break business_logic
(gdb) run

# 查看调用栈
(gdb) bt
#0  business_logic () at stack_demo.c:45
#1  0x00000000004012a7 in main () at stack_demo.c:102

# 查看更详细的调用栈
(gdb) bt full
#0  business_logic () at stack_demo.c:45
        x = 10
        y = 5
        operations = {1, 2, 3, 4}
        result_str = "\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
        i = 0
        result = 0
#1  0x00000000004012a7 in main () at stack_demo.c:102
        argc = 1
        argv = 0x7fffffffe3a8
```

### 步骤3：切换栈帧

```bash
# 当前在 frame 0 (business_logic)
(gdb) frame
#0  business_logic () at stack_demo.c:45
45      int x = 10, y = 5;

# 切换到 frame 1 (main)
(gdb) frame 1
#1  0x00000000004012a7 in main () at stack_demo.c:102
102     business_logic();

# 查看 main 函数的局部变量
(gdb) info locals
argc = 1
argv = 0x7fffffffe3a8

# 返回 frame 0
(gdb) frame 0
#0  business_logic () at stack_demo.c:45
45      int x = 10, y = 5;
```

### 步骤4：使用 up/down 命令

```bash
# 向上移动（向调用者方向）
(gdb) up
#1  0x00000000004012a7 in main () at stack_demo.c:102
102     business_logic();

# 继续向上（已经是顶层）
(gdb) up
Initial frame selected; you cannot go up.

# 向下移动（向被调用者方向）
(gdb) down
#0  business_logic () at stack_demo.c:45
45      int x = 10, y = 5;

# 使用数字参数
(gdb) up 2
#2  ...
```

### 步骤5：分析递归调用栈

```bash
# 在 factorial 函数设置断点
(gdb) break factorial
(gdb) run

# 查看递归调用栈
(gdb) bt
#0  factorial (n=5) at stack_demo.c:54
#1  0x00000000004012d4 in main () at stack_demo.c:107

(gdb) continue
#0  factorial (n=4) at stack_demo.c:54
#1  0x00000000004012f3 in factorial (n=5) at stack_demo.c:58
#2  0x00000000004012d4 in main () at stack_demo.c:107

(gdb) continue
#0  factorial (n=3) at stack_demo.c:54
#1  0x00000000004012f3 in factorial (n=4) at stack_demo.c:58
#2  0x00000000004012f3 in factorial (n=5) at stack_demo.c:58
#3  0x00000000004012d4 in main () at stack_demo.c:107

# 查看每层的参数
(gdb) frame 0
(gdb) print n
$1 = 3

(gdb) frame 1
(gdb) print n
$2 = 4

(gdb) frame 2
(gdb) print n
$3 = 5
```

### 步骤6：定位崩溃位置

```bash
# 启用 crash_demo 中的崩溃代码
(gdb) break 65
(gdb) run

# 程序会崩溃
Program received signal SIGSEGV, Segmentation fault.
0x00000000004011c8 in crash_demo () at stack_demo.c:65
65      *invalid_ptr = 42;

# 查看调用栈
(gdb) bt
#0  0x00000000004011c8 in crash_demo () at stack_demo.c:65
#1  0x0000000000401324 in main () at stack_demo.c:113

# 查看崩溃点的代码
(gdb) list
60      void crash_demo(void) {
61          int *invalid_ptr = NULL;
62          printf("准备崩溃...\n");
63          // 故意制造空指针解引用
64          // 下面这行会导致段错误
65          *invalid_ptr = 42;
66      }

# 查看当前帧信息
(gdb) info frame
Stack level 0, frame at 0x7fffffffe2b0:
 eip = 0x4011c8 in crash_demo (stack_demo.c:65); saved eip = 0x401324
 called by frame at 0x7fffffffe2d0, caller of frame at 0x7fffffffe2b0
 source language c.
 Arglist at 0x7fffffffe2a8, args:
 Locals at 0x7fffffffe2a8, Previous frame's sp is 0x7fffffffe2b0
 Saved registers:
  ebp at 0x7fffffffe2a8, eip at 0x7fffffffe2ac
```

### 步骤7：分析多层调用崩溃

```bash
# 运行到多层调用崩溃
(gdb) break level3
(gdb) run

# 崩溃后查看调用栈
(gdb) bt
#0  level3 () at stack_demo.c:76
#1  0x0000000000401210 in level2 () at stack_demo.c:82
#2  0x0000000000401224 in level1 () at stack_demo.c:88
#3  0x0000000000401340 in main () at stack_demo.c:118

# 逐层查看
(gdb) frame 0
(gdb) info locals
ptr = (int *) 0x0

(gdb) frame 1
(gdb) info locals
No locals.

(gdb) frame 2
(gdb) info locals
No locals.

(gdb) frame 3
(gdb) info locals
argc = 1
argv = 0x7fffffffe3a8
```

### 步骤8：使用 info frame 查看详细信息

```bash
(gdb) frame 0
(gdb) info frame
Stack level 0, frame at 0x7fffffffe2b0:
 eip = 0x4011c8 in crash_demo (stack_demo.c:65); saved eip = 0x401324
 called by frame at 0x7fffffffe2d0, caller of frame at 0x7fffffffe2b0
 source language c.
 Arglist at 0x7fffffffe2a8, args:
 Locals at 0x7fffffffe2a8, Previous frame's sp is 0x7fffffffe2b0
 Saved registers:
  ebp at 0x7fffffffe2a8, eip at 0x7fffffffe2ac

(gdb) info frame 0x7fffffffe2d0
Stack level 1, frame at 0x7fffffffe2d0:
 eip = 0x401324 in main (stack_demo.c:113); saved eip = 0x7ffff7a3d830
 called by frame at 0x7fffffffe2f0, caller of frame at 0x7fffffffe2d0
 source language c.
 Arglist at 0x7fffffffe2c8, args: argc=1, argv=0x7fffffffe3a8
 Locals at 0x7fffffffe2c8, Previous frame's sp is 0x7fffffffe2d0
 Saved registers:
  ebp at 0x7fffffffe2c8, eip at 0x7fffffffe2cc
```

### 步骤9：在不同帧中执行命令

```bash
# 切换到 main 函数帧
(gdb) frame 3
#3  0x0000000000401340 in main () at stack_demo.c:118
118     level1();

# 查看 main 函数的参数
(gdb) info args
No args.

# 查看局部变量
(gdb) info locals
argc = 1
argv = 0x7fffffffe3a8

# 切换到崩溃帧
(gdb) frame 0
#0  level3 () at stack_demo.c:76
76      *ptr = 100;

# 查看当前帧的代码
(gdb) list
71      }
72
73      void level3(void) {
74          printf("在 level3 中\n");
75          int *ptr = NULL;
76          *ptr = 100;
77      }
```

---

## 常见错误

### 错误1：混淆栈帧编号

```bash
# 错误：不理解帧编号的方向
(gdb) bt
#0  crash_demo () at stack_demo.c:65
#1  0x0000000000401324 in main () at stack_demo.c:113

# 帧0是崩溃点，帧1是调用者
# 要查看崩溃原因，应该看帧0
# 要查看调用关系，应该看帧1
```

**解决方案**：记住帧编号是从崩溃点（帧0）开始，向调用者方向递增。

### 错误2：不理解栈帧增长方向

```bash
# 栈帧从高地址向低地址增长
# 帧0在最低地址，是最新的函数调用

(gdb) info frame
Stack level 0, frame at 0x7fffffffe2b0:  # 帧0地址
 eip = 0x4011c8

(gdb) frame 1
(gdb) info frame
Stack level 1, frame at 0x7fffffffe2d0:  # 帧1地址更高
```

**解决方案**：栈帧地址越高，调用时间越早。

### 错误3：在错误的帧中执行命令

```bash
# 错误：在崩溃帧查看不属于该函数的变量
(gdb) frame 0
(gdb) print argv
No symbol "argv" in current context.

# 正确：切换到 main 函数帧
(gdb) frame 1
(gdb) print argv
$1 = (char **) 0x7fffffffe3a8
```

**解决方案**：先切换到正确的帧，再执行查看命令。

### 错误4：递归调用栈分析错误

```bash
# 错误：认为帧编号表示递归深度
(gdb) bt
#0  factorial (n=3) at stack_demo.c:54
#1  factorial (n=4) at stack_demo.c:58
#2  factorial (n=5) at stack_demo.c:58
#3  main () at stack_demo.c:107

# 正确理解：
# 帧0：当前正在执行的 factorial(3)
# 帧1：调用 factorial(3) 的 factorial(4)
# 帧2：调用 factorial(4) 的 factorial(5)
# 帧3：调用 factorial(5) 的 main
```

**解决方案**：帧编号表示调用关系，不是递归深度。

---

## 本章练习

### 练习1：调用栈基础操作

编写一个包含三层函数调用的程序（A 调用 B，B 调用 C），在 C 函数中设置断点，然后：

**要求：**
- 使用 `bt` 查看完整调用栈
- 使用 `frame` 切换到不同帧
- 使用 `up/down` 在帧间移动
- 在每个帧中查看参数和局部变量

### 练习2：递归调用栈分析

编写一个递归函数（如斐波那契数列），在递归过程中设置断点，然后：

**要求：**
- 使用 `bt` 查看递归调用栈
- 分析每一层递归的参数变化
- 使用 `frame` 切换到不同递归层
- 理解递归的执行流程

### 练习3：崩溃定位练习

编写一个程序，故意制造一个崩溃（如空指针解引用），然后：

**要求：**
- 使用 `bt` 定位崩溃位置
- 使用 `frame` 切换到崩溃帧
- 使用 `info frame` 查看帧详细信息
- 分析崩溃原因
- 修复崩溃并验证

---

## 小结

本章我们学习了 GDB 中查看和分析函数调用栈的核心命令：

| 命令 | 功能 |
|------|------|
| `backtrace` / `bt` | 查看完整调用栈 |
| `backtrace full` | 查看调用栈和局部变量 |
| `frame n` | 切换到第 n 帧 |
| `up n` | 向上移动 n 帧 |
| `down n` | 向下移动 n 帧 |
| `info frame` | 查看当前帧详细信息 |
| `info args` | 查看当前函数参数 |
| `info locals` | 查看当前函数局部变量 |

函数调用栈是调试中最重要的工具之一。通过分析调用栈，您可以：
1. 快速定位崩溃位置
2. 理解程序的执行流程
3. 追踪函数调用关系
4. 分析递归执行过程

掌握调用栈分析是成为高效调试者的关键技能。建议多练习分析不同类型的调用栈，特别是递归和多层调用的情况。
