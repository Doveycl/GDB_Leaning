# 第17章 调试动态库 - .so / .dll

## 本章目标

通过本章学习，你将掌握：
- 动态库的基本概念和工作原理
- 如何调试动态库中的代码
- 如何处理动态库加载失败的问题
- GDB 中动态库相关的全部调试命令

---

## 必备前置知识

在学习本章之前，请确保你已经掌握：

1. **GDB 基础操作**（第1-5章）
2. **C 语言编译过程**：预处理、编译、链接、运行
3. **静态库与动态库的区别**：.a vs .so / .lib vs .dll
4. **Linux 共享库机制**：`dlopen`、`dlsym`、`ldconfig`
5. **基本的 Makefile 或 CMake 用法**

---

## 核心概念

### 动态库的作用

动态库（Shared Library）是一种在程序运行时才被加载和链接的库文件。与静态库相比，动态库有以下优势：

| 特性 | 静态库 | 动态库 |
|------|--------|--------|
| 链接时机 | 编译时 | 运行时 |
| 文件大小 | 较大（包含所有代码） | 较小（只包含共享代码） |
| 内存使用 | 每个进程独立副本 | 多个进程共享同一份 |
| 更新方式 | 需要重新编译 | 替换 .so 文件即可 |
| 部署方式 | 程序自带库 | 需要安装库文件 |

### 动态库命名规范

**Linux (.so)**：
```
lib名称.so.主版本号.次版本号.修订号
例如：libmath.so.1.2.3
符号链接：libmath.so -> libmath.so.1.2.3
```

**Windows (.dll)**：
```
名称.dll
例如：math.dll
```

### 符号导出

动态库需要导出函数和变量符号，才能被其他程序使用：

```c
// 导出的函数（默认所有非 static 函数都会导出）
int add(int a, int b);        // 会导出
static int helper(int x);     // 不会导出

// 使用 attribute 显式控制
__attribute__((visibility("default"))) int visible_func();
__attribute__((visibility("hidden"))) int hidden_func();
```

### 库搜索路径

Linux 系统按以下顺序搜索动态库：

1. `DT_RPATH` 或 `DT_RUNPATH`（编译时指定）
2. `LD_LIBRARY_PATH` 环境变量
3. `/etc/ld.so.cache`（`ldconfig` 生成）
4. `/lib` 和 `/usr/lib`（默认路径）

---

## 常用命令

### 查看加载的动态库

```bash
# 查看当前加载的所有共享库
(gdb) info sharedlibrary

# 输出示例：
# From        To          Syms Read   Shared Object Library
# 0x00007ffff7dd1000  0x00007ffff7df0000  Yes (*)   /lib/x86_64-linux-gnu/libc.so.6
# 0x00007ffff7a04000  0x00007ffff7a2b000  Yes       /lib/x86_64-linux-gnu/libpthread.so.0
```

### 加载动态库符号

```bash
# 加载指定动态库的符号
(gdb) sharedlibrary libmath.so

# 加载所有动态库的符号
(gdb) sharedlibrary

# 从指定路径加载
(gdb) sharedlibrary /path/to/libmath.so
```

### 设置库搜索路径

```bash
# 设置共享库搜索路径（多个路径用冒号分隔）
(gdb) set solib-search-path /path/to/libs:/usr/local/lib

# 查看当前搜索路径
(gdb) show solib-search-path
```

### 设置系统根目录

```bash
# 设置 sysroot（用于交叉调试或查找系统库）
(gdb) set sysroot /path/to/sysroot

# 设置独立的 solib search prefix
(gdb) set solib-search-prefix /path/to/prefix
```

### 设置环境变量

```bash
# 设置 LD_LIBRARY_PATH（在 GDB 内设置）
(gdb) set environment LD_LIBRARY_PATH=/path/to/libs

# 查看当前环境变量
(gdb) show environment

# 删除环境变量
(gdb) unset environment LD_LIBRARY_PATH
```

### 查看动态库信息

```bash
# 查看动态库的加载地址
(gdb) info sharedlibrary

# 查看特定地址属于哪个动态库
(gdb) info symbol 0x7ffff7dd1000

# 查看动态库中的符号
(gdb) info functions libmath.so
```

### 动态加载调试

```bash
# 调试使用 dlopen 的程序
(gdb) break dlopen
(gdb) run
(gdb) print filename  # 查看打开的库名
(gdb) finish          # dlopen 返回后
(gdb) info sharedlibrary  # 查看新加载的库
```

---

## 命令解释

