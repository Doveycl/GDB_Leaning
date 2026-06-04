# 第19章 GDB 与 CMake 项目调试

## 本章目标

通过本章学习，你将掌握：
- CMake 构建系统的基本概念和配置方法
- 如何在 CMake 项目中启用调试符号
- Debug 和 Release 构建类型的区别
- GDB 与 CMake 项目的完整调试流程

---

## 必备前置知识

在学习本章之前，请确保你已经掌握：

1. **GDB 基础操作**（第1-5章）
2. **C/C++ 编译过程**：预处理、编译、链接
3. **Makefile 基础知识**：目标、依赖、规则
4. **基本的 CMake 语法**：`cmake_minimum_required`、`add_executable`、`target_link_libraries`

---

## 核心概念

### CMake 构建系统

CMake 是一个跨平台的构建系统生成器，可以生成多种构建工具的配置文件（如 Makefile、Ninja、Visual Studio 项目等）。

**CMake 工作流程：**

```
CMakeLists.txt（源文件）
    ↓
cmake（配置阶段）
    ↓
构建文件（Makefile、Ninja 等）
    ↓
make / ninja（构建阶段）
    ↓
可执行文件 / 库
```

### Debug vs Release 构建类型

| 特性 | Debug | Release |
|------|-------|---------|
| 调试符号 | 包含 (`-g`) | 不包含 |
| 优化级别 | `-O0`（无优化） | `-O2` 或 `-O3` |
| 宏定义 | `NDEBUG` 未定义 | `NDEBUG` 已定义 |
| 运行速度 | 较慢 | 较快 |
| 文件大小 | 较大 | 较小 |
| 用途 | 调试和开发 | 生产部署 |

### CMAKE_BUILD_TYPE 的作用

`CMAKE_BUILD_TYPE` 变量控制构建类型，直接影响编译器选项：

```bash
# 设置构建类型
cmake -DCMAKE_BUILD_TYPE=Debug ..

# 可用的构建类型
# Debug       - 调试版本
# Release     - 发布版本
# RelWithDebInfo - 带调试信息的发布版本
# MinSizeRel  - 最小体积的发布版本
```

### 编译选项设置

CMake 通过变量控制不同构建类型的编译选项：

```cmake
# C 编译选项
set(CMAKE_C_FLAGS_DEBUG "-g -O0 -Wall")
set(CMAKE_C_FLAGS_RELEASE "-O2 -DNDEBUG")

# C++ 编译选项
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra")
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")

# 链接器选项
set(CMAKE_EXE_LINKER_FLAGS_DEBUG "")
set(CMAKE_EXE_LINKER_FLAGS_RELEASE "")
```

### 调试符号与优化

在 Debug 模式下，编译器会生成完整的调试信息。但在优化模式下，代码可能会被重排或内联，导致调试困难：

| 优化级别 | 调试体验 | 建议 |
|----------|----------|------|
| `-O0` | 最佳，源码和汇编一一对应 | 调试时使用 |
| `-O1` | 较好，大部分代码可追踪 | 一般调试 |
| `-O2` | 较差，部分代码被优化 | 仅调试关键部分 |
| `-O3` | 很差，大量内联和重排 | 不建议调试 |

---

## 常用命令

### CMake 配置命令

```bash
# 创建构建目录
mkdir build && cd build

# 配置项目（Debug 模式）
cmake -DCMAKE_BUILD_TYPE=Debug ..

# 配置项目（Release 模式）
cmake -DCMAKE_BUILD_TYPE=Release ..

# 指定编译器
cmake -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ ..

# 指定构建目录
cmake -B build -S .
```

### CMake 构建命令

```bash
# 构建项目
cmake --build .

# 指定构建类型
cmake --build . --config Debug

# 并行构建
cmake --build . -j$(nproc)

# 清理并重新构建
cmake --build . --clean-first
```

### 使用 GDB 调试

