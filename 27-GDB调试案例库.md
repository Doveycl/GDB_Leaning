# 第27章 GDB调试案例库

## 本章目标

提供完整的调试案例供参考，按 bug 类型分类整理，包含从发现问题到修复验证的完整流程。

## 必备前置知识

- GDB 基本操作
- C/C++ 编程基础
- 常见的程序错误类型

## 核心概念

### 案例分类

本章将案例按 bug 类型分为15类：

1. 空指针崩溃
2. 数组越界
3. vector 越界
4. 野指针
5. use-after-free
6. double free
7. 栈溢出
8. 死循环
9. 递归爆栈
10. 多线程数据竞争
11. 死锁
12. 未初始化变量
13. 动态库加载失败
14. 函数返回值异常
15. 程序结果不符合预期但不崩溃

---

## 案例1：空指针崩溃

### bug 描述
程序访问空指针导致崩溃，错误信号为 SIGSEGV。

### 示例代码
```c
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char *name;
} User;

void print_user(User *user) {
    // 未检查 user 是否为 NULL
    printf("User ID: %d, Name: %s\n", user->id, user->name);
}

int main() {
    User *user = NULL;  // 空指针

    // 尝试使用空指针
    print_user(user);

    return 0;
}
```

### 编译命令
```bash
gcc -g -O0 -o null_ptr null_ptr.c
```

### 运行命令
```bash
./null_ptr
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./null_ptr

# 2. 在 print_user 函数设置断点
(gdb) break print_user

# 3. 运行程序
(gdb) run

# 4. 程序暂停，查看参数
(gdb) info args
user = 0x0

# 5. 查看调用栈
(gdb) bt
#0  print_user (user=0x0) at null_ptr.c:10
#1  0x0000555555555169 in main () at null_ptr.c:18

# 6. 继续执行观察崩溃
(gdb) continue
Program received signal SIGSEGV, Segmentation fault.
0x0000555555555169 in print_user (user=0x0) at null_ptr.c:11
11      printf("User ID: %d, Name: %s\n", user->id, user->name);

# 7. 查看变量状态
(gdb) print user
$1 = (User *) 0x0
```

### 崩溃信息
```
Program received signal SIGSEGV, Segmentation fault.
0x0000555555555169 in print_user (user=0x0) at null_ptr.c:11
11      printf("User ID: %d, Name: %s\n", user->id, user->name);
```

### 问题分析
- user 指针为 NULL (0x0)
- print_user 函数未检查空指针
- 解引用 user->id 导致段错误

### 修复方案
```c
void print_user(User *user) {
    if (user == NULL) {
        printf("Error: NULL user pointer\n");
        return;
    }
    printf("User ID: %d, Name: %s\n", user->id, user->name);
}
```

### 预防措施
1. 使用指针前始终检查是否为 NULL
2. 使用静态分析工具（如 cppcheck）
3. 编译时启用警告：`-Wall -Wextra`

---

## 案例2：数组越界

### bug 描述
程序访问数组时超出边界，导致访问无效内存。

### 示例代码
```c
#include <stdio.h>

void process_array() {
    int arr[5] = {10, 20, 30, 40, 50};

    // 正常访问
    for (int i = 0; i < 5; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    // 越界访问
    printf("arr[5] = %d\n", arr[5]);
    printf("arr[6] = %d\n", arr[6]);
}

int main() {
    process_array();
    return 0;
}
```

### 编译命令
```bash
gcc -g -O0 -o array_out array_out.c
```

### 运行命令
```bash
./array_out
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./array_out

# 2. 在 process_array 函数设置断点
(gdb) break process_array

# 3. 运行程序
(gdb) run

# 4. 单步执行，观察数组访问
(gdb) next

# 5. 查看内存布局
(gdb) x/16x arr
0x7fffffffe500: 0x0000000a 0x00000014 0x0000001e 0x00000028
0x7fffffffe510: 0x00000032 0x00000000 0x00000000 0x00000000
0x7fffffffe520: 0x00000000 0x00000000 0x00000000 0x00000000
0x7fffffffe530: 0x00000000 0x00000000 0x00000000 0x00000000

# 6. 查看越界访问
(gdb) print arr[5]
$1 = 0  # 未定义值
(gdb) print arr[6]
$2 = 0  # 未定义值
```

