# 第十二章：调试段错误（Segmentation Fault）

## 本章目标

- 理解段错误的本质原因和产生机制
- 掌握使用 GDB 快速定位段错误的方法
- 学会从调用栈回溯分析崩溃路径
- 能够处理常见的段错误类型：空指针、越界、悬空指针、栈溢出

---

## 必备前置知识

- GDB 基本操作（`run`、`backtrace`、`frame`、`print`、`x`）
- C/C++ 内存模型基础（栈、堆、全局数据区、代码段）
- 指针的基本概念和常见用法
- 前几章的调试经验

---

## 核心概念

### 1. 什么是段错误

段错误（Segmentation Fault，简称 segfault）是操作系统向进程发送的一种信号（SIGSEGV），表示程序试图访问不允许访问的内存区域。这是一种致命错误，程序会立即终止。

段错误的本质：进程试图读写不属于它的内存地址。

常见触发场景：

- 解引用空指针（NULL，即地址 0）
- 解引用野指针（未初始化的指针，指向随机地址）
- 访问已释放的内存（悬空指针）
- 数组越界访问
- 栈溢出（递归过深或局部变量过大）
- 写入只读内存区域（如修改字符串字面量）

### 2. 段错误的常见原因

| 原因 | 示例 | 信号 |
|------|------|------|
| 空指针解引用 | `int *p = NULL; *p = 10;` | SIGSEGV |
| 数组越界 | `int arr[10]; arr[100] = 1;` | SIGSEGV |
| 悬空指针 | `free(p); *p = 10;` | SIGSEGV |
| 野指针 | `int *p; *p = 10;` | SIGSEGV |
| 栈溢出 | 无限递归或巨型局部变量 | SIGSEGV |
| 格式化字符串错误 | `printf("%s", 100);` | SIGSEGV |
| 写只读内存 | `char *s = "hello"; s[0]='H';` | SIGSEGV |

### 3. 如何定位段错误

定位段错误的标准流程：

1. **运行程序**：在 GDB 中 `run`，等待段错误发生
2. **查看崩溃位置**：段错误发生时 GDB 会自动暂停，显示崩溃的行号
3. **回溯调用栈**：使用 `backtrace` 查看完整的函数调用链
4. **检查参数和局部变量**：使用 `info args`、`info locals`、`print` 检查当前栈帧
5. **逐帧分析**：使用 `frame N` 切换到相关栈帧，检查每一层的变量状态
6. **查看内存**：使用 `x` 命令查看崩溃地址附近的内存内容

### 4. 如何从业务逻辑分析段错误

除了技术层面的定位，还需要从程序的业务逻辑角度分析：

- 这个函数是被谁调用的？传入了什么参数？
- 这个指针从哪里来的？是否有可能为空？
- 这个数组的大小是多少？当前索引是否合理？
- 是否有并发访问导致的数据竞争？

---

## 常用命令

| 命令 | 说明 |
|------|------|
| `run` / `r` | 运行程序，段错误发生时自动暂停 |
| `backtrace` / `bt` | 查看完整的调用栈 |
| `bt full` | 查看调用栈及其局部变量 |
| `frame N` / `f N` | 切换到第 N 层栈帧 |
| `info args` | 查看当前函数的参数值 |
| `info locals` | 查看当前函数的局部变量 |
| `print 表达式` / `p` | 打印变量或表达式的值 |
| `x 地址` | 查看指定内存地址的内容 |
| `info registers` | 查看寄存器值（高级调试） |
| `handle SIGSEGV stop print` | 设置段错误信号处理方式 |
| `set pagination off` | 关闭分页，方便查看长输出 |

---

## 命令解释

### run

在 GDB 中运行程序。当程序发生段错误时，GDB 会捕获 SIGSEGV 信号并暂停程序，而不是让程序直接崩溃退出。这是调试段错误的第一步。

