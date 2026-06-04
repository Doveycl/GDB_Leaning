# 第十三章：调试死循环、卡死与 CPU 占用过高

## 本章目标

- 掌握死循环的定位和调试方法
- 学会中断运行中的程序并查看其执行状态
- 理解多线程程序中死锁导致的卡死现象
- 掌握 CPU 占用过高的排查思路

---

## 必备前置知识

- GDB 基本操作和前几章的调试经验
- C/C++ 控制流（循环、递归）
- 多线程编程基础（pthread 或 C++11 线程）
- 操作系统基础知识（进程、线程、信号）

---

## 核心概念

### 1. 死循环的常见原因

| 类型 | 描述 | 示例 |
|------|------|------|
| 条件永真 | 循环条件永远为真，无法退出 | `while(1)` 或错误的终止条件 |
| 条件永假（不更新） | 循环变量未正确更新 | `for(int i=0; i<10; i--)` |
| 递归无出口 | 递归函数缺少终止条件或条件永远不满足 | 忘记写 base case |
| 逻辑错误 | 循环变量更新位置不对或方向错误 | 在错误的位置修改循环变量 |
| 阻塞等待 | 等待永远不会发生的事件 | 等待一个已关闭的管道 |

### 2. 如何中断运行中的程序

当程序陷入死循环或长时间无响应时，需要一种方法来"抓住"正在运行的程序：

**在 GDB 中运行时：**

```
按 Ctrl+C
```

这会向程序发送 SIGINT 信号，GDB 会捕获该信号并暂停程序。程序暂停后，你可以查看它执行到了哪里。

**在 GDB 外部运行时：**

可以使用 `gdb attach` 附着到正在运行的进程：

```bash
# 找到进程 PID
ps aux | grep program_name

# 用 GDB 附着到进程
gdb -p <PID>
```

附着后按 `Ctrl+C` 中断，然后使用 `backtrace` 查看调用栈。

### 3. 如何查看程序执行到哪里

程序被中断后，使用以下命令查看执行位置：

- `backtrace`：查看完整的调用栈
- `frame N`：切换到指定栈帧
- `info threads`：查看所有线程的状态
- `thread N`：切换到指定线程
- `list`：查看当前执行到的源代码位置

### 4. CPU 占用过高的排查

CPU 占用过高通常意味着程序在进行大量计算或陷入死循环。排查步骤：

1. 使用 `top` 或 `htop` 找到高 CPU 占用的进程
2. 使用 `strace -p <PID>` 查看系统调用（是否在疯狂调用某个系统调用）
3. 使用 GDB `attach` 到进程，中断后查看调用栈
4. 分析调用栈，定位是哪个函数在消耗 CPU

---

## 常用命令

| 命令 | 说明 |
|------|------|
| `Ctrl+C` | 中断正在运行的程序 |
| `info threads` | 查看所有线程的信息 |
| `thread 线程号` | 切换到指定线程 |
| `thread apply all backtrace` | 查看所有线程的调用栈 |
| `backtrace` / `bt` | 查看当前线程的调用栈 |
| `break 函数名` | 在指定函数设置断点 |
| `info break` | 查看所有断点 |
| `delete 断点号` | 删除断点 |
| `continue` / `c` | 继续运行 |
| `next` / `n` | 单步执行（跳过函数） |
| `step` / `s` | 单步执行（进入函数） |
| `print 变量` / `p` | 打印变量值 |
| `display 表达式` | 每次暂停时自动显示表达式 |

---

## 命令解释

### Ctrl+C 中断程序

这是调试死循环最关键的操作。在 GDB 运行程序时，按 `Ctrl+C` 会：

1. 向被调试程序发送 SIGINT 信号
2. GDB 捕获信号并暂停程序
3. 显示程序暂停的位置
4. 等待用户输入 GDB 命令

```
(gdb) run
Starting program: ./infinite_loop

^C
Program received signal SIGINT, Interrupt.
0x0000555555555146 in infinite_loop () at loop.c:5
5           int i = 0;     # 暂停在这里
```

注意：`Ctrl+C` 不会终止程序，只是暂停。之后可以用 `continue` 继续运行。

### info threads

查看当前进程中所有线程的信息，包括线程编号、LWP（轻量级进程号）、线程状态和函数名。