### 崩溃信息
```
程序可能不会崩溃，但会输出未定义的值
```

### 问题分析
- 数组索引从 0 到 4，共 5 个元素
- 访问 arr[5] 和 arr[6] 越界
- 越界访问的是栈上的其他数据

### 修复方案
```c
void process_array() {
    int arr[5] = {10, 20, 30, 40, 50};

    for (int i = 0; i < 5; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    // 移除越界访问
    // 或者使用动态数组并检查边界
}
```

### 预防措施
1. 使用数组时始终检查边界
2. 使用 `sizeof` 计算数组大小
3. 使用容器类（如 std::vector）

---

## 案例3：vector 越界

### bug 描述
C++ 程序访问 std::vector 时超出边界。

### 示例代码
```cpp
#include <iostream>
#include <vector>

void process_vector() {
    std::vector<int> nums = {1, 2, 3, 4, 5};

    // 正常访问
    for (int i = 0; i < nums.size(); i++) {
        std::cout << "nums[" << i << "] = " << nums[i] << std::endl;
    }

    // 越界访问
    std::cout << "nums[5] = " << nums[5] << std::endl;
}

int main() {
    process_vector();
    return 0;
}
```

### 编译命令
```bash
g++ -g -O0 -o vector_out vector_out.cpp
```

### 运行命令
```bash
./vector_out
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./vector_out

# 2. 在 process_vector 函数设置断点
(gdb) break process_vector

# 3. 运行程序
(gdb) run

# 4. 查看 vector 状态
(gdb) print nums
$1 = std::vector of length 5, capacity 5 = {1, 2, 3, 4, 5}

# 5. 查看内部实现
(gdb) print nums._M_impl._M_finish
$2 = (std::vector<int>::pointer) 0x555555769eb0

# 6. 单步执行观察越界
(gdb) next
(gdb) print nums[5]
$3 = 1846324608  # 未定义值
```

### 崩溃信息
```
程序可能不会崩溃，但会输出未定义的值
```

### 问题分析
- vector 大小为 5，索引 0-4 有效
- 访问 nums[5] 越界
- std::vector 的 operator[] 不做边界检查

### 修复方案
```cpp
void process_vector() {
    std::vector<int> nums = {1, 2, 3, 4, 5};

    // 使用 at() 进行边界检查
    for (int i = 0; i < nums.size(); i++) {
        std::cout << "nums[" << i << "] = " << nums.at(i) << std::endl;
    }

    // 或者检查索引
    int idx = 5;
    if (idx < nums.size()) {
        std::cout << "nums[" << idx << "] = " << nums[idx] << std::endl;
    }
}
```

### 预防措施
1. 使用 `at()` 而非 `operator[]`
2. 访问前检查索引范围
3. 使用迭代器而非索引

---

## 案例4：野指针

### bug 描述
程序使用已经失效的指针（野指针）。

### 示例代码
```c
#include <stdio.h>
#include <stdlib.h>

char* create_string() {
    char *str = malloc(20);
    if (str) {
        strcpy(str, "Hello");
    }
    return str;
}

void process() {
    char *ptr = create_string();
    printf("String: %s\n", ptr);

    free(ptr);
    // ptr 现在是野指针

    // 使用野指针
    printf("After free: %s\n", ptr);
}

int main() {
    process();
    return 0;
}
```

### 编译命令
```bash
gcc -g -O0 -o wild_ptr wild_ptr.c
```

### 运行命令
```bash
./wild_ptr
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./wild_ptr

# 2. 在 process 函数设置断点
(gdb) break process

# 3. 运行程序
(gdb) run

# 4. 单步执行到 free 之后
(gdb) next  # 到达 free
(gdb) next  # free 执行完

# 5. 查看指针状态
(gdb) print ptr
$1 = (char *) 0x5555555592a0 "Hello"

# 6. 内存状态（已释放）
(gdb) x/s ptr
0x5555555592a0: "Hello"  # 可能仍可读，但未定义行为

# 7. 继续执行
(gdb) continue
```

### 崩溃信息
```
程序可能不会崩溃，但会产生未定义行为
```