```
(gdb) run
Starting program: ./crash_program

Program received signal SIGSEGV, Segmentation fault.
0x000055555555514a in main () at crash_program.c:10
10      *ptr = 42;
```

GDB 告诉你：崩溃发生在 `crash_program.c` 的第 10 行，`*ptr = 42` 这条语句。

### backtrace

显示从 `main` 函数到当前崩溃位置的完整函数调用链。每个条目包含栈帧编号、函数名、参数和崩溃位置。

```
(gdb) backtrace
#0  0x000055555555514a in main () at crash_program.c:10
#1  0x00007ffff7a03d90 in __libc_start_call_main ()
    at ../csu/libc-start.c:408
```

如果是段错误在深层函数调用中：

```
(gdb) backtrace
#0  process_data (arr=0x0, size=10) at utils.c:25
#1  handle_request (req=0x5555555592a0) at handler.c:45
#2  main () at main.c:30
```

### bt full

在 `backtrace` 基础上，显示每一层栈帧的局部变量值。这对于分析段错误非常有用。

```
(gdb) bt full
#0  process_data (arr=0x0, size=10) at utils.c:25
    i = 0
    sum = 0
    result = 32767
#1  handle_request (req=0x5555555592a0) at handler.c:45
    data = 0x0
    status = 0
#2  main () at main.c:30
    request = {type = 1, data = 0x0}
```

### frame N

切换到指定编号的栈帧，之后的 `print`、`info locals`、`info args` 命令将作用于该栈帧。

```
(gdb) frame 1
#1  handle_request (req=0x5555555592a0) at handler.c:45
45      handle_request (req=0x5555555592a0) at handler.c:45
(gdb) print req
$1 = (Request *) 0x5555555592a0
(gdb) print req->data
$2 = (void *) 0x0
```

### x 命令

查看内存内容。格式为 `x/[格式][数量][大小] 地址`。

```
(gdb) x/10x 0x7fffffffe040       # 以十六进制查看 10 个字
(gdb) x/5i 0x555555555100        # 查看 5 条指令
(gdb) x/s 0x555555555200         # 查看字符串
(gdb) x/10x $rsp                 # 查看栈顶内容
```

### handle SIGSEGV stop print

配置 GDB 对 SIGSEGV 信号的处理方式。默认情况下 GDB 已经会捕获段错误，但如果你想修改行为可以使用此命令。

```
(gdb) handle SIGSEGV stop print nopass
```

---

## 示例代码

### 案例一：空指针解引用

```c
// null_deref.c
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char name[50];
    double salary;
} Employee;

Employee* find_employee(Employee *employees, int count, int target_id) {
    for (int i = 0; i < count; i++) {
        if (employees[i].id == target_id) {
            return &employees[i];
        }
    }
    return NULL;  // 未找到
}

void print_employee(Employee *emp) {
    // 没有检查 emp 是否为 NULL
    printf("ID: %d, Name: %s, Salary: %.2f\n",
           emp->id, emp->name, emp->salary);  // 崩溃点
}

int main() {
    Employee employees[] = {
        {1, "Alice", 50000.0},
        {2, "Bob", 60000.0},
        {3, "Charlie", 70000.0}
    };

    int target_id = 99;  // 不存在的 ID
    Employee *found = find_employee(employees, 3, target_id);

    print_employee(found);  // found 为 NULL

    return 0;
}
```

### 案例二：数组越界

