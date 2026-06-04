# 第26章 GDB实战练习题

## 本章目标

通过实战练习巩固所学知识，从简单到复杂的15道练习题，帮助你掌握 GDB 调试技巧。

## 必备前置知识

- GDB 基本操作
- C/C++ 编程基础
- Linux 命令行基础

## 核心概念

### 练习方法

1. **先思考，后操作**：在动手之前，先分析问题可能的原因
2. **记录过程**：记录每一步操作和结果
3. **总结经验**：每道题完成后，总结调试技巧
4. **举一反三**：尝试用不同方法解决同一问题

---

## 练习题列表

### 练习1：调试 Hello World

**题目描述**：
调试一个简单的 hello world 程序，学习 GDB 基本操作。

**源代码** (hello.c)：
```c
#include <stdio.h>

int main() {
    int x = 10;
    int y = 20;
    int sum = x + y;
    printf("Hello, World!\n");
    printf("Sum = %d\n", sum);
    return 0;
}
```

**步骤提示**：
1. 编译程序：`gcc -g -O0 -o hello hello.c`
2. 启动 GDB：`gdb ./hello`
3. 在 main 函数设置断点：`break main`
4. 运行程序：`run`
5. 单步执行：`next`（多次）
6. 查看变量：`print x`、`print y`、`print sum`
7. 继续运行：`continue`
8. 退出 GDB：`quit`

**预期结果**：
- 能够设置和命中断点
- 能够查看变量值
- 能够单步执行程序
- 程序正常输出 "Hello, World!" 和 "Sum = 30"

---

### 练习2：查看变量变化

**题目描述**：
编写一个循环程序，在循环中观察变量的变化。

**源代码** (loop.c)：
```c
#include <stdio.h>

int main() {
    int sum = 0;
    for (int i = 0; i < 10; i++) {
        sum += i;
        printf("i=%d, sum=%d\n", i, sum);
    }
    printf("Final sum = %d\n", sum);
    return 0;
}
```

**步骤提示**：
1. 编译并启动 GDB
2. 在 `sum += i` 这行设置断点
3. 运行程序，观察每次循环时 i 和 sum 的值
4. 使用 `continue` 继续执行，观察变量变化
5. 使用 `display i` 和 `display sum` 自动显示变量

**预期结果**：
- 能够观察到 i 从 0 增加到 9
- 能够观察到 sum 从 0 增加到 45
- 理解循环中变量的变化过程

---

### 练习3：使用断点定位 if 分支

**题目描述**：
调试一个包含多个分支的程序，使用条件断点定位特定分支。

**源代码** (branch.c)：
```c
#include <stdio.h>

void process(int type) {
    if (type == 1) {
        printf("Type 1: Processing A\n");
    } else if (type == 2) {
        printf("Type 2: Processing B\n");
    } else if (type == 3) {
        printf("Type 3: Processing C\n");
    } else {
        printf("Unknown type\n");
    }
}

int main() {
    int types[] = {1, 2, 3, 1, 2, 3, 4};
    for (int i = 0; i < 7; i++) {
        process(types[i]);
    }
    return 0;
}
```

**步骤提示**：
1. 编译并启动 GDB
2. 在 process 函数设置条件断点：`break process if type == 3`
3. 运行程序，观察只有 type==3 时才会暂停
4. 清除断点，尝试其他条件

**预期结果**：
- 理解条件断点的使用
- 能够快速定位特定分支
- 当 type==3 时程序暂停，查看调用栈

---

### 练习4：调试数组越界

**题目描述**：
调试一个数组越界访问的程序。

**源代码** (array.c)：
```c
#include <stdio.h>
#include <stdlib.h>

void process_array() {
    int arr[5] = {1, 2, 3, 4, 5};
    printf("arr[0] = %d\n", arr[0]);
    printf("arr[4] = %d\n", arr[4]);
    printf("arr[5] = %d\n", arr[5]);  // 越界访问
}

int main() {
    process_array();
    return 0;
}
```

