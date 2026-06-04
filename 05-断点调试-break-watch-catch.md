# 第五章：断点调试 - break / watch / catch

## 本章目标

通过本章的学习，您将能够：
- 熟练使用各种类型的断点（行号、函数、条件、临时等）
- 掌握 watch 监视点的使用方法
- 了解 catch 捕获点的应用场景
- 学会管理和维护断点（查看、删除、禁用、启用）

---

## 必备前置知识

在学习本章之前，您需要具备以下知识：
1. 基本的 C 语言编程能力
2. 已经了解如何启动和退出 GDB
3. 了解编译时需要加上 `-g` 选项生成调试信息
4. 对程序执行流程有基本认识

---

## 核心概念

### 什么是断点

断点（Breakpoint）是调试器中最基本的概念。当程序执行到断点位置时，程序会暂停执行，将控制权交给调试器，让程序员可以检查程序状态。

### 断点类型

| 类型 | 说明 | 示例 |
|------|------|------|
| 行号断点 | 在源码的特定行号处暂停 | `break 10` |
| 函数断点 | 在函数入口处暂停 | `break main` |
| 文件行号断点 | 在特定文件的特定行暂停 | `break file.c:10` |
| 条件断点 | 满足条件时才暂停 | `break 10 if i==5` |
| 临时断点 | 触发一次后自动删除 | `tbreak 10` |
| 线程断点 | 在特定线程处暂停 | `break 10 thread 2` |

### watch 监视点（数据断点）

监视点是一种特殊的断点，当被监视的表达式的值发生变化时，程序会暂停。这对于追踪变量何时被修改非常有用。

### catch 捕获点

捕获点用于捕获特定的运行时事件，如异常抛出、系统调用等。

---

## 常用命令详解

### break - 设置断点

```bash
# 在函数入口处设置断点
break 函数名
break main

# 在当前文件的特定行设置断点
break 行号
break 10

# 在指定文件的特定行设置断点
break 文件名:行号
break test.c:10

# 设置条件断点（满足条件时才触发）
break 行号 if 条件
break 15 if x > 100

# 在特定线程设置断点
break 行号 thread 线程号
break 20 thread 1
```

### tbreak - 临时断点

```bash
# 临时断点，触发一次后自动删除
tbreak 行号
tbreak 函数名
```

### 断点管理命令

```bash
# 查看所有断点信息
info breakpoints
info break                    # 简写

# 删除断点
delete 断点编号               # 删除指定断点
delete                        # 删除所有断点

# 禁用断点（断点保留但不生效）
disable 断点编号              # 禁用指定断点
disable                       # 禁用所有断点

# 启用断点
enable 断点编号               # 启用指定断点
enable                        # 启用所有断点

# 一次性启用（触发后自动禁用）
enable once 断点编号          # 触发一次后自动禁用

# 忽略前N次触发
ignore 断点编号 次数          # 前N次触发不暂停
```

### watch - 监视点

```bash
# 监视变量值的变化
watch 变量名
watch x

# 监视变量的读取操作
rwatch 变量名
rwatch x

# 监视变量的读写操作
awatch 变量名
awatch x

# 查看所有监视点
info watchpoints
```

### catch - 捕获点

```bash
# 捕获异常抛出
catch throw

# 捕获异常处理
catch catch

# 捕获系统调用
catch syscall

# 查看所有捕获点
info catch
```

### condition - 设置条件

```bash
# 为现有断点设置条件
condition 断点编号 条件
condition 1 x > 10

# 删除断点的条件（使其成为普通断点）
condition 断点编号
```

### commands - 断点命令序列

```bash
# 当断点触发时自动执行一系列命令
commands 断点编号
> print x
> print y
> continue
> end
```

---

## 示例代码

创建文件 `breakpoint_demo.c`：

```c
#include <stdio.h>
#include <stdlib.h>

// 计算阶乘
long factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

// 判断是否为素数
int is_prime(int num) {
    if (num <= 1) {
        return 0;
    }
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

// 查找数组中的最大值
int find_max(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int main() {
    int numbers[] = {3, 7, 2, 9, 5, 8, 1, 6, 4};
    int size = sizeof(numbers) / sizeof(numbers[0]);
    
    printf("=== 断点调试演示 ===\n");
    
    // 演示1：阶乘计算
    for (int i = 0; i <= 5; i++) {
        long result = factorial(i);
        printf("%d! = %ld\n", i, result);
    }
    
    // 演示2：素数判断
    printf("\n1-20之间的素数：");
    for (int i = 1; i <= 20; i++) {
        if (is_prime(i)) {
            printf("%d ", i);
        }
    }
    printf("\n");
    
    // 演示3：查找最大值
    int max = find_max(numbers, size);
    printf("\n数组最大值：%d\n", max);
    
    // 演示4：条件分支
    int x = 10;
    int y = 20;
    int result;
    
    if (x > y) {
        result = x - y;
    } else if (x < y) {
        result = y - x;
    } else {
        result = 0;
    }
    printf("\nx=%d, y=%d, 差值=%d\n", x, y, result);
    
    return 0;
}
```

---

## 实际调试步骤

### 步骤1：编译程序

```bash
gcc -g -o breakpoint_demo breakpoint_demo.c
```

### 步骤2：启动 GDB

```bash
gdb ./breakpoint_demo
```

### 步骤3：设置各种断点