| 命令 | 作用 | 常用场景 |
|------|------|----------|
| `info sharedlibrary` | 列出已加载的所有动态库 | 确认动态库是否正确加载 |
| `sharedlibrary 库名` | 手动加载动态库符号 | 动态库未自动加载时 |
| `set solib-search-path` | 设置库搜索路径 | 程序找不到动态库时 |
| `set sysroot` | 设置系统根目录 | 交叉调试、系统库缺失时 |
| `set environment LD_LIBRARY_PATH` | 设置运行时库搜索路径 | 动态库不在标准路径时 |
| `info symbol 地址` | 查看地址对应的符号 | 分析崩溃地址属于哪个库 |
| `info functions 库名` | 查看库中的函数列表 | 确认库中有哪些可用函数 |
| `show solib-search-path` | 显示当前搜索路径 | 确认路径设置是否正确 |

---

## 示例代码

### 示例1：创建和使用动态库

```c
// file: mathlib.h
#ifndef MATHLIB_H
#define MATHLIB_H

int add(int a, int b);
int subtract(int a, int b);
int multiply(int a, int b);
double divide(double a, double b);

#endif
```

```c
// file: mathlib.c
#include "mathlib.h"

int add(int a, int b) {
    int result = a + b;
    return result;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    int result = 0;
    for (int i = 0; i < b; i++) {
        result += a;
    }
    return result;
}

double divide(double a, double b) {
    if (b == 0.0) {
        return 0.0;  // 简化的错误处理
    }
    return a / b;
}
```

```c
// file: main.c
#include <stdio.h>
#include <dlfcn.h>
#include "mathlib.h"

int main() {
    // 静态链接方式使用动态库
    printf("=== 静态链接方式 ===\n");
    printf("add(10, 20) = %d\n", add(10, 20));
    printf("subtract(50, 30) = %d\n", subtract(50, 30));
    printf("multiply(6, 7) = %d\n", multiply(6, 7));
    printf("divide(100.0, 3.0) = %.2f\n", divide(100.0, 3.0));

    // 动态加载方式使用动态库
    printf("\n=== 动态加载方式 ===\n");
    void* handle = dlopen("libmath.so", RTLD_LAZY);
    if (!handle) {
        fprintf(stderr, "dlopen 失败: %s\n", dlerror());
        return 1;
    }

    // 获取函数指针
    typedef int (*AddFunc)(int, int);
    AddFunc dynamic_add = (AddFunc)dlsym(handle, "add");
    if (!dynamic_add) {
        fprintf(stderr, "dlsym 失败: %s\n", dlerror());
        dlclose(handle);
        return 1;
    }

    printf("dynamic_add(10, 20) = %d\n", dynamic_add(10, 20));

    // 错误处理：尝试加载不存在的函数
    typedef int (*NonExistentFunc)();
    NonExistentFunc missing = (NonExistentFunc)dlsym(handle, "nonexistent_function");
    if (!missing) {
        printf("预期的错误: %s\n", dlerror());
    }

    dlclose(handle);
    return 0;
}
```

### 示例2：动态库版本管理

```c
// file: versioned_lib_v1.c
#include <stdio.h>

void print_version() {
    printf("版本 1.0\n");
}

int compute(int x) {
    return x * 2;
}
```

```c
// file: versioned_lib_v2.c
#include <stdio.h>

void print_version() {
    printf("版本 2.0\n");
}

int compute(int x) {
    return x * 3;  // 行为改变
}
```

---

## 实际调试步骤

### 调试使用动态库的程序

#### 步骤1：编译动态库和主程序

```bash
# 编译动态库
gcc -g -shared -fPIC -o libmath.so mathlib.c

# 编译主程序
gcc -g -o main main.c -L. -lmath

# 设置库搜索路径
export LD_LIBRARY_PATH=.:$LD_LIBRARY_PATH
```

#### 步骤2：启动 GDB 调试

```bash
gdb ./main
```

#### 步骤3：查看动态库加载情况

```gdb
(gdb) break main
(gdb) run

# 查看已加载的动态库
(gdb) info sharedlibrary
  From        To          Syms Read   Shared Object Library
  0x00007ffff7dd1000  0x00007ffff7df0000  Yes (*)   /lib/x86_64-linux-gnu/libc.so.6
  0x00007ffff7a04000  0x00007ffff7a2b000  Yes       /lib/x86_64-linux-gnu/libpthread.so.0
  0x00007ffff7fd2000  0x00007ffff7fd3000  Yes (*)   /lib/x86_64-linux-gnu/libdl.so.2
```

注意：`libmath.so` 可能还没有显示，因为它在 `main` 函数中被直接调用，程序启动时就已经加载了。

#### 步骤4：在动态库函数中设置断点

```gdb
# 直接在动态库函数上设置断点
(gdb) break add
(gdb) continue

# 到达 libmath.so 中的 add 函数
(gdb) backtrace
#0  add (a=10, b=20) at mathlib.c:4
#1  0x00005555555551a5 in main () at main.c:10
```

#### 步骤5：处理找不到动态库的情况

如果 GDB 报告找不到动态库：

```gdb
(gdb) set solib-search-path /path/to/libs
(gdb) sharedlibrary
(gdb) info sharedlibrary  # 确认库已加载
```