```bash
# 启动 GDB
gdb ./program

# 或者在构建后直接调试
cmake --build . -DCMAKE_BUILD_TYPE=Debug
gdb ./program
```

### 查看编译选项

```bash
# 查看当前构建的编译命令
cmake --build . --verbose

# 查看生成的 Makefile
cat Makefile | grep CXX_FLAGS
```

---

## 命令解释

| 命令 | 作用 | 常用场景 |
|------|------|----------|
| `cmake -DCMAKE_BUILD_TYPE=Debug ..` | 配置 Debug 构建 | 开始调试前的配置 |
| `cmake --build .` | 构建项目 | 编译项目 |
| `cmake --build . --config Debug` | 指定 Debug 构建 | 多配置生成器（如 Visual Studio） |
| `gdb ./program` | 启动 GDB 调试 | 调试构建好的程序 |
| `set(CMAKE_C_FLAGS_DEBUG ...)` | 设置 Debug 编译选项 | 自定义 Debug 编译参数 |
| `cmake --build . --verbose` | 显示详细构建过程 | 检查编译选项是否正确 |

---

## 示例代码

### 示例1：多文件 CMake 项目

**项目结构：**
```
project/
├── CMakeLists.txt
├── src/
│   ├── main.c
│   ├── math_utils.c
│   └── math_utils.h
├── include/
│   └── utils.h
└── lib/
    └── string_utils.c
```

**CMakeLists.txt：**

```cmake
cmake_minimum_required(VERSION 3.10)
project(DebugDemo VERSION 1.0 LANGUAGES C CXX)

# 设置构建类型默认值
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# 打印当前构建类型
message(STATUS "构建类型: ${CMAKE_BUILD_TYPE}")

# 设置 C 标准
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 设置编译选项（根据构建类型）
set(CMAKE_C_FLAGS_DEBUG "-g -O0 -Wall -Wextra -DDEBUG")
set(CMAKE_C_FLAGS_RELEASE "-O2 -DNDEBUG")

set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra -DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")

# 包含目录
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/src)

# 源文件
set(SOURCES
    src/main.c
    src/math_utils.c
    lib/string_utils.c
)

# 创建可执行文件
add_executable(debug_demo ${SOURCES})

# 链接库（如果需要）
# target_link_libraries(debug_demo m pthread)
```

**src/math_utils.h：**

```c
#ifndef MATH_UTILS_H
#define MATH_UTILS_H

int factorial(int n);
int fibonacci(int n);
double power(double base, int exp);
void swap(int* a, int* b);

#endif
```

**src/math_utils.c：**

```c
#include "math_utils.h"

int factorial(int n) {
    if (n < 0) {
        return -1;  // 错误：负数没有阶乘
    }
    if (n == 0 || n == 1) {
        return 1;
    }
    int result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

int fibonacci(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;

    int a = 0, b = 1;
    for (int i = 2; i <= n; i++) {
        int temp = a + b;
        a = b;
        b = temp;
    }
    return b;
}

double power(double base, int exp) {
    double result = 1.0;
    int negative = exp < 0;
    if (negative) exp = -exp;

    for (int i = 0; i < exp; i++) {
        result *= base;
    }

    return negative ? 1.0 / result : result;
}

void swap(int* a, int* b) {
    if (a == NULL || b == NULL) {
        return;
    }
    int temp = *a;
    *a = *b;
    *b = temp;
}
```

**lib/string_utils.c：**

```c
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void to_upper(char* str) {
    if (str == NULL) return;
    while (*str) {
        *str = toupper((unsigned char)*str);
        str++;
    }
}

void to_lower(char* str) {
    if (str == NULL) return;
    while (*str) {
        *str = tolower((unsigned char)*str);
        str++;
    }
}

void reverse_string(char* str) {
    if (str == NULL) return;
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}
```

**include/utils.h：**