### 问题分析
- free() 之后指针变为野指针
- 继续使用野指针是未定义行为
- 可能导致崩溃、数据损坏等

### 修复方案
```c
void process() {
    char *ptr = create_string();
    printf("String: %s\n", ptr);

    free(ptr);
    ptr = NULL;  // 置空指针

    // 检查指针
    if (ptr != NULL) {
        printf("After free: %s\n", ptr);
    }
}
```

### 预防措施
1. free 后立即将指针置为 NULL
2. 使用智能指针（C++）
3. 使用静态分析工具检测

---

## 案例5：use-after-free

### bug 描述
程序在释放内存后继续使用该内存。

### 示例代码
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
} Person;

void process_person() {
    Person *p = malloc(sizeof(Person));
    strcpy(p->name, "Alice");
    p->age = 25;

    printf("Person: %s, Age: %d\n", p->name, p->age);

    free(p);

    // Use-after-free
    printf("After free: %s\n", p->name);
    p->age = 30;  // 写入已释放的内存
}

int main() {
    process_person();
    return 0;
}
```

### 编译命令
```bash
gcc -g -O0 -o use_after_free use_after_free.c
```

### 运行命令
```bash
./use_after_free
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./use_after_free

# 2. 在 process_person 函数设置断点
(gdb) break process_person

# 3. 运行程序
(gdb) run

# 4. 单步执行到 free 之后
(gdb) next  # 多次，直到 free 执行完

# 5. 查看指针状态
(gdb) print p
$1 = (Person *) 0x5555555592a0

# 6. 查看内存内容（已释放）
(gdb) x/20xb p
0x5555555592a0: 0x41 0x6c 0x69 0x63 0x65 0x00 0x00 0x00
0x5555555592a8: 0x19 0x00 0x00 0x00 ...

# 7. 继续执行观察行为
(gdb) continue
```

### 崩溃信息
```
程序可能崩溃或产生未定义行为
```

### 问题分析
- free() 后内存可能被重用
- 访问已释放的内存是未定义行为
- 写入操作可能破坏其他数据

### 修复方案
```c
void process_person() {
    Person *p = malloc(sizeof(Person));
    strcpy(p->name, "Alice");
    p->age = 25;

    printf("Person: %s, Age: %d\n", p->name, p->age);

    free(p);
    p = NULL;  // 置空

    if (p != NULL) {
        printf("After free: %s\n", p->name);
    }
}
```

### 预防措施
1. free 后立即置 NULL
2. 使用智能指针（C++）
3. 使用 Valgrind 检测

---

## 案例6：double free

### bug 描述
程序对同一内存释放两次。

### 示例代码
```c
#include <stdio.h>
#include <stdlib.h>

void double_free() {
    char *ptr = malloc(100);
    if (!ptr) return;

    strcpy(ptr, "Hello");

    free(ptr);
    free(ptr);  // double free
}

int main() {
    double_free();
    return 0;
}
```

### 编译命令
```bash
gcc -g -O0 -o double_free double_free.c
```

### 运行命令
```bash
./double_free
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./double_free

# 2. 在 double_free 函数设置断点
(gdb) break double_free

# 3. 运行程序
(gdb) run

# 4. 单步执行
(gdb) next  # 第一次 free
(gdb) print ptr
$1 = (char *) 0x5555555592a0 "Hello"

(gdb) next  # 第二次 free
Program received signal SIGABRT, Aborted.
```

### 崩溃信息
```
Program received signal SIGABRT, Aborted.
__GI_raise (sig=6) at ../sysdeps/unix/sysv/linux/raise.c:50
```

### 问题分析
- 同一指针释放两次
- 第二次 free 时内存管理结构已损坏
- 触发 abort

### 修复方案
```c
void double_free() {
    char *ptr = malloc(100);
    if (!ptr) return;

    strcpy(ptr, "Hello");

    free(ptr);
    ptr = NULL;  // 置空

    // 第二次 free 前检查
    if (ptr != NULL) {
        free(ptr);
    }
}
```

### 预防措施
1. free 后立即置 NULL
2. 使用智能指针
3. 使用内存检测工具

---

## 案例7：栈溢出

### bug 描述
函数递归调用过深或局部数组过大，导致栈空间耗尽。

### 示例代码
```c
#include <stdio.h>

