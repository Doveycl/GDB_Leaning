# 第18章 调试 Core Dump - 崩溃转储

## 本章目标

通过本章学习，你将掌握：
- Core Dump 的概念和作用
- 如何开启和配置 Core Dump
- 如何使用 GDB 分析 Core Dump 文件
- 从崩溃现场定位问题根因的方法

---

## 必备前置知识

在学习本章之前，请确保你已经掌握：

1. **GDB 基础操作**（第1-5章）
2. **Linux 信号机制**：SIGSEGV、SIGABRT、SIGFPE 等
3. **程序崩溃的常见原因**：空指针、数组越界、栈溢出等
4. **Linux 文件系统权限**：`ulimit`、`/proc` 文件系统

---

## 核心概念

### Core Dump 是什么

Core Dump（核心转储）是进程在异常终止时，操作系统将该进程的内存内容、寄存器状态、信号信息等完整保存到一个文件中。这个文件可以用于事后分析崩溃原因。

**核心转储包含的信息：**

| 信息类型 | 内容 |
|----------|------|
| 内存内容 | 堆、栈、数据段的完整内容 |
| 寄存器 | 崩溃时所有 CPU 寄存器的值 |
| 信号信息 | 导致崩溃的信号类型和来源 |
| 线程信息 | 所有线程的状态和调用栈 |
| 打开的文件 | 文件描述符信息 |

### 如何开启 Core Dump

#### 检查当前设置

```bash
# 查看 Core Dump 大小限制（0 表示禁用）
$ ulimit -c
0

# 查看所有资源限制
$ ulimit -a
core file size          (blocks, -c) 0
...
```

#### 开启 Core Dump

```bash
# 临时开启（当前终端有效）
$ ulimit -c unlimited

# 永久开启（写入配置文件）
# 编辑 /etc/security/limits.conf
# 添加：* soft core unlimited
# 添加：* hard core unlimited
```

#### 配置 Core Dump 文件名和路径

```bash
# 查看当前 core pattern
$ cat /proc/sys/kernel/core_pattern
core

# 设置 core dump 文件名格式
$ echo "/tmp/core.%e.%p.%t" | sudo tee /proc/sys/kernel/core_pattern

# 格式说明：
# %e - 程序文件名
# %p - 进程 PID
# %t - 崩溃时间戳
# %h - 主机名
# %u - 用户 ID
```

### Core Dump 文件分析

Core Dump 分析的基本流程：

```
崩溃发生
    ↓
生成 core 文件
    ↓
使用 GDB 加载 core 文件
    ↓
查看崩溃位置（backtrace）
    ↓
查看变量值（print）
    ↓
查看寄存器（info registers）
    ↓
定位问题根因
```

### 崩溃现场还原

GDB 加载 core 文件后，可以还原崩溃时的完整现场：
- 函数调用栈（backtrace）
- 局部变量和全局变量的值
- CPU 寄存器状态
- 内存内容
- 所有线程的状态

---

## 常用命令

### 开启 Core Dump

```bash
# 查看当前 core dump 设置
$ ulimit -c

# 开启 core dump（无限制）
$ ulimit -c unlimited

# 设置 core 文件名格式
$ echo "/tmp/core.%e.%p.%t" > /proc/sys/kernel/core_pattern
```

### 使用 GDB 分析 Core Dump

```bash
# 方法1：同时指定程序和 core 文件
$ gdb 程序路径 core文件路径

# 方法2：先启动 GDB，再指定 core 文件
$ gdb 程序路径
(gdb) core-file core文件路径

# 方法3：先启动 GDB，加载程序，再加载 core
(gdb) file 程序路径
(gdb) core-file core文件路径
```

### 查看崩溃信息

```bash
# 查看崩溃信号和位置
(gdb) bt

# 查看完整调用栈（包含局部变量）
(gdb) bt full

# 查看所有线程的调用栈
(gdb) thread apply all bt

# 查看寄存器
(gdb) info registers

# 查看特定寄存器
(gdb) print $rsp
(gdb) print $rip
```