### 调试动态加载 (dlopen) 的程序

#### 步骤1：在 dlopen 处设置断点

```gdb
(gdb) break dlopen
(gdb) run

# 到达 dlopen
(gdb) print filename
$1 = 0x555555558010 "libmath.so"
(gdb) print mode
$2 = 258  # RTLD_LAZY

# 继续执行 dlopen
(gdb) finish
Run till exit from #0  __dlopen (...) at dl-open.c:101
0x0000555555555200 in main () at main.c:25
$3 = 0x5555557672a0

# 查看新加载的库
(gdb) info sharedlibrary
```

#### 步骤2：调试 dlsym 获取的函数

```gdb
(gdb) break main.c:30  # 在调用 dynamic_add 之前
(gdb) continue
(gdb) print dynamic_add
$4 = (AddFunc) 0x7ffff7fc1234  # 函数指针
(gdb) break *0x7ffff7fc1234    # 在函数指针处设置断点
(gdb) continue
# 进入动态加载的函数内部
```

---

## 常见错误

### 1. 找不到动态库符号

**问题**：`info sharedlibrary` 显示动态库已加载，但无法设置断点。

**原因**：动态库没有调试符号，或动态库版本不匹配。

**解决**：
```bash
# 确保编译动态库时包含调试信息
gcc -g -shared -fPIC -o libmath.so mathlib.c

# 手动加载符号
(gdb) sharedlibrary libmath.so

# 查看库中的函数
(gdb) info functions libmath.so
```

### 2. 版本不匹配

**问题**：动态库版本与编译时的版本不一致。

**症状**：函数签名不匹配、段错误、数据结构大小不对。

**解决**：
```bash
# 检查动态库版本
ldd ./program
readelf -d ./program | grep NEEDED

# 确保运行时加载的是正确的版本
(gdb) set environment LD_LIBRARY_PATH=/correct/path
```

### 3. 动态库未加载

**问题**：程序启动后动态库没有被加载。

**原因**：程序使用延迟加载（`dlopen`），或库搜索路径不正确。

**解决**：
```bash
# 设置库搜索路径
(gdb) set solib-search-path /path/to/libs

# 在 dlopen 处设置断点
(gdb) break dlopen
(gdb) run
(gdb) finish  # dlopen 返回后
(gdb) info sharedlibrary  # 确认库已加载
```

### 4. 符号冲突

**问题**：多个动态库中有同名符号，导致链接错误或运行时错误。

**解决**：
```bash
# 查看符号绑定
readelf -s libmath.so | grep add

# 使用版本脚本控制符号导出
# 或者使用 RTLD_LOCAL 标志调用 dlopen
```

### 5. Windows DLL 问题

**问题**：Windows 下 DLL 缺少导出符号。

**解决**：
```c
// 使用 __declspec(dllexport) 导出符号
__declspec(dllexport) int add(int a, int b);

// 或使用 .def 文件
// math.def
// EXPORTS
//     add
//     subtract
```

---

## 本章练习

### 练习1：动态库调试基础

创建一个动态库 `libutils.so`，包含以下函数：
- `int factorial(int n)`：计算阶乘
- `void print_array(int* arr, int size)`：打印数组

编写主程序调用这些函数。使用 GDB 调试：
1. 使用 `info sharedlibrary` 确认库已加载
2. 在动态库函数中设置断点
3. 单步进入动态库函数内部
4. 查看动态库中的变量值

### 练习2：dlopen 动态加载调试

修改练习1的主程序，使用 `dlopen` 和 `dlsym` 动态加载 `libutils.so`。使用 GDB 调试：
1. 在 `dlopen` 和 `dlsym` 处设置断点
2. 查看加载的库和获取的函数指针
3. 在动态获取的函数处设置断点
4. 调试函数执行过程

### 练习3：调试动态库加载失败

编写一个程序，尝试加载一个不存在的动态库 `libmissing.so`。使用 GDB 调试：
1. 在 `dlopen` 处设置断点
2. 查看 `dlerror()` 返回的错误信息
3. 设置正确的库搜索路径后重新运行
4. 使用 `set solib-search-path` 解决问题

---

## 小结

本章介绍了动态库调试的核心方法和工具。关键要点：

1. **库加载查看**：`info sharedlibrary` 确认动态库是否正确加载
2. **符号加载**：`sharedlibrary 库名` 手动加载动态库符号
3. **搜索路径**：`set solib-search-path` 和 `set environment LD_LIBRARY_PATH` 解决找不到库的问题
4. **断点设置**：可以直接在动态库函数名上设置断点，GDB 会自动找到对应地址
5. **dlopen 调试**：在 `dlopen` 和 `dlsym` 处设置断点，跟踪动态加载过程

动态库调试的关键在于理解库的加载机制和符号解析过程。掌握这些知识后，可以高效地调试涉及动态库的各种问题。