```c
// array_oob.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 5

typedef struct {
    char name[20];
    int scores[3];
    double average;
} Student;

void compute_averages(Student students[], int count) {
    for (int i = 0; i < count; i++) {
        double sum = 0;
        for (int j = 0; j < 3; j++) {
            sum += students[i].scores[j];
        }
        students[i].average = sum / 3.0;
    }
}

void print_top_students(Student students[], int count, int top_n) {
    // 排序（简单选择排序）
    for (int i = 0; i < top_n && i < count; i++) {
        int max_idx = i;
        for (int j = i + 1; j < count; j++) {
            if (students[j].average > students[max_idx].average) {
                max_idx = j;
            }
        }
        // 交换
        Student temp = students[i];
        students[i] = students[max_idx];
        students[max_idx] = temp;
    }

    printf("Top %d students:\n", top_n);
    for (int i = 0; i < top_n; i++) {
        printf("  %s: %.1f\n", students[i].name, students[i].average);
    }
}

int main() {
    // 故意声明一个小数组
    Student students[MAX_STUDENTS];  // 只有 5 个元素

    // 但下面循环试图访问 10 个元素
    const char *names[] = {"Alice", "Bob", "Charlie", "Diana", "Eve",
                           "Frank", "Grace", "Helen", "Ivan", "Jack"};
    int data[][3] = {
        {90, 85, 92}, {78, 82, 75}, {95, 90, 88},
        {85, 80, 90}, {88, 92, 85}, {70, 75, 80},   // 越界！
        {92, 88, 95}, {80, 78, 82}, {85, 90, 87},   // 越界！
        {75, 80, 78}                                   // 越界！
    };

    for (int i = 0; i < 10; i++) {  // 应该是 MAX_STUDENTS
        strncpy(students[i].name, names[i], sizeof(students[0].name) - 1);
        memcpy(students[i].scores, data[i], sizeof(students[0].scores));
    }

    compute_averages(students, 10);  // 越界访问
    print_top_students(students, 10, 3);

    return 0;
}
```

### 案例三：释放后使用（Use After Free）

```c
// use_after_free.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node* create_node(int data) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node) {
        node->data = data;
        node->next = NULL;
    }
    return node;
}

void free_list(Node *head) {
    Node *current = head;
    while (current) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
}

void process_list(Node *head) {
    Node *current = head;
    while (current) {
        printf("Data: %d\n", current->data);
        current = current->next;
    }
}

int main() {
    // 创建链表
    Node *head = create_node(1);
    head->next = create_node(2);
    head->next->next = create_node(3);

    printf("=== Before free ===\n");
    process_list(head);

    // 释放链表
    free_list(head);

    printf("\n=== After free (BUG!) ===\n");
    // 释放后继续使用 —— 这是未定义行为！
    process_list(head);  // head 已经是悬空指针

    // 尝试访问已释放内存
    printf("\nFirst node data: %d\n", head->data);  // 段错误

    return 0;
}
```

### 案例四：栈溢出

```c
// stack_overflow.c
#include <stdio.h>
#include <string.h>

// 深度递归导致栈溢出
void recursive_function(int depth) {
    // 每次调用分配大量局部变量
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));

    printf("Depth: %d, address of buffer: %p\n", depth, (void*)buffer);

    recursive_function(depth + 1);  // 无限递归
}

int main() {
    printf("Starting recursion...\n");
    recursive_function(0);
    return 0;
}
```

---

## 实际调试步骤

### 调试案例一：空指针解引用

```
$ gcc -g -o null_deref null_deref.c
$ gdb ./null_deref
(gdb) run
Starting program: ./null_deref

Program received signal SIGSEGV, Segmentation fault.
0x0000555555555169 in print_employee (emp=0x0) at null_deref.c:19
19      printf("ID: %d, Name: %s, Salary: %.2f\n",
```

**分析：**

```
(gdb) backtrace
#0  0x0000555555555169 in print_employee (emp=0x0) at null_deref.c:19
#1  0x00005555555551d9 in main () at null_deref.c:34
```

```
(gdb) frame 0
#0  print_employee (emp=0x0) at null_deref.c:19
(gdb) print emp
$1 = (Employee *) 0x0      # emp 是 NULL 指针！
```

```
(gdb) frame 1
#1  main () at null_deref.c:34
(gdb) print found
$2 = (Employee *) 0x0      # find_employee 返回了 NULL
(gdb) print target_id
$3 = 99                     # 查找不存在的 ID
```