void stack_overflow() {
    int arr[10000];  // 大局部数组
    arr[0] = 1;
    printf("arr[0] = %d\n", arr[0]);
}

void recursive_overflow() {
    int arr[100];  // 每次调用占用栈空间
    arr[0] = 1;
    recursive_overflow();  // 无限递归
}

int main() {
    // 选择一种情况
    // stack_overflow();
    recursive_overflow();
    return 0;
}
```

### 编译命令
```bash
gcc -g -O0 -o stack_overflow stack_overflow.c
```

### 运行命令
```bash
./stack_overflow
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./stack_overflow

# 2. 运行程序
(gdb) run

# 3. 程序崩溃后查看调用栈
(gdb) bt
#0  recursive_overflow () at stack_overflow.c:10
#1  0x0000555555555179 in recursive_overflow () at stack_overflow.c:12
#2  0x0000555555555179 in recursive_overflow () at stack_overflow.c:12
...
#1023 0x0000555555555179 in recursive_overflow () at stack_overflow.c:12

# 4. 查看栈指针
(gdb) print $rsp
$1 = (void *) 0x7fffffffe000

# 5. 检查栈大小
(gdb) info proc mappings
...
0x7fff80000000 0x7fff80021000 0x21000    0x00000000 rw-p  [stack]
```

### 崩溃信息
```
Program received signal SIGSEGV, Segmentation fault.
```

### 问题分析
- 无限递归导致栈空间耗尽
- 栈溢出导致访问无效内存
- 最终触发段错误

### 修复方案
```c
void recursive_fixed(int n) {
    if (n <= 0) {
        return;  // 递归终止条件
    }
    int arr[100];
    arr[0] = n;
    recursive_fixed(n - 1);
}

int main() {
    recursive_fixed(100);  // 有限递归
    return 0;
}
```

### 预防措施
1. 确保递归有终止条件
2. 避免过大的局部数组
3. 使用堆内存替代

---

## 案例8：死循环

### bug 描述
程序进入无限循环，无法正常退出。

### 示例代码
```c
#include <stdio.h>

void infinite_loop() {
    int i = 0;
    while (i < 10) {
        printf("i = %d\n", i);
        i++;  // 忘记 i++
        // 实际上会无限循环
    }
}

void incorrect_condition() {
    int x = 0;
    while (x != 10) {
        printf("x = %d\n", x);
        x += 2;  // x 永远不会等于 10
    }
}

int main() {
    incorrect_condition();
    return 0;
}
```

### 编译命令
```bash
gcc -g -O0 -o infinite_loop infinite_loop.c
```

### 运行命令
```bash
./infinite_loop
# 程序不会退出
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./infinite_loop

# 2. 运行程序（Ctrl+C 中断）
(gdb) run
^C
Program received signal SIGINT, Interrupt.

# 3. 查看当前位置
(gdb) where
#0  incorrect_condition () at infinite_loop.c:17
#1  0x0000555555555169 in main () at infinite_loop.c:22

# 4. 查看变量
(gdb) print x
$1 = 100000  # x 已经很大

# 5. 单步执行观察循环
(gdb) continue
^C
(gdb) print x
$2 = 200000

# 6. 分析循环条件
(gdb) list
15      void incorrect_condition() {
16          int x = 0;
17          while (x != 10) {
18              printf("x = %d\n", x);
19              x += 2;
20          }
21      }
```

### 崩溃信息
```
程序不会崩溃，但会一直运行
```

### 问题分析
- x 从 0 开始，每次增加 2
- x 的值是偶数：0, 2, 4, 6, 8, 10, 12...
- 但条件是 x != 10，当 x=10 时会退出
- 实际上当 x=10 时条件为假，会退出

### 修复方案
```c
void incorrect_condition_fixed() {
    int x = 0;
    while (x < 10) {  // 使用 < 而非 !=
        printf("x = %d\n", x);
        x += 2;
    }
}
```

### 预防措施
1. 检查循环条件的逻辑
2. 确保循环变量能到达终止条件
3. 使用代码审查

---

## 案例9：递归爆栈

### bug 描述
递归调用深度过大，导致栈空间耗尽。

### 示例代码
```c
#include <stdio.h>