### 查看内存内容

```bash
# 查看指定地址的内存
(gdb) x/10x 0x7fffffffe000

# 查看字符串
(gdb) x/s 0x555555558000

# 查看反汇编
(gdb) disassemble
(gdb) disassemble /m  # 混合源码和汇编
```

### 调试多线程 Core Dump

```bash
# 查看所有线程状态
(gdb) info threads

# 查看所有线程的调用栈
(gdb) thread apply all bt

# 切换到指定线程
(gdb) thread 2
(gdb) bt
```

### 调试信号相关信息

```bash
# 查看信号信息
(gdb) info signals

# 查看信号处理程序
(gdb) info handlers
```

---

## 命令解释

| 命令 | 作用 | 常用场景 |
|------|------|----------|
| `ulimit -c unlimited` | 开启 Core Dump | 程序崩溃后没有 core 文件时 |
| `gdb 程序 core文件` | 加载程序和 core 文件 | 分析崩溃现场的第一步 |
| `core-file core文件` | 在 GDB 中加载 core 文件 | 已经启动 GDB 后加载 |
| `bt` / `backtrace` | 查看当前线程调用栈 | 定位崩溃位置 |
| `bt full` | 查看完整调用栈（含局部变量） | 需要查看崩溃时变量值 |
| `thread apply all bt` | 查看所有线程调用栈 | 多线程程序崩溃分析 |
| `info registers` | 查看所有寄存器 | 分析崩溃时 CPU 状态 |
| `x/Nfx addr` | 查看内存内容 | 分析内存相关问题 |
| `print expr` | 打印表达式值 | 查看变量值 |
| `disassemble` | 反汇编当前函数 | 分析汇编级问题 |

---

## 示例代码

### 示例1：空指针解引用

```c
// file: null_ptr.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[64];
} Student;

void process_student(Student* s) {
    printf("学生ID: %d, 姓名: %s\n", s->id, s->name);
}

void analyze_string(const char* str) {
    if (str == NULL) {
        printf("字符串为空\n");
        return;
    }
    int len = strlen(str);
    printf("字符串长度: %d\n", len);
}

int main() {
    // 故意制造空指针解引用
    Student* s = NULL;
    process_student(s);  // 崩溃点

    // 不会执行到这里
    analyze_string("hello");
    return 0;
}
```

### 示例2：数组越界

```c
// file: array_overflow.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(const char* input) {
    char buffer[64];
    // 危险：没有检查输入长度
    strcpy(buffer, input);
    printf("缓冲区内容: %s\n", buffer);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("用法: %s <输入字符串>\n", argv[0]);
        return 1;
    }

    printf("输入长度: %zu\n", strlen(argv[1]));
    vulnerable_function(argv[1]);

    return 0;
}
```

### 示例3：栈溢出

```c
// file: stack_overflow.c
#include <stdio.h>

// 递归函数导致栈溢出
void infinite_recursion(int n) {
    int local_array[100];  // 每次调用分配 400 字节
    printf("递归深度: %d\n", n);
    infinite_recursion(n + 1);  // 无终止条件
}

int main() {
    printf("开始递归...\n");
    infinite_recursion(0);
    return 0;
}
```

### 示例4：双重释放

```c
// file: double_free.c
#include <stdio.h>
#include <stdlib.h>

void process_data() {
    char* data = malloc(256);
    if (data == NULL) {
        fprintf(stderr, "malloc 失败\n");
        return;
    }

    strcpy(data, "Hello, World!");
    printf("数据: %s\n", data);

    free(data);
    free(data);  // 双重释放！
}

int main() {
    printf("开始处理数据...\n");
    process_data();
    printf("处理完成\n");
    return 0;
}
```

### 示例5：使用 assert 触发崩溃