**步骤提示**：
1. 编译并启动 GDB
2. 在 process_array 函数设置断点
3. 单步执行，观察数组访问
4. 使用 `x/10x arr` 查看内存布局
5. 观察 arr[5] 访问的是什么内存

**预期结果**：
- 程序可能崩溃或输出异常值
- 能够通过内存查看发现越界访问
- 理解数组越界的危害

---

### 练习5：调试空指针

**题目描述**：
调试一个空指针解引用的程序。

**源代码** (null_ptr.c)：
```c
#include <stdio.h>
#include <stdlib.h>

void process_data(int *data) {
    if (data == NULL) {
        printf("Error: NULL pointer\n");
        return;
    }
    printf("Data = %d\n", *data);
}

int main() {
    int *ptr = NULL;
    process_data(ptr);
    return 0;
}
```

**步骤提示**：
1. 编译并启动 GDB
2. 在 process_data 函数设置断点
3. 运行程序，观察 ptr 的值
4. 查看调用栈：`bt`
5. 查看参数：`info args`

**预期结果**：
- 能够发现 ptr 为 NULL
- 理解空指针检查的重要性
- 程序输出 "Error: NULL pointer"（如果代码有检查）

---

### 练习6：调试 C++ 类对象

**题目描述**：
调试一个包含 C++ 类的程序，查看对象状态。

**源代码** (class.cpp)：
```cpp
#include <iostream>
#include <string>

class Person {
private:
    std::string name;
    int age;
public:
    Person(const std::string& n, int a) : name(n), age(a) {}
    void display() const {
        std::cout << "Name: " << name << ", Age: " << age << std::endl;
    }
    void set_age(int a) { age = a; }
    int get_age() const { return age; }
};

int main() {
    Person p("Alice", 25);
    p.display();
    p.set_age(30);
    p.display();
    return 0;
}
```

**步骤提示**：
1. 编译：`g++ -g -O0 -o class class.cpp`
2. 启动 GDB
3. 在 main 函数设置断点
4. 单步执行，观察对象创建
5. 查看对象：`print p`
6. 查看成员：`print p.name`、`print p.age`
7. 查看类型：`ptype Person`

**预期结果**：
- 能够查看 C++ 对象的成员
- 理解 C++ 对象的内存布局
- 能够调用成员函数

---

### 练习7：调试 STL vector

**题目描述**：
调试一个使用 STL vector 的程序，查看容器状态。

**源代码** (vector.cpp)：
```cpp
#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> nums = {5, 2, 8, 1, 9, 3};

    std::cout << "Size: " << nums.size() << std::endl;
    std::cout << "Capacity: " << nums.capacity() << std::endl;

    std::sort(nums.begin(), nums.end());

    for (int n : nums) {
        std::cout << n << " ";
    }
    std::cout << std::endl;

    nums.push_back(10);
    std::cout << "After push_back - Size: " << nums.size() << std::endl;

    return 0;
}
```

**步骤提示**：
1. 编译并启动 GDB
2. 在 main 函数设置断点
3. 单步执行，观察 vector 状态
4. 使用 `print nums` 查看 vector
5. 查看 `nums._M_impl` 成员了解内部实现
6. 观察排序前后的变化

**预期结果**：
- 能够查看 vector 的大小和容量
- 能够观察排序过程
- 理解 STL 容器的内部结构

---

### 练习8：调试递归函数

**题目描述**：
调试一个递归函数，观察调用栈的变化。

**源代码** (recursion.c)：
```c
#include <stdio.h>

int factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

int main() {
    int result = factorial(5);
    printf("5! = %d\n", result);
    return 0;
}
```

**步骤提示**：
1. 编译并启动 GDB
2. 在 factorial 函数设置断点
3. 运行程序，每次暂停时查看调用栈：`bt`
4. 观察栈帧的增加和减少
5. 使用 `info frame` 查看当前帧信息