int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main() {
    int result = fibonacci(50);  // 太大的递归深度
    printf("fib(50) = %d\n", result);
    return 0;
}
```

### 编译命令
```bash
gcc -g -O0 -o recursive_stack recursive_stack.c
```

### 运行命令
```bash
./recursive_stack
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./recursive_stack

# 2. 运行程序
(gdb) run

# 3. 程序可能很慢，Ctrl+C 中断
^C

# 4. 查看调用栈
(gdb) bt
#0  fibonacci (n=48) at recursive_stack.c:3
#1  0x0000555555555179 in fibonacci (n=49) at recursive_stack.c:7
#2  0x0000555555555179 in fibonacci (n=50) at recursive_stack.c:7
...

# 5. 查看栈深度
(gdb) bt | wc -l
123456  # 大量递归调用
```

### 崩溃信息
```
程序可能很慢，最终可能栈溢出
```

### 问题分析
- fibonacci(50) 会导致大量递归调用
- 时间复杂度是 O(2^n)
- 栈空间可能耗尽

### 修复方案
```c
#include <stdio.h>

// 使用迭代
int fibonacci_iterative(int n) {
    if (n <= 1) return n;

    int a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

// 使用记忆化
int fib_memo[100];
int fibonacci_memo(int n) {
    if (n <= 1) return n;
    if (fib_memo[n] != -1) return fib_memo[n];
    fib_memo[n] = fibonacci_memo(n - 1) + fibonacci_memo(n - 2);
    return fib_memo[n];
}

int main() {
    for (int i = 0; i < 100; i++) fib_memo[i] = -1;

    printf("fib(50) = %d\n", fibonacci_iterative(50));
    printf("fib(50) = %d\n", fibonacci_memo(50));
    return 0;
}
```

### 预防措施
1. 使用迭代替代深递归
2. 使用记忆化减少重复计算
3. 限制递归深度

---

## 案例10：多线程数据竞争

### bug 描述
多个线程同时访问共享数据，没有同步机制。

### 示例代码
```c
#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 100
#define ITERATIONS 10000

int counter = 0;

void* increment(void* arg) {
    for (int i = 0; i < ITERATIONS; i++) {
        counter++;  // 数据竞争
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment, NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Counter: %d (expected: %d)\n", counter, NUM_THREADS * ITERATIONS);
    return 0;
}
```

### 编译命令
```bash
gcc -g -O0 -pthread -o data_race data_race.c
```

### 运行命令
```bash
./data_race
# 多次运行，结果不同
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./data_race

# 2. 在 increment 函数设置断点
(gdb) break increment

# 3. 运行程序
(gdb) run

# 4. 多次到达断点，查看 counter
(gdb) print counter
$1 = 12345

(gdb) continue
(gdb) print counter
$2 = 12346

# 5. 查看线程
(gdb) info threads
  Id   Target Id          Frame
* 1    Thread 0x7ffff7fc5740 (LWP 12345) increment () at data_race.c:10
  2    Thread 0x7ffff77c4700 (LWP 12346) increment () at data_race.c:10
...
```

### 崩溃信息
```
Counter: 567890 (expected: 1000000)
```

### 问题分析
- counter++ 不是原子操作
- 多个线程同时读写 counter
- 导致数据丢失

### 修复方案
```c
#include <stdio.h>
#include <pthread.h>
#include <pthread_mutex.h>

#define NUM_THREADS 100
#define ITERATIONS 10000

int counter = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* increment(void* arg) {
    for (int i = 0; i < ITERATIONS; i++) {
        pthread_mutex_lock(&mutex);
        counter++;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment, NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Counter: %d (expected: %d)\n", counter, NUM_THREADS * ITERATIONS);
    return 0;
}
```

### 预防措施
1. 使用互斥锁保护共享数据
2. 使用原子操作
3. 使用线程安全的数据结构

---

## 案例11：死锁

### bug 描述
两个线程相互等待对方持有的锁。

### 示例代码
```c
#include <stdio.h>
#include <pthread.h>

pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;

void* thread1_func(void* arg) {
    printf("Thread 1: Locking mutex1\n");
    pthread_mutex_lock(&mutex1);
    usleep(100000);

    printf("Thread 1: Trying to lock mutex2\n");
    pthread_mutex_lock(&mutex2);  // 死锁

    pthread_mutex_unlock(&mutex2);
    pthread_mutex_unlock(&mutex1);
    return NULL;
}

void* thread2_func(void* arg) {
    printf("Thread 2: Locking mutex2\n");
    pthread_mutex_lock(&mutex2);
    usleep(100000);

    printf("Thread 2: Trying to lock mutex1\n");
    pthread_mutex_lock(&mutex1);  // 死锁

    pthread_mutex_unlock(&mutex1);
    pthread_mutex_unlock(&mutex2);
    return NULL;
}

int main() {
    pthread_t t1, t2;

    pthread_create(&t1, NULL, thread1_func, NULL);
    pthread_create(&t2, NULL, thread2_func, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Done\n");
    return 0;
}
```

### 编译命令
```bash
gcc -g -O0 -pthread -o deadlock deadlock.c
```

### 运行命令
```bash
./deadlock
# 程序会挂起
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./deadlock

# 2. 运行程序，Ctrl+C 中断
(gdb) run
^C

# 3. 查看所有线程
(gdb) info threads
  Id   Target Id          Frame
* 1    Thread 0x7ffff7fc5740 (LWP 12345) __GI___pthread_mutex_lock (mutex=0x5555555560a0 <mutex1>) at ../nptl/pthread_mutex_lock.c:74
  2    Thread 0x7ffff77c4700 (LWP 12346) __GI___pthread_mutex_lock (mutex=0x5555555560c0 <mutex2>) at ../nptl/pthread_mutex_lock.c:74

# 4. 查看线程 1 的调用栈
(gdb) thread 1
(gdb) bt
#0  __GI___pthread_mutex_lock (mutex=0x5555555560a0 <mutex1>) at ../nptl/pthread_mutex_lock.c:74
#1  0x00005555555551a9 in thread1_func (arg=0x0) at deadlock.c:10
#2  0x00007ffff7a8b6db in start_thread (arg=0x7ffff77c4700) at pthread_create.c:463

# 5. 查看线程 2 的调用栈
(gdb) thread 2
(gdb) bt
#0  __GI___pthread_mutex_lock (mutex=0x5555555560c0 <mutex2>) at ../nptl/pthread_mutex_lock.c:74
#1  0x00005555555551f9 in thread2_func (arg=0x0) at deadlock.c:19
#2  0x00007ffff7a8b6db in start_thread (arg=0x7ffff6fc3700) at pthread_create.c:463

# 6. 分析：Thread 1 持有 mutex1 等待 mutex2，Thread 2 持有 mutex2 等待 mutex1
```

### 崩溃信息
```
程序挂起，无输出
```

### 问题分析
- Thread 1: 持有 mutex1，等待 mutex2
- Thread 2: 持有 mutex2，等待 mutex1
- 形成循环等待，导致死锁

### 修复方案
```c
// 方案1：统一加锁顺序
void* thread1_func(void* arg) {
    pthread_mutex_lock(&mutex1);  // 先锁 mutex1
    pthread_mutex_lock(&mutex2);  // 再锁 mutex2
    // ...
    pthread_mutex_unlock(&mutex2);
    pthread_mutex_unlock(&mutex1);
    return NULL;
}

void* thread2_func(void* arg) {
    pthread_mutex_lock(&mutex1);  // 先锁 mutex1（与 thread1 相同顺序）
    pthread_mutex_lock(&mutex2);  // 再锁 mutex2
    // ...
    pthread_mutex_unlock(&mutex2);
    pthread_mutex_unlock(&mutex1);
    return NULL;
}

// 方案2：使用 pthread_mutex_trylock
void* thread1_func(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex1);
        if (pthread_mutex_trylock(&mutex2) == 0) {
            break;  // 成功获取两个锁
        }
        pthread_mutex_unlock(&mutex1);  // 释放已持有的锁
        usleep(1000);
    }
    // ...
}
```

### 预防措施
1. 统一加锁顺序
2. 使用 trylock 避免阻塞
3. 设置锁超时

---

## 案例12：未初始化变量

### bug 描述
变量未初始化就使用，导致未定义行为。

### 示例代码
```c
#include <stdio.h>

void use_uninitialized() {
    int x;
    int arr[5];

    // 未初始化就使用
    printf("x = %d\n", x);
    printf("arr[0] = %d\n", arr[0]);
}

int main() {
    use_uninitialized();
    return 0;
}
```

### 编译命令
```bash
gcc -g -O0 -o uninitialized uninitialized.c
```

### 运行命令
```bash
./uninitialized
# 输出随机值
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./uninitialized

# 2. 在 use_uninitialized 函数设置断点
(gdb) break use_uninitialized

# 3. 运行程序
(gdb) run

# 4. 查看变量
(gdb) print x
$1 = 32767  # 未初始化，随机值

(gdb) print arr
$2 = {0, 0, 0, 0, 0}  # 栈上残留值

# 5. 查看内存
(gdb) x/4x &x
0x7fffffffe500: 0x00007fff 0x00000000 0x55555555 0x00005555
```

### 崩溃信息
```
程序不会崩溃，但输出随机值
```

### 问题分析
- x 和 arr 未初始化
- 栈上残留了之前的值
- 使用未初始化变量是未定义行为

### 修复方案
```c
void use_initialized() {
    int x = 0;  // 初始化
    int arr[5] = {0};  // 初始化为 0

    printf("x = %d\n", x);
    printf("arr[0] = %d\n", arr[0]);
}
```

### 预防措施
1. 声明变量时初始化
2. 使用 `-Wall -Wuninitialized` 编译选项
3. 使用静态分析工具

---

## 案例13：动态库加载失败

### bug 描述
程序无法找到或加载动态库。

### 示例代码

`lib.c`：
```c
#include <stdio.h>

void lib_function() {
    printf("Hello from library!\n");
}
```

`lib.h`：
```c
#ifndef LIB_H
#define LIB_H

void lib_function();

#endif
```

`main.c`：
```c
#include <stdio.h>
#include "lib.h"

int main() {
    printf("Before library call\n");
    lib_function();
    printf("After library call\n");
    return 0;
}
```

### 编译命令
```bash
# 编译动态库
gcc -shared -o libtest.so lib.c

# 编译主程序
gcc -g -O0 -o app main.c -L. -ltest
```

### 运行命令
```bash
./app
# 错误：error while loading shared libraries: libtest.so
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./app

# 2. 运行程序
(gdb) run
During startup program exited with code 0x7f.

# 3. 查看动态库加载情况
(gdb) info sharedlibrary
No shared libraries loaded at this time.

# 4. 设置库路径
(gdb) set env LD_LIBRARY_PATH=.

# 5. 重新运行
(gdb) run
Reading symbols from ./libtest.so...
done.
```

### 崩溃信息
```
error while loading shared libraries: libtest.so: cannot open shared object file
```

### 问题分析
- 程序找不到 libtest.so
- 动态库路径未配置

### 修复方案
```bash
# 方法1：设置环境变量
export LD_LIBRARY_PATH=.
./app

# 方法2：将库放到系统路径
sudo cp libtest.so /usr/lib/
sudo ldconfig

# 方法3：编译时指定 RPATH
gcc -g -O0 -o app main.c -L. -ltest -Wl,-rpath,.
```

### 预防措施
1. 编译时指定 RPATH
2. 使用 pkg-config 管理库路径
3. 编写安装脚本

---

## 案例14：函数返回值异常

### bug 描述
函数返回值不符合预期。

### 示例代码
```c
#include <stdio.h>
#include <stdbool.h>

bool find_element(int arr[], int size, int target, int *result) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            *result = i;
            return true;
        }
    }
    // 忘记 return false
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int result;

    if (find_element(arr, 5, 3, &result)) {
        printf("Found at index: %d\n", result);
    } else {
        printf("Not found\n");
    }

    return 0;
}
```

### 编译命令
```bash
gcc -g -O0 -Wreturn-type -o bad_return bad_return.c
```

### 运行命令
```bash
./bad_return
# 输出可能不符合预期
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./bad_return