```
(gdb) info threads
  Id   Target Id          Frame
* 1    Thread 0x7ffff7fc1740 (LWP 12345) "main" 0x0000555555555146
       in infinite_loop () at loop.c:5
  2    Thread 0x7ffff77c0700 (LWP 12346) "worker" 0x00007ffff7b8b2c0
       in __futex_abstimed_wait_common64 () from /lib/x86_64-linux-gnu/libc.so.6
  3    Thread 0x7ffff6fbf700 (LWP 12347) "logger" 0x00007ffff7b8b2c0
       in __futex_abstimed_wait_common64 () from /lib/x86_64-linux-gnu/libc.so.6
```

`*` 表示当前选中的线程。

### thread 线程号

切换到指定线程。切换后，`backtrace`、`print`、`info locals` 等命令都会作用于该线程。

```
(gdb) thread 2
[Switching to thread 2 (Thread 0x7ffff77c0700 (LWP 12346))]
#0  0x00007ffff7b8b2c0 in __futex_abstimed_wait_common64 ()
(gdb) backtrace
#0  0x00007ffff7b8b2c0 in __futex_abstimed_wait_common64 ()
#1  0x00007ffff7b8b5d8 in __pthread_cond_wait ()
#2  0x00005555555552a4 in worker_thread (arg=0x5555555592a0) at threads.c:20
```

### thread apply all backtrace

一次性查看所有线程的调用栈。这在分析多线程死锁时特别有用。

```
(gdb) thread apply all backtrace

Thread 3 (Thread 0x7ffff6fbf700 (LWP 12347)):
#0  0x00007ffff7b8b2c0 in __futex_abstimed_wait_common64 ()
#1  0x00007ffff7b8b5d8 in __pthread_cond_wait ()
#2  0x00005555555553c6 in logger_thread (arg=0x0) at threads.c:35

Thread 2 (Thread 0x7ffff77c0700 (LWP 12346)):
#0  0x00007ffff7b8b2c0 in __futex_abstimed_wait_common64 ()
#1  0x00007ffff7b8b5d8 in __pthread_cond_wait ()
#2  0x00005555555552a4 in worker_thread (arg=0x5555555592a0) at threads.c:20

Thread 1 (Thread 0x7ffff7fc1740 (LWP 12345)):
#0  0x0000555555555146 in spin_lock (lock=0x555555558060) at spinlock.c:5
#1  0x0000555555555198 in main () at main.c:15
```

---

## 示例代码

### 案例一：无限循环示例

```c
// infinite_loop.c
#include <stdio.h>
#include <stdlib.h>

// 案例1：条件永真
void loop_forever() {
    int i = 0;
    while (i < 10) {
        printf("i = %d\n", i);
        // BUG: i 没有递增，应该是 i++
        // i++;
    }
}

// 案例2：更新方向错误
void wrong_direction() {
    int count = 0;
    while (count < 100) {
        count--;
        // BUG: count 递减而不是递增，永远 < 100
    }
    printf("Done\n");  // 永远不会到达
}

// 案例3：嵌套循环逻辑错误
void nested_loop_issue() {
    for (int i = 0; i < 5; i++) {
        printf("i = %d\n", i);
        for (int j = 0; j < 5; j++) {
            printf("  j = %d\n", j);
            if (j == 3) {
                // BUG: 应该 break 内层循环，但写成了 continue 外层循环
                continue;  // 这里 continue 的是外层循环
            }
        }
    }
}

int main() {
    int choice;
    printf("Choose loop to test (1-3): ");
    scanf("%d", &choice);

    switch (choice) {
        case 1: loop_forever(); break;
        case 2: wrong_direction(); break;
        case 3: nested_loop_issue(); break;
        default: printf("Invalid choice\n");
    }

    return 0;
}
```

### 案例二：递归导致的死循环