**结论：** `find_employee` 找不到 ID 为 99 的员工，返回 NULL，而 `print_employee` 没有检查空指针就直接解引用。

### 调试案例二：数组越界

```
$ gcc -g -o array_oob array_oob.c
$ gdb ./array_oob
(gdb) run
Starting program: ./array_oob

Program received signal SIGSEGV, Segmentation fault.
0x000055555555521a in compute_averages (students=0x7fffffffe020, count=10)
    at array_oob.c:16
16      for (int j = 0; j < 3; j++) {
```

**分析：**

```
(gdb) backtrace
#0  compute_averages (students=0x7fffffffe020, count=10) at array_oob.c:16
#1  0x00005555555552b6 in main () at array_oob.c:54
```

```
(gdb) info args
students = 0x7fffffffe020
count = 10      # 超过了 MAX_STUDENTS (5)
```

```
(gdb) info locals
i = 5           # i = 5，已经越界！数组只有 0-4
j = 0
sum = 0
```

```
(gdb) print students[5]
Cannot access memory at address 0x7fffffffe090
```

**结论：** 数组只有 5 个元素，但循环用 `count=10` 访问了 `students[5]` 到 `students[9]`，导致越界访问。

### 调试案例三：释放后使用

```
$ gcc -g -o uaf use_after_free.c
$ gdb ./uaf
(gdb) run
Starting program: ./uaf
=== Before free ===
Data: 1
Data: 2
Data: 3

=== After free (BUG!) ===
Data: 1          # 可能还能读到旧数据（运气好）
Data: 2
Data: 3
First node data: 1

Program received signal SIGSEGV, Segmentation fault.
0x00005555555551d9 in main () at use_after_free.c:46
46      printf("First node data: %d\n", head->data);
```

**分析：**

```
(gdb) print head
$1 = (Node *) 0x5555555592a0     # 指针地址仍然有效
(gdb) x/4x 0x5555555592a0
0x5555555592a0: 0x00000001  0x00000000  0x00000000  0x00000000
                ^^^^^^^^^^
                data = 1（但内存可能已被重用或清零）
```

**结论：** `free` 后指针的值（地址）没有变化，但该地址对应的内存可能已经被释放并重新分配。访问这些内存是未定义行为，可能读到脏数据，也可能立即段错误。

### 调试案例四：栈溢出

```
$ gcc -g -o stack_overflow stack_overflow.c
$ gdb ./stack_overflow
(gdb) run
Starting program: ./stack_overflow
Starting recursion...
Depth: 0, address of buffer: 0x7fffffffe040
Depth: 1, address of buffer: 0x7fffffffdbf0
Depth: 2, address of buffer: 0x7fffffffdb70
...
Depth: 437, address of buffer: 0x7fffdfc01e70

Program received signal SIGSEGV, Segmentation fault.
0x00007ffff7e8d2c7 in __memcpy_avx_unaligned_erms ()
   from /lib/x86_64-linux-gnu/libc.so.6
```

**分析：**

```
(gdb) backtrace
#0  __memcpy_avx_unaligned_erms () from /lib/x86_64-linux-gnu/libc.so.6
#1  0x000055555555517b in recursive_function (depth=438)
    at stack_overflow.c:9
#2  0x000055555555518c in recursive_function (depth=437)
    at stack_overflow.c:11
#3  0x000055555555518c in recursive_function (depth=436)
    at stack_overflow.c:11
...（重复 438 次）
```

```
(gdb) print depth
$1 = 438
(gdb) info proc mappings
    0x00007fffdfc00000  0x00007ffff7ffe000  rw-p  [stack]
```

**结论：** 程序递归了 438 次，每次分配 1024 字节的 buffer，总共消耗约 438KB 栈空间，最终超出栈的限制导致段错误。

---

## 常见错误