# 2. 在 find_element 函数设置断点
(gdb) break find_element

# 3. 运行程序
(gdb) run

# 4. 单步执行到循环结束
(gdb) until 15

# 5. 查看返回值
(gdb) finish
Run till exit from #0  find_element () at bad_return.c:4
0x0000555555555169 in main () at bad_return.c:17
Value returned is $1 = 184  # 未定义值
```

### 崩溃信息
```
程序不会崩溃，但返回值不确定
```

### 问题分析
- 函数在某些路径没有 return 语句
- 返回值是未定义的
- 可能导致逻辑错误

### 修复方案
```c
bool find_element(int arr[], int size, int target, int *result) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            *result = i;
            return true;
        }
    }
    return false;  // 添加返回语句
}
```

### 预防措施
1. 确保所有路径都有返回值
2. 使用 `-Wreturn-type` 编译选项
3. 使用静态分析工具

---

## 案例15：程序结果不符合预期但不崩溃

### bug 描述
程序运行正常，但输出结果错误。

### 示例代码
```c
#include <stdio.h>

int calculate(int n) {
    int sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += i;
    }
    return sum;
}

int main() {
    // 计算 1+2+...+100
    int result = calculate(100);
    printf("Sum of 1 to 100 = %d\n", result);

    // 预期：5050
    // 实际：?
    return 0;
}
```

### 编译命令
```bash
gcc -g -O0 -o wrong_result wrong_result.c
```

### 运行命令
```bash
./wrong_result
Sum of 1 to 100 = 5050  # 结果正确
```

### GDB 调试步骤
```bash
# 1. 启动 GDB
gdb ./wrong_result