```c
// recursion_loop.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 案例1：缺少 base case
int factorial_bad(int n) {
    // BUG: 缺少终止条件 n <= 1
    return n * factorial_bad(n - 1);
}

// 案例2：base case 永远不满足
int power_bad(int base, int exp) {
    if (exp == 0) return 1;  // 正确的终止条件
    // BUG: exp 应该递减，但写成了递增
    return base * power_bad(base, exp + 1);
}

// 案例3：递归条件错误
int sum_digits_bad(int n) {
    if (n < 0) return 0;  // 终止条件
    // BUG: 应该 n / 10，写成了 n / 2
    return (n % 10) + sum_digits_bad(n / 2);
}

// 正确版本对比
int factorial_good(int n) {
    if (n <= 1) return 1;
    return n * factorial_good(n - 1);
}

int main() {
    int choice;
    printf("Choose function (1-3): ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("factorial_bad(5) = %d\n", factorial_bad(5));
            break;
        case 2:
            printf("power_bad(2, 10) = %d\n", power_bad(2, 10));
            break;
        case 3:
            printf("sum_digits_bad(123) = %d\n", sum_digits_bad(123));
            break;
    }

    return 0;
}
```

### 案例三：多线程死锁导致的卡死

```c
// deadlock.c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 2

pthread_mutex_t lock_a = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t lock_b = PTHREAD_MUTEX_INITIALIZER;

// 线程1：先获取 lock_a，再获取 lock_b
void* thread1_func(void* arg) {
    printf("Thread 1: acquiring lock_a...\n");
    pthread_mutex_lock(&lock_a);
    printf("Thread 1: acquired lock_a, sleeping...\n");
    sleep(1);  // 给线程2时间获取 lock_b

    printf("Thread 1: acquiring lock_b...\n");
    pthread_mutex_lock(&lock_b);  // 这里会死锁！
    printf("Thread 1: acquired both locks\n");

    // 使用锁
    pthread_mutex_unlock(&lock_b);
    pthread_mutex_unlock(&lock_a);

    return NULL;
}

// 线程2：先获取 lock_b，再获取 lock_a（与线程1相反）
void* thread2_func(void* arg) {
    printf("Thread 2: acquiring lock_b...\n");
    pthread_mutex_lock(&lock_b);
    printf("Thread 2: acquired lock_b, sleeping...\n");
    sleep(1);

    printf("Thread 2: acquiring lock_a...\n");
    pthread_mutex_lock(&lock_a);  // 这里会死锁！
    printf("Thread 2: acquired both locks\n");

    // 使用锁
    pthread_mutex_unlock(&lock_a);
    pthread_mutex_unlock(&lock_b);

    return NULL;
}

// 工作线程（CPU 密集型）
void* worker_func(void* arg) {
    int id = *(int*)arg;
    volatile long long counter = 0;

    printf("Worker %d started\n", id);

    while (1) {
        counter++;
        if (counter % 1000000000 == 0) {
            printf("Worker %d: counter = %lld\n", id, counter);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    printf("=== Starting deadlock demo ===\n");
    printf("Press Ctrl+C to interrupt\n\n");

    // 启动死锁线程
    pthread_create(&threads[0], NULL, thread1_func, NULL);
    pthread_create(&threads[1], NULL, thread2_func, NULL);

    // 等待（实际上会永远等待）
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads done (this will never be printed)\n");
    return 0;
}
```

---

## 实际调试步骤

### 调试案例一：定位无限循环

```
$ gcc -g -o infinite_loop infinite_loop.c
$ gdb ./infinite_loop
(gdb) run
Choose loop to test (1-3): 1
i = 0
i = 0
i = 0
i = 0
^C              <-- 按 Ctrl+C
Program received signal SIGINT, Interrupt.
0x0000555555555155 in loop_forever () at infinite_loop.c:7
7           printf("i = %d\n", i);
```

**分析：**

```
(gdb) backtrace
#0  0x0000555555555155 in loop_forever () at infinite_loop.c:7
#1  0x00005555555551e6 in main () at infinite_loop.c:44
```

```
(gdb) info locals
i = 0          # i 始终为 0，没有递增！
```

```
(gdb) list
2       #include <stdlib.h>
3
4       void loop_forever() {
5           int i = 0;
6           while (i < 10) {
7               printf("i = %d\n", i);
8               // BUG: i 没有递增
9           }
10      }
```

**结论：** `while` 循环中 `i` 没有递增，条件 `i < 10` 永远为真。修复方法：在 `printf` 后面添加 `i++`。

### 调试案例二：定位递归死循环

```
$ gcc -g -o recursion_loop recursion_loop.c
$ gdb ./recursion_loop
(gdb) run
Choose function (1-3): 2
```