### 错误 1：忽略段错误的错误信息

看到 "Segmentation fault" 后不做任何分析就重新编译。

**正确做法：** 段错误信息中包含了崩溃的位置（文件名和行号），以及 `backtrace` 可以提供完整的调用链。这些信息是定位 bug 的关键线索。

### 错误 2：不查看调用栈

只看崩溃的那一行代码，不向上回溯调用链。

**正确做法：** 总是先执行 `backtrace`（或 `bt full`），了解崩溃是从哪里调用过来的。问题可能在上层函数中（比如传了错误的参数）。

### 错误 3：在生产环境中不用 GDB

在生产环境中遇到段错误时，试图通过添加 `printf` 来定位问题。

**正确做法：** 在开发环境使用 GDB 直接复现和定位。如果生产环境无法使用 GDB，可以使用 core dump 文件：

```bash
# 启用 core dump
ulimit -c unlimited
# 运行崩溃的程序，会生成 core 文件
./program
# 用 GDB 分析 core 文件
gdb ./program core
```

### 错误 4：不检查函数返回值

`malloc`、`fopen` 等函数可能返回 NULL，如果不检查就使用，会导致段错误。

**正确做法：** 始终检查可能返回 NULL 的函数调用。

### 错误 5：修复段错误时只加 NULL 检查

发现空指针导致的段错误后，只加一个 `if (ptr != NULL)` 检查，而不思考为什么指针会为 NULL。

**正确做法：** 修复的根本是确保指针在使用前已经被正确赋值，NULL 检查只是防御性编程。

---

## 本章练习

### 练习 1：空指针定位

编写一个程序，包含一个函数调用链（至少 3 层），在最内层函数中发生空指针解引用。使用 GDB 的 `backtrace` 和 `frame` 命令逐层分析，找出空指针的根源。

**要求：**
1. 使用 `bt full` 查看每层的局部变量
2. 找到空指针是在哪一层被引入的
3. 修复代码并验证

### 练习 2：数组越界调试

编写一个程序，包含二维数组操作，在某个嵌套循环中发生越界访问。使用 GDB 定位具体的越界位置。

**要求：**
1. 通过 `info locals` 查看循环变量的值
2. 使用 `x` 命令查看越界访问的内存内容
3. 确定越界的具体索引值
4. 修复循环边界条件

### 练习 3：综合段错误调试

从以下场景中选择一个编写代码并调试：

**场景 A：** 实现一个简单的 JSON 解析器，在解析畸形输入时发生段错误。

**场景 B：** 实现一个多线程程序，在某个线程中发生段错误。

**场景 C：** 实现一个链表操作程序，在插入、删除、反转操作中发生段错误。

**要求：**
1. 使用 core dump 文件分析段错误（需要先 `ulimit -c unlimited`）
2. 记录完整的调试过程
3. 分析段错误的根本原因
4. 提供修复方案并验证

---

## 小结

本章全面介绍了段错误的调试方法：

1. **段错误的本质**：程序试图访问不属于它的内存地址，操作系统发送 SIGSEGV 信号终止程序。
2. **GDB 调试流程**：`run` 运行程序 -> 段错误自动暂停 -> `backtrace` 查看调用栈 -> `frame` 切换栈帧 -> `print`/`info` 检查变量 -> `x` 查看内存。
3. **四大常见原因**：空指针解引用、数组越界、释放后使用（UAF）、栈溢出。每种类型都有其特定的调试方法。
4. **bt full 的价值**：不仅能调用栈，还能显示每层的局部变量，是分析段错误最有力的工具。
5. **预防措施**：始终检查指针有效性、验证数组边界、避免无限递归、使用 `ulimit -c unlimited` 保留 core dump 以便事后分析。
6. **核心原则**：段错误不是"可怕的 bug"，而是程序在告诉你问题在哪里。善用 GDB，段错误通常比逻辑错误更容易定位和修复。