# 2. 在 calculate 函数设置断点
(gdb) break calculate

# 3. 运行程序
(gdb) run

# 4. 查看参数
(gdb) info args
n = 100

# 5. 单步执行，观察循环
(gdb) next
(gdb) print i
$1 = 1
(gdb) print sum
$2 = 1

# 6. 继续执行，观察最终结果
(gdb) until return
(gdb) print sum
$3 = 5050

# 7. 验证计算
(gdb) call (int)100*101/2
$4 = 5050
```

### 崩溃信息
```
程序不会崩溃，输出结果正确
```

### 问题分析
- 如果结果正确，说明算法正确
- 如果结果错误，需要检查：
  - 循环条件
  - 累加逻辑
  - 数据类型

### 修复方案
```c
// 如果结果错误，检查以下几点：
int calculate_fixed(int n) {
    // 1. 检查循环条件
    for (int i = 1; i <= n; i++) {  // <= 而非 <

        // 2. 检查累加逻辑
        sum += i;  // += 而非 =

        // 3. 检查返回值
    }
    return sum;
}
```

### 预防措施
1. 编写单元测试验证结果
2. 使用断言检查中间结果
3. 代码审查

---

## 本章练习

### 练习1：案例分析
分析以下崩溃信息，判断属于哪种 bug 类型：
```
Program received signal SIGSEGV, Segmentation fault.
#0  0x000055555555514a in process (data=0x0) at main.c:42
```

### 练习2：调试练习
选择一个案例，按照调试步骤完整执行一遍。

### 练习3：修复练习
针对案例10（多线程数据竞争），编写修复后的完整代码。

---

## 小结

本章提供了15个完整的调试案例，覆盖了常见的 bug 类型：

1. **空指针崩溃**：访问 NULL 指针
2. **数组越界**：访问超出数组边界
3. **vector 越界**：C++ 容器越界访问
4. **野指针**：使用失效的指针
5. **use-after-free**：释放后使用
6. **double free**：重复释放
7. **栈溢出**：递归过深或局部数组过大
8. **死循环**：循环条件错误
9. **递归爆栈**：递归深度过大
10. **多线程数据竞争**：无同步的共享访问
11. **死锁**：循环等待锁
12. **未初始化变量**：变量未初始化
13. **动态库加载失败**：库路径问题
14. **函数返回值异常**：缺少 return 语句
15. **结果不符合预期**：逻辑错误

每个案例都包含：
- bug 描述
- 示例代码
- 编译和运行命令
- GDB 调试步骤
- 崩溃信息
- 问题分析
- 修复方案
- 预防措施

通过这些案例，你可以快速识别和解决类似的调试问题。

---

**本章结束**：GDB 调试案例库学习完成，建议结合实际项目进行练习。