程序会快速消耗栈空间然后段错误（栈溢出）。

```
^C
Program received signal SIGINT, Interrupt.
(gdb) backtrace
#0  0x0000555555555166 in power_bad (base=2, exp=32767)
    at recursion_loop.c:16
#1  0x0000555555555177 in power_bad (base=2, exp=32766)
    at recursion_loop.c:17
#2  0x0000555555555177 in power_bad (base=2, exp=32765)
    at recursion_loop.c:17
...（大量重复）
```

**分析：**

```
(gdb) info locals
base = 2
exp = 32767     # exp 应该递减到 0，但实际在递增！
```

**结论：** `power_bad` 函数中 `exp` 参数应该是递减的（`exp - 1`），但写成了递增（`exp + 1`），导致 `exp` 永远不会到达 0，递归无限进行。

### 调试案例三：多线程死锁

```
$ gcc -g -o deadlock deadlock.c -lpthread
$ gdb ./deadlock
(gdb) run
=== Starting deadlock demo ===
Thread 1: acquiring lock_a...
Thread 1: acquired lock_a, sleeping...
Thread 2: acquiring lock_b...
Thread 2: acquired lock_b, sleeping...
Thread 1: acquiring lock_b...
Thread 2: acquiring lock_a...
^C              <-- 程序卡住了，按 Ctrl+C
Program received signal SIGINT, Interrupt.
```

**分析所有线程的状态：**

```
(gdb) info threads
  Id   Target Id          Frame
* 1    Thread 0x7ffff7fc1740 (LWP 12345) "main"
  0x00007ffff7b8b2c0 in __futex_abstimed_wait_common64 ()
  2    Thread 0x7ffff77c0700 (LWP 12346) "Thread 1"
  0x00007ffff7b8b2c0 in __futex_abstimed_wait_common64 ()
  3    Thread 0x7ffff6fbf700 (LWP 12347) "Thread 2"
  0x00007ffff7b8b2c0 in __futex_abstimed_wait_common64 ()
```

```
(gdb) thread 2
[Switching to thread 2]
#0  0x00007ffff7b8b2c0 in __futex_abstimed_wait_common64 ()
(gdb) backtrace
#0  0x00007ffff7b8b2c0 in __futex_abstimed_wait_common64 ()
#1  0x00007ffff7b8b5d8 in __pthread_mutex_lock_full ()
#2  0x00005555555551cd in thread1_func (arg=0x0) at deadlock.c:18
#3  0x00007ffff7b8d1c3 in start_thread ()
```

```
(gdb) thread 3
[Switching to thread 3]
#0  0x00007ffff7b8b2c0 in __futex_abstimed_wait_common64 ()
(gdb) backtrace
#0  0x00007ffff7b8b2c0 in __futex_abstimed_wait_common64 ()
#1  0x00007ffff7b8b5d8 in __pthread_mutex_lock_full ()
#2  0x0000555555555229 in thread2_func (arg=0x0) at deadlock.c:31
#3  0x00007ffff7b8d1c3 in start_thread ()
```

```
(gdb) thread apply all backtrace
```

**结论：**

- Thread 1（`thread1_func`）持有 `lock_a`，等待 `lock_b`（被 Thread 2 持有）
- Thread 2（`thread2_func`）持有 `lock_b`，等待 `lock_a`（被 Thread 1 持有）
- 这是经典的死锁：两个线程以不同顺序获取锁

### 调试案例四：使用 attach 调试外部进程

如果程序不是在 GDB 中启动的：

```bash
# 终端1：运行程序
$ ./deadlock

# 终端2：找到进程 PID
$ ps aux | grep deadlock
user  12345  0.0  0.1  ...  ./deadlock

# 终端2：用 GDB 附着
$ gdb -p 12345
(gdb) info threads
...
(gdb) thread apply all backtrace
...
(gdb) detach    # 分离进程
```

---

## 常见错误

### 错误 1：无法中断程序

在 GDB 中按 `Ctrl+C` 没有反应，程序继续运行。

**可能原因：**
- 程序捕获并忽略了 SIGINT 信号
- GDB 没有正确附加到进程

**解决方法：**

```
(gdb) interrupt          # GDB 内部中断命令
```

或者在另一个终端使用 `kill -SIGSTOP <PID>` 暂停进程。