**预期结果**：
- 能够观察递归调用的栈帧
- 理解递归的执行过程
- 能够计算 5! = 120

---

### 练习9：调试多文件 CMake 项目

**题目描述**：
调试一个使用 CMake 构建的多文件项目。

**项目结构**：
```
project/
├── CMakeLists.txt
├── include/
│   └── math_utils.h
├── src/
│   ├── math_utils.c
│   └── main.c
```

**文件内容**：

`CMakeLists.txt`：
```cmake
cmake_minimum_required(VERSION 3.10)
project(MathProject)
set(CMAKE_C_STANDARD 11)
add_executable(math_app src/main.c src/math_utils.c)
target_include_directories(math_app PRIVATE include)
```

`include/math_utils.h`：
```c
#ifndef MATH_UTILS_H
#define MATH_UTILS_H

int add(int a, int b);
int multiply(int a, int b);

#endif
```

`src/math_utils.c`：
```c
#include "math_utils.h"

int add(int a, int b) {
    return a + b;
}

int multiply(int a, int b) {
    return a * b;
}
```

`src/main.c`：
```c
#include <stdio.h>
#include "math_utils.h"

int main() {
    int x = 10, y = 20;
    int sum = add(x, y);
    int product = multiply(x, y);
    printf("Sum: %d, Product: %d\n", sum, product);
    return 0;
}
```

**步骤提示**：
1. 使用 CMake 构建：
```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
```
2. 启动 GDB：`gdb ./math_app`
3. 在 add 函数设置断点：`break add`
4. 运行程序，观察参数传递
5. 查看文件列表：`info sources`
6. 在不同文件设置断点

**预期结果**：
- 能够在多文件项目中调试
- 理解断点在不同文件中的使用
- 能够查看不同文件的源代码

---

### 练习10：制造并分析 core dump

**题目描述**：
制造一个崩溃程序，生成 core 文件并分析。

**源代码** (crash.c)：
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(char *input) {
    char buffer[10];
    strcpy(buffer, input);  // 缓冲区溢出
    printf("Buffer: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input>\n", argv[0]);
        return 1;
    }

    // 启用 core dump
    setrlimit(RLIMIT_CORE, &(struct rlimit){RLIM_INFINITY, RLIM_INFINITY});

    vulnerable_function(argv[1]);
    return 0;
}
```

**步骤提示**：
1. 编译：`gcc -g -O0 -o crash crash.c`
2. 启用 core dump：`ulimit -c unlimited`
3. 运行程序并制造崩溃：`./crash "AAAAA...（超过10个字符）"`
4. 查找 core 文件：`ls -la core*`
5. 分析 core 文件：`gdb ./crash core`
6. 查看调用栈：`bt`
7. 查看崩溃时的状态

**预期结果**：
- 程序崩溃并生成 core 文件
- 能够通过 core 文件分析崩溃原因
- 理解缓冲区溢出的危害

---

### 练习11：调试多线程程序

**题目描述**：
调试一个简单的多线程程序。

**源代码** (thread.c)：
```c
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 3