```c
#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>

// 调试宏
#ifdef DEBUG
    #define DBG_LOG(fmt, ...) fprintf(stderr, "[DEBUG] %s:%d: " fmt "\n", \
        __FILE__, __LINE__, ##__VA_ARGS__)
#else
    #define DBG_LOG(fmt, ...) ((void)0)
#endif

// 错误检查宏
#define CHECK_NULL(ptr, msg) \
    do { \
        if ((ptr) == NULL) { \
            fprintf(stderr, "错误: %s (文件: %s, 行: %d)\n", \
                msg, __FILE__, __LINE__); \
            exit(EXIT_FAILURE); \
        } \
    } while(0)

#endif
```

**src/main.c：**

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "math_utils.h"
#include "utils.h"

void test_math_functions() {
    DBG_LOG("开始测试数学函数");

    printf("=== 数学函数测试 ===\n");
    printf("5! = %d\n", factorial(5));
    printf("fibonacci(10) = %d\n", fibonacci(10));
    printf("2^10 = %.0f\n", power(2, 10));

    // 测试边界情况
    printf("\n=== 边界测试 ===\n");
    printf("0! = %d\n", factorial(0));
    printf("(-1)! = %d\n", factorial(-1));
    printf("fibonacci(0) = %d\n", fibonacci(0));

    DBG_LOG("数学函数测试完成");
}

void test_string_functions() {
    DBG_LOG("开始测试字符串函数");

    printf("\n=== 字符串函数测试 ===\n");

    char str1[] = "Hello, World!";
    char str2[] = "CMAKE DEBUG DEMO";

    to_upper(str1);
    printf("大写: %s\n", str1);

    to_lower(str2);
    printf("小写: %s\n", str2);

    char str3[] = "ABCDE";
    reverse_string(str3);
    printf("反转: %s\n", str3);

    DBG_LOG("字符串函数测试完成");
}

int main(int argc, char* argv[]) {
    printf("项目版本: %d.%d.%d\n", 1, 0, 0);
    printf("构建类型: ");
#ifdef DEBUG
    printf("Debug\n");
#else
    printf("Release\n");
#endif

    test_math_functions();
    test_string_functions();

    printf("\n所有测试完成\n");
    return 0;
}
```

---

## 实际调试步骤

### 步骤1：创建项目结构

```bash
mkdir -p cmake_debug_demo/{src,include,lib,build}
cd cmake_debug_demo
```

创建上述所有源文件。

### 步骤2：配置和构建 Debug 版本

```bash
# 进入构建目录
cd build

# 配置项目（Debug 模式）
cmake -DCMAKE_BUILD_TYPE=Debug ..

# 构建项目
cmake --build .

# 验证调试符号
file debug_demo
# 输出应该包含 "not stripped"
```

### 步骤3：使用 GDB 调试

```bash
gdb ./debug_demo
```

```gdb
(gdb) break main
(gdb) run

# 单步执行
(gdb) next
(gdb) next

# 进入函数内部
(gdb) step

# 查看变量
(gdb) print str1
(gdb) print result

# 查看反汇编（确认没有优化）
(gdb) disassemble /m main
```

### 步骤4：对比 Debug 和 Release 版本

```bash
# 构建 Release 版本
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . --clean-first

# 使用 GDB 尝试调试
gdb ./debug_demo

(gdb) break main
(gdb) run
(gdb) next
# 注意：Release 版本可能无法正常单步执行
# 某些变量可能被优化掉
```

### 步骤5：使用 CMake 的调试宏

```gdb
# 在 Debug 模式下，DEBUG 宏被定义
# DBG_LOG 宏会输出调试信息

(gdb) break main.c:35
(gdb) run
# 可以看到 DBG_LOG 的输出
```

### 步骤6：处理优化代码

如果需要调试优化后的代码：

```bash
# 使用 RelWithDebInfo 构建类型
cmake -DCMAKE_BUILD_TYPE=RelWithDebInfo ..
cmake --build .