```c
// file: assert_crash.c
#include <stdio.h>
#include <assert.h>

int divide(int a, int b) {
    assert(b != 0);  // 断言 b 不为 0
    return a / b;
}

int main() {
    int result = divide(100, 0);  // 触发断言失败
    printf("结果: %d\n", result);
    return 0;
}
```

---

## 实际调试步骤

### 步骤1：开启 Core Dump

```bash
# 检查当前设置
$ ulimit -c
0

# 开启 Core Dump
$ ulimit -c unlimited

# 验证设置
$ ulimit -c
unlimited

# 配置 core 文件名格式
$ echo "/tmp/core.%e.%p.%t" | sudo tee /proc/sys/kernel/core_pattern
/tmp/core.%e.%p.%t
```

### 步骤2：编译有问题的程序

```bash
# 编译（包含调试信息）
$ gcc -g -o null_ptr null_ptr.c
```

### 步骤3：运行程序使其崩溃

```bash
$ ./null_ptr
学生ID: 0, 姓名:
Segmentation fault (core dumped)

# 检查 core 文件是否生成
$ ls -la /tmp/core.*
-rw------- 1 user user 123456 Jun  4 10:30 /tmp/core.null_ptr.12345.1717498200
```

### 步骤4：使用 GDB 分析 Core Dump

```bash
$ gdb /path/to/null_ptr /tmp/core.null_ptr.12345.1717498200
```

GDB 输出：
```
Core was generated by `./null_ptr'.
Program terminated with signal SIGSEGV, Segmentation fault.
#0  process_student (s=0x0) at null_ptr.c:14
14      printf("学生ID: %d, 姓名: %s\n", s->id, s->name);
```

### 步骤5：查看调用栈

```gdb
(gdb) bt
#0  process_student (s=0x0) at null_ptr.c:14
#1  0x00005555555551a5 in main () at null_ptr.c:24

(gdb) bt full
#0  process_student (s=0x0) at null_ptr.c:14
        s = 0x0
#1  0x00005555555551a5 in main () at null_ptr.c:24
        No locals.