### 错误 2：看不到卡在哪里

中断后 `backtrace` 显示程序停在系统调用中（如 `read`、`poll`、`select`），看起来不是死循环。

**分析方法：** 查看多次中断的调用栈。如果每次都停在同一个位置，说明程序确实在等待某个事件。如果是死循环，多次中断会停在不同位置。

```
(gdb) run
^C
(gdb) backtrace
#0  some_function_a ()
(gdb) continue
^C
(gdb) backtrace
#0  some_function_b ()
(gdb) continue
^C
(gdb) backtrace
#0  some_function_a ()
```

如果调用栈在变化，说明是计算密集型循环；如果调用栈不变，说明是阻塞等待。

### 错误 3：混淆死锁和死循环

死锁是多线程程序中线程互相等待导致的卡死，每个线程都停在 `pthread_mutex_lock` 等等待函数中。死循环是单个线程在不停地执行某些代码。

**区分方法：** 使用 `info threads` 查看所有线程，然后逐个查看 `backtrace`。

### 错误 4：只查看当前线程

多线程调试时，只查看当前线程的调用栈，忽略了其他线程可能正在执行的操作。

**正确做法：** 总是使用 `thread apply all backtrace` 查看所有线程的状态。

### 错误 5：在死锁调试中不查看锁的状态

看到线程卡在 `pthread_mutex_lock` 后就停止分析了。

**正确做法：** 使用 `print lock_variable` 查看锁的状态，确定是谁持有锁，以及各线程分别在等待哪把锁。

---

## 本章练习

### 练习 1：定位死循环

编写一个包含以下三种死循环的程序，使用 GDB 逐一定位每种死循环的原因：

1. 一个 `while` 循环中，循环变量的更新语句被注释掉了
2. 一个 `for` 循环中，循环条件使用了 `>=` 而不是 `<=`
3. 一个嵌套循环中，外层循环的变量被内层循环错误修改

**要求：**
1. 对每种情况，使用 `Ctrl+C` 中断后通过 `backtrace` 和 `info locals` 定位问题
2. 使用 `display` 命令在每次中断时自动显示循环变量的值
3. 记录从发现问题到定位原因的完整过程

### 练习 2：调试递归问题

编写三个递归函数，分别存在以下问题：

1. 缺少 base case（无限递归）
2. base case 存在但递归参数不会趋向 base case
3. 递归调用中参数传递错误

使用 GDB 调试每个函数，通过 `backtrace` 观察递归调用的深度和参数变化。

**要求：**
1. 在 `backtrace` 中显示至少 20 层递归调用
2. 使用条件断点在递归深度达到特定值时中断
3. 对比正确的递归实现，解释每种错误的根因

### 练习 3：模拟和调试死锁

编写一个生产者-消费者程序，故意引入死锁（如生产者锁住缓冲区后等待消费者释放信号量，同时消费者锁住信号量后等待缓冲区空间）。

**要求：**
1. 使用至少 3 个线程（1 个生产者、2 个消费者）
2. 程序运行后会卡死
3. 使用 GDB 的 `info threads` 和 `thread apply all backtrace` 分析死锁原因
4. 画出锁的依赖关系图
5. 修改代码消除死锁并验证

---

## 小结

本章介绍了调试死循环、程序卡死和 CPU 占用过高的方法：

1. **中断运行中的程序**：`Ctrl+C` 是最直接的方法，GDB 会暂停程序并显示执行位置。对于外部进程，可以使用 `gdb -p PID` 附着。
2. **定位死循环**：通过 `backtrace` 查看调用栈，`info locals` 查看循环变量状态。多次中断对比调用栈可以区分计算密集型循环和阻塞等待。
3. **多线程调试**：`info threads` 查看所有线程，`thread N` 切换线程，`thread apply all backtrace` 一次性查看所有线程调用栈。
4. **死锁分析**：死锁表现为多个线程互相等待。通过查看每个线程的调用栈和锁的状态，可以清晰地画出锁的依赖关系，找到循环等待的环路。
5. **CPU 占用排查**：结合 `top`/`htop`、`strace` 和 GDB，从系统级到代码级逐步定位。
6. **核心技巧**：不要害怕中断程序，`Ctrl+C` 是你的朋友；多线程调试时一定要查看所有线程，不要只看当前线程。