```bash
# 在 main 函数设置断点
(gdb) break main
Breakpoint 1 at 0x4011a5: file breakpoint_demo.c, line 42.

# 在 factorial 函数设置断点
(gdb) break factorial
Breakpoint 2 at 0x401146: file breakpoint_demo.c, line 6.

# 在第 12 行设置断点
(gdb) break 12
Breakpoint 3 at 0x401160: file breakpoint_demo.c, line 12.

# 设置条件断点：当 i == 3 时暂停
(gdb) break 49 if i == 3
Breakpoint 4 at 0x4011cd: file breakpoint_demo.c, line 49.

# 查看所有断点
(gdb) info break
Num     Type           Disp Enb Address            What
1       breakpoint     keep y   0x00000000004011a5 in main at breakpoint_demo.c:42
2       breakpoint     keep y   0x0000000000401146 in factorial at breakpoint_demo.c:6
3       breakpoint     keep y   0x0000000000401160 in is_prime at breakpoint_demo.c:12
4       breakpoint     keep y   0x00000000004011cd in main at breakpoint_demo.c:49
        stop only if i == 3
```

### 步骤4：运行程序并观察断点触发

```bash
(gdb) run
Starting program: /path/to/breakpoint_demo

Breakpoint 1, main () at breakpoint_demo.c:42
42      int main() {

# 继续执行
(gdb) continue
Continuing.

Breakpoint 2, factorial (n=0) at breakpoint_demo.c:6
6       if (n <= 1) {

# 继续执行，观察条件断点
(gdb) continue
Continuing.
0! = 1
1! = 1
2! = 2
3! = 6
4! = 24
5! = 120

Breakpoint 4, main () at breakpoint_demo.c:49
49      for (int i = 1; i <= 20; i++) {
```

### 步骤5：使用临时断点

```bash
# 删除现有断点
(gdb) delete 1 2 3 4

# 设置临时断点
(gdb) tbreak find_max
Breakpoint 5 at 0x401176: file breakpoint_demo.c, line 28.

(gdb) continue
Continuing.

Breakpoint 5, find_max (arr=0x7fffffffe3a0, size=9) at breakpoint_demo.c:28
28      int max = arr[0];

# 再次继续，断点已自动删除
(gdb) continue
Continuing.
数组最大值：9
```

### 步骤6：使用 watch 监视变量

```bash
(gdb) break 28
(gdb) run
(gdb) watch max
Hardware watchpoint 6: max

(gdb) continue
Hardware watchpoint 6: max

Old value = 0
New value = 3
find_max (arr=0x7fffffffe3a0, size=9) at breakpoint_demo.c:30
30      for (int i = 1; i < size; i++) {
```

### 步骤7：禁用和启用断点

```bash
(gdb) info break
Num     Type           Disp Enb Address            What
7       hw watchpoint  keep y                       max

# 禁用监视点
(gdb) disable 7

# 查看状态变化
(gdb) info break
Num     Type           Disp Enb Address            What
7       hw watchpoint  keep n                       max

# 重新启用
(gdb) enable 7
```

---

## 常见错误

### 错误1：break 后跟错误的行号

```bash
# 错误：行号不存在
(gdb) break 1000
No symbol table is loaded.  Use the "file" command.

# 正确：先查看文件内容确认行号
(gdb) list 1,20
```

### 错误2：条件表达式错误

```bash
# 错误：语法错误
(gdb) break 10 if x = 5
Ambiguous input operation - (followed by non-ambigous symbol: '='): 

# 正确：使用 == 比较
(gdb) break 10 if x == 5
```

### 错误3：在没有调试信息的程序中设置断点

```bash
# 错误：程序没有 -g 编译
(gdb) break main
No symbol table is loaded.  Use the "file" command.

# 解决：重新编译程序，加上 -g 选项
gcc -g -o program program.c
```

### 错误4：watch 监视的变量不在作用域内

```bash
# 错误：变量尚未定义
(gdb) watch temp
No symbol "temp" in current context.

# 解决：在变量定义后设置监视点
```

---

## 本章练习

### 练习1：基础断点操作
编写一个程序，包含至少3个函数。使用 GDB 设置不同类型的断点，然后运行程序观察断点触发。

**要求：**
- 在 main 函数入口设置断点
- 在其中一个函数的第5行设置断点
- 使用临时断点在另一个函数设置断点

### 练习2：条件断点实践
编写一个包含循环的程序，使用条件断点在循环变量达到特定值时暂停。

**要求：**
- 程序包含一个从0到99的循环
- 设置条件断点，使程序在 i == 50 时暂停
- 使用 `ignore` 命令让程序忽略前10次断点触发

### 练习3：watch 监视点
编写一个程序，使用 watch 监视点追踪变量何时被修改。

**要求：**
- 定义一个全局变量
- 在多个函数中修改该变量
- 使用 watch 监视变量变化
- 使用 rwatch 监视变量何时被读取

---

## 小结

本章我们学习了 GDB 中断点调试的核心内容：

| 命令 | 功能 |
|------|------|
| `break` | 设置断点 |
| `tbreak` | 设置临时断点 |
| `watch` | 设置数据监视点 |
| `catch` | 设置捕获点 |
| `info break` | 查看所有断点 |
| `delete` | 删除断点 |
| `disable/enable` | 禁用/启用断点 |
| `condition` | 设置断点条件 |
| `ignore` | 忽略前N次触发 |

掌握断点调试是成为高效调试者的关键。通过合理使用各种断点类型，您可以快速定位程序中的问题所在。在下一章中，我们将学习如何控制程序的单步执行。