```

分析：`s = 0x0`，即空指针，传入了 `NULL` 指针。

### 步骤6：查看寄存器

```gdb
(gdb) info registers
rax            0x0                 0
rbx            0x5555555551a0      93824992234912
rcx            0x555555558040      93824992247872
rdx            0x0                 0
rsi            0x0                 0
rdi            0x0                 0
...
```

### 步骤7：查看反汇编

```gdb
(gdb) disassemble /m
Dump of assembler code for function process_student:
null_ptr.c:
13      void process_student(Student* s) {
   0x0000555555555149 <+0>:     push   %rbp
   0x000055555555514a <+1>:     mov    %rsp,%rbp
   0x000055555555514d <+4>:     sub    $0x10,%rsp
   0x0000555555555151 <+8>:     mov    %rdi,-0x8(%rbp)

14      printf("学生ID: %d, 姓名: %s\n", s->id, s->name);
   0x0000555555555155 <+12>:    mov    -0x8(%rbp),%rax
   0x0000555555555159 <+16>:    mov    (%rax),%edx    ; 这里访问了 NULL 指针
...
```

### 调试多线程 Core Dump

```bash
# 如果是多线程程序崩溃
$ gdb ./multi_threaded_program /tmp/core.multi_threaded_program.12345.1717498200

(gdb) info threads
  Id   Target Id          Frame
* 1    Thread 0x7ffff7fc1740 (LWP 12345) 0x00007ffff7bca2f7 in pthread_cond_wait ()
  2    Thread 0x7ffff77c0700 (LWP 12346) 0x0000555555555190 in worker_func () at worker.c:25
  3    Thread 0x7ffff6fbf700 (LWP 12347) 0x00005555555551a0 in worker_func () at worker.c:30

(gdb) thread apply all bt
```

---

## 常见错误

### 1. Core Dump 文件没有生成

**问题**：程序崩溃了，但没有 core 文件。

**原因**：
- `ulimit -c` 设置为 0（禁用）
- 磁盘空间不足
- 目标目录没有写权限
- 程序没有崩溃信号（如正常退出）

**解决**：
```bash
# 检查并开启
$ ulimit -c unlimited

# 检查磁盘空间
$ df -h /tmp

# 检查目录权限
$ ls -ld /tmp

# 确认程序确实崩溃了
$ ./program; echo "退出码: $?"
# 如果退出码是 139 (128+11)，表示收到 SIGSEGV
```

### 2. 没有调试符号

**问题**：GDB 无法显示源代码行号和变量名。

**原因**：编译时没有使用 `-g` 选项。

**解决**：
```bash
# 重新编译，包含调试信息
$ gcc -g -o program program.c

# 或者使用 strip 之前保留符号
$ objcopy --only-keep-debug program program.debug
$ strip program
```

### 3. Core Dump 文件与程序不匹配

**问题**：GDB 报告 "core file format unrecognized" 或类似的错误。

**原因**：core 文件是由不同版本的程序生成的。

**解决**：
```bash
# 确保使用同一个程序文件
$ file /tmp/core.*
$ file ./program

# 重新编译并运行
$ gcc -g -o program program.c
$ ./program
```

### 4. 多线程程序的 Core Dump 不完整

**问题**：core 文件中缺少某些线程的信息。

**原因**：某些线程可能在 core dump 生成时已经退出。

**解决**：
```bash
# 在 GDB 中查看所有线程
(gdb) info threads
(gdb) thread apply all bt

# 如果线程信息不完整，考虑使用日志记录线程状态
```

### 5. 堆内存问题难以定位

**问题**：堆内存损坏（如双重释放）导致的崩溃，backtrace 可能指向内存分配器而不是真正的错误位置。

**解决**：
```bash
# 使用 AddressSanitizer
$ gcc -g -fsanitize=address -o program program.c
$ ./program

# 或使用 Valgrind
$ valgrind --tool=memcheck ./program
```

---

## 本章练习

### 练习1：基础 Core Dump 分析

编写一个程序，包含以下崩溃场景：
1. 空指针解引用
2. 数组越界访问
3. 栈溢出

为每个场景生成 core 文件，使用 GDB 分析：
1. 查看崩溃信号和位置
2. 查看调用栈
3. 查看崩溃时的变量值
4. 记录每个崩溃的根本原因

### 练习2：多线程 Core Dump 分析

编写一个多线程程序，在某个线程中故意制造崩溃。使用 GDB 分析 core 文件：
1. 使用 `info threads` 查看所有线程
2. 使用 `thread apply all bt` 查看所有线程调用栈
3. 确定崩溃发生在哪个线程
4. 分析其他线程在崩溃时的状态

### 练习3：Core Dump 配置实践

完成以下配置任务：
1. 设置 `ulimit -c unlimited`，验证 core 文件可以生成
2. 配置 `/proc/sys/kernel/core_pattern`，使 core 文件包含程序名和 PID
3. 编写一个简单的崩溃程序，生成带时间戳的 core 文件
4. 编写一个 shell 脚本，自动分析新生成的 core 文件（使用 GDB 批处理模式）

---

## 小结

本章介绍了 Core Dump 分析的核心方法。关键要点：

1. **开启 Core Dump**：`ulimit -c unlimited` 是第一步
2. **配置 Core Pattern**：通过 `/proc/sys/kernel/core_pattern` 控制文件名和路径
3. **加载 Core 文件**：`gdb 程序 core文件` 加载崩溃现场
4. **分析崩溃原因**：`bt`、`bt full`、`info registers` 是核心工具
5. **多线程分析**：`thread apply all bt` 查看所有线程状态

Core Dump 分析是事后调试的重要手段，特别适合分析难以复现的崩溃问题。掌握 Core Dump 分析技能，可以大大提高问题定位的效率。