# 或者在 CMakeLists.txt 中自定义选项
set(CMAKE_C_FLAGS_RELWITHDEBINFO "-O2 -g -DNDEBUG")
```

---

## 常见错误

### 1. Release 模式无法调试

**问题**：在 Release 模式下编译的程序无法正常调试。

**症状**：
- 断点不触发
- 变量显示 `<optimized out>`
- 无法单步执行

**解决**：
```bash
# 使用 Debug 模式重新构建
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build . --clean-first

# 或者使用 RelWithDebInfo（带调试信息的发布版本）
cmake -DCMAKE_BUILD_TYPE=RelWithDebInfo ..
cmake --build . --clean-first
```

### 2. 源码路径找不到

**问题**：GDB 显示 "No symbol table" 或找不到源文件。

**原因**：编译时没有包含调试信息。

**解决**：
```cmake
# 在 CMakeLists.txt 中确保包含 -g 选项
set(CMAKE_C_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")

# 或者使用 CMake 的标准选项
set(CMAKE_C_STANDARD 11)
```

### 3. 构建类型未生效

**问题**：设置了 `CMAKE_BUILD_TYPE`，但编译选项没有变化。

**原因**：CMake 缓存问题。

**解决**：
```bash
# 清除 CMake 缓存
rm -rf build/*
cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .

# 或者使用 --clean-first
cmake --build . --clean-first
```

### 4. 多配置生成器问题

**问题**：使用 Visual Studio 或 Xcode 等多配置生成器时，构建类型不生效。

**解决**：
```bash
# 使用 --config 参数指定构建类型
cmake --build . --config Debug

# 或者在 IDE 中选择构建配置
```

### 5. 调试符号太大

**问题**：Debug 版本的程序文件很大。

**解决**：
```cmake
# 使用 RelWithDebInfo 构建类型
set(CMAKE_BUILD_TYPE RelWithDebInfo)

# 或者使用 strip 去除调试符号（调试完成后）
strip --strip-debug program
```

---

## 本章练习

### 练习1：创建 CMake 调试项目

创建一个包含以下结构的 CMake 项目：
```
project/
├── CMakeLists.txt
├── src/
│   ├── main.c
│   └── utils.c
├── include/
│   └── utils.h
└── build/
```

完成以下任务：
1. 编写 `CMakeLists.txt`，配置 Debug 和 Release 两种构建类型
2. 在 Debug 模式下编译，使用 GDB 调试
3. 对比 Debug 和 Release 模式下的文件大小和运行速度
4. 使用 `cmake --build . --verbose` 查看编译选项

### 练习2：调试优化代码

编写一个包含循环和递归的程序。使用不同的优化级别编译：
1. `-O0`：完整调试
2. `-O1`：基本优化
3. `-O2`：标准优化
4. `-O3`：完全优化

在每种优化级别下使用 GDB 调试，记录：
- 断点是否正常触发
- 变量是否可以查看
- 单步执行是否正常
- 哪些代码被优化掉

### 练习3：CMake 调试技巧

编写一个 CMake 项目，实现以下功能：
1. 使用 `message(STATUS ...)` 输出构建配置信息
2. 使用 `option()` 定义调试开关
3. 使用 `configure_file()` 生成配置头文件
4. 在代码中使用条件编译控制调试输出
5. 使用 GDB 调试时，验证调试宏是否生效

---

## 小结

本章介绍了 CMake 项目的调试方法。关键要点：

1. **构建类型**：使用 `CMAKE_BUILD_TYPE=Debug` 启用调试信息
2. **编译选项**：`CMAKE_C_FLAGS_DEBUG` 控制 Debug 模式的编译参数
3. **调试符号**：确保编译时包含 `-g` 选项
4. **优化级别**：Debug 模式使用 `-O0`，避免优化影响调试
5. **构建验证**：使用 `file` 命令确认程序包含调试符号

CMake 是现代 C/C++ 项目的标准构建系统，掌握 CMake 项目的调试方法对于大型项目开发非常重要。