void* thread_func(void* arg) {
    int id = *(int*)arg;
    printf("Thread %d started\n", id);

    for (int i = 0; i < 5; i++) {
        printf("Thread %d: iteration %d\n", id, i);
        usleep(100000);  // 100ms
    }

    printf("Thread %d finished\n", id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads finished\n");
    return 0;
}
```

**步骤提示**：
1. 编译：`gcc -g -O0 -pthread -o thread thread.c`
2. 启动 GDB
3. 在 thread_func 设置断点
4. 运行程序
5. 查看线程：`info threads`
6. 切换线程：`thread 2`
7. 查看调用栈：`bt`
8. 在所有线程执行命令：`thread apply all bt`

**预期结果**：
- 能够查看所有线程信息
- 能够切换到不同线程
- 理解多线程调试的基本方法

---

### 练习12：定位死锁

**题目描述**：
调试一个发生死锁的程序。

**源代码** (deadlock.c)：
```c
#include <stdio.h>
#include <pthread.h>

pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;

void* thread1_func(void* arg) {
    printf("Thread 1: Locking mutex1\n");
    pthread_mutex_lock(&mutex1);
    printf("Thread 1: Locked mutex1, sleeping...\n");
    usleep(100000);

    printf("Thread 1: Trying to lock mutex2\n");
    pthread_mutex_lock(&mutex2);  // 死锁点
    printf("Thread 1: Locked mutex2\n");

    pthread_mutex_unlock(&mutex2);
    pthread_mutex_unlock(&mutex1);
    return NULL;
}

void* thread2_func(void* arg) {
    printf("Thread 2: Locking mutex2\n");
    pthread_mutex_lock(&mutex2);
    printf("Thread 2: Locked mutex2, sleeping...\n");
    usleep(100000);

    printf("Thread 2: Trying to lock mutex1\n");
    pthread_mutex_lock(&mutex1);  // 死锁点
    printf("Thread 2: Locked mutex1\n");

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

**步骤提示**：
1. 编译：`gcc -g -O0 -pthread -o deadlock deadlock.c`
2. 启动 GDB
3. 在 thread1_func 和 thread2_func 的锁操作处设置断点
4. 运行程序
5. 观察线程状态：`info threads`
6. 切换线程，查看调用栈
7. 使用 `thread apply all bt` 查看所有线程

**预期结果**：
- 程序会死锁
- 能够通过 GDB 分析死锁原因
- 理解死锁的四个条件

---

### 练习13：调试动态库

**题目描述**：
调试一个使用动态库的程序。

**项目结构**：
```
project/
├── lib/
│   ├── mylib.c
│   └── mylib.h
├── src/
│   └── main.c
└── Makefile
```

**文件内容**：

`lib/mylib.h`：
```c
#ifndef MYLIB_H
#define MYLIB_H

int library_function(int x);

#endif
```

`lib/mylib.c`：
```c
#include "mylib.h"

int library_function(int x) {
    return x * 2 + 1;
}
```

`src/main.c`：
```c
#include <stdio.h>
#include "mylib.h"

int main() {
    int result = library_function(10);
    printf("Result: %d\n", result);
    return 0;
}
```

`Makefile`：
```makefile
CC = gcc
CFLAGS = -g -O0

all: libmylib.so main

libmylib.so: lib/mylib.c lib/mylib.h
	$(CC) $(CFLAGS) -shared -o libmylib.so lib/mylib.c

main: src/main.c lib/mylib.h libmylib.so
	$(CC) $(CFLAGS) -o main src/main.c -L. -lmylib

clean:
	rm -f libmylib.so main

debug: all
	LD_LIBRARY_PATH=. gdb ./main
```

**步骤提示**：
1. 构建项目：`make`
2. 启动 GDB：`make debug` 或 `LD_LIBRARY_PATH=. gdb ./main`
3. 在 library_function 设置断点
4. 运行程序
5. 查看共享库：`info sharedlibrary`
6. 单步执行，观察函数调用

**预期结果**：
- 能够调试动态库中的函数
- 理解动态库的加载过程
- 能够查看共享库信息

---

### 练习14：远程调试模拟

**题目描述**：
模拟远程调试场景（在同一台机器上）。

**步骤提示**：
1. 编译程序：`gcc -g -O0 -o remote_app remote_app.c`
2. 在终端1启动 GDB server：`gdbserver :1234 ./remote_app`
3. 在终端2启动 GDB：`gdb ./remote_app`
4. 连接远程：`target remote :1234`
5. 设置断点并运行
6. 使用 `monitor` 命令与 GDB server 交互

**示例代码** (remote_app.c)：
```c
#include <stdio.h>

void process() {
    int data[] = {1, 2, 3, 4, 5};
    int sum = 0;
    for (int i = 0; i < 5; i++) {
        sum += data[i];
    }
    printf("Sum = %d\n", sum);
}

int main() {
    printf("Starting...\n");
    process();
    printf("Finished.\n");
    return 0;
}
```

**预期结果**：
- 能够建立远程调试连接
- 能够在远程调试中使用断点
- 理解远程调试的工作原理

---

### 练习15：工业项目崩溃问题综合分析

**题目描述**：
分析一个模拟的工业项目崩溃问题，综合运用所学知识。

**场景描述**：
```
程序在处理订单时崩溃，错误日志显示：
SIGSEGV at address 0x0000000000000008

崩溃位置：
#0  0x000055555555514a in process_order (order=0x0, item_count=10) at src/order.c:89
#1  0x0000555555555200 in handle_transaction (trans=0x555555559010) at src/transaction.c:156
#2  0x0000555555555300 in main (argc=3, argv=0x7fffffffe588) at src/main.c:45
```

**示例代码**：

`src/main.c`：
```c
#include <stdio.h>
#include "transaction.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <order_id>\n", argv[0]);
        return 1;
    }

    Transaction trans;
    trans.order_id = atoi(argv[1]);
    trans.type = ORDER_TYPE_NEW;

    handle_transaction(&trans);

    return 0;
}
```

`src/transaction.c`：
```c
#include "transaction.h"
#include "order.h"

void handle_transaction(Transaction *trans) {
    Order *order = NULL;

    if (trans->type == ORDER_TYPE_NEW) {
        order = create_order(trans->order_id);
    } else if (trans->type == ORDER_TYPE_UPDATE) {
        order = find_order(trans->order_id);
    }

    // 问题：没有检查 order 是否为 NULL
    process_order(order, 10);
}
```

`src/order.c`：
```c
#include "order.h"
#include <stdlib.h>

Order* create_order(int id) {
    Order *order = malloc(sizeof(Order));
    if (order) {
        order->id = id;
        order->items = NULL;
        order->item_count = 0;
    }
    return order;
}

void process_order(Order *order, int item_count) {
    // 崩溃点：order 为 NULL
    printf("Processing order %d with %d items\n", order->id, item_count);
    // ... 处理逻辑
}
```

**步骤提示**：
1. 创建项目并编译
2. 分析崩溃信息
3. 使用 GDB 加载程序和 core 文件
4. 查看调用栈和变量状态
5. 定位问题根因
6. 制定修复方案
7. 验证修复

**预期结果**：
- 能够完整分析崩溃问题
- 能够定位到 NULL 指针问题
- 能够提出修复方案
- 理解工业项目的调试流程

---

## 本章练习

### 综合练习1：调试策略设计

设计一个调试策略，用于定位以下类型的问题：
1. 空指针崩溃
2. 内存泄漏
3. 死锁
4. 性能问题

要求：
- 列出每种问题的调试步骤
- 选择合适的工具
- 说明预期结果

### 综合练习2：调试记录编写

根据练习15的场景，编写一份完整的调试记录，包含：
- 问题描述
- 环境信息
- 调试过程
- 问题分析
- 修复方案
- 测试验证

### 综合练习3：调试技巧总结

总结本章练习中使用的调试技巧，包括：
- 常用断点设置方法
- 变量查看技巧
- 内存分析方法
- 多线程调试技巧

---

## 小结

本章提供了15道从简单到复杂的实战练习题，覆盖了以下内容：

1. **基础操作**：Hello World、变量查看、断点使用
2. **问题调试**：数组越界、空指针、类型问题
3. **C++ 调试**：类对象、STL 容器
4. **高级调试**：递归、多文件项目、core dump 分析
5. **多线程调试**：线程查看、死锁定位
6. **动态库调试**：共享库、远程调试
7. **综合应用**：工业项目崩溃分析

通过这些练习，你应该能够：
- 熟练使用 GDB 的各种功能
- 系统化地调试各类问题
- 编写规范的调试记录
- 应对工业项目的调试需求

---

**下一章**：[27-GDB调试案例库](27-GDB调试案例库.md)
