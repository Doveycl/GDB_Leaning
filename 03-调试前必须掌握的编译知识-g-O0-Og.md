# 调试前必须掌握的编译知识（-g、-O0、-Og）

---

## 本章目标

- 理解 Debug 版本和 Release 版本的区别
- 掌握 `-g` 选项的作用
- 理解不同优化级别的含义（-O0、-Og、-O1、-O2、-O3）
- 了解为什么有时候 GDB 看不到变量

---

## 必备前置知识

- 基本的 C/C++ 编程知识
- 了解基本的 GCC 编译命令

---

## 核心概念

### Debug 版本和 Release 版本的区别

| 特性 | Debug 版本 | Release 版本 |
|------|-----------|--------------|
| 调试符号 | 包含 | 不包含 |
| 优化级别 | 无优化或低优化 | 高优化 |
| 运行速度 | 较慢 | 快 |
| 文件大小 | 较大 | 较小 |
| 用途 | 调试开发 | 生产发布 |

### -g 选项：生成调试符号

`-g` 选项告诉编译器在生成的可执行文件中包含调试符号信息。

**调试符号包含的信息**：
- 源代码行号与机器指令的对应关系
- 变量名、类型、作用域
- 函数名和参数信息
- 数据结构的布局信息

**示例**：
```bash
# 带调试符号编译
gcc -g -o program program.c

# 不带调试符号编译
gcc -o program program.c
```

### 优化级别详解

| 选项 | 优化级别 | 说明 |
|------|---------|------|
| `-O0` | 无优化 | 完全不做优化，最便于调试 |
| `-Og` | 调试优化 | 在不影响调试体验的前提下进行少量优化 |
| `-O1` | 基础优化 | 进行一些不影响调试的优化 |
| `-O2` | 较高优化 | 更多优化，可能影响调试 |
| `-O3` | 最高优化 | 最激进的优化，调试困难 |

### 为什么推荐调试时使用 `-O0`

```bash
# 调试编译推荐
gcc -g -O0 -o program program.c
```

**原因**：
1. 代码顺序与机器指令完全对应
2. 所有变量都能被 GDB 访问
3. 断点能精确设置到源代码行
4. 单步执行时行为可预测

### 符号表是什么

符号表是存储程序中所有符号信息的数据结构：

```
┌─────────────────────────────────────────────┐
│              符号表内容                       │
├─────────────────────────────────────────────┤
│ 函数符号：main, printf, malloc, ...          │
│ 全局变量：g_counter, ...                     │
│ 局部变量：i, sum, ptr, ...                   │
│ 类型信息：struct, enum, typedef, ...         │
│ 源文件信息：文件名、行号对应关系               │
└─────────────────────────────────────────────┘
```

### DWARF 格式简介

DWARF 是一种调试信息格式标准，GDB 主要支持这种格式。

**DWARF 信息包含**：
- 调试信息段（.debug_info）
- 行号信息（.debug_line）
- 调用栈信息（.debug_frame）
- 变量位置信息（.debug_loc）

**查看 DWARF 信息**：
```bash
# 查看 ELF 文件的段信息
readelf -S program | grep debug
```

---

## 常用命令

```bash
# 调试编译（推荐）
gcc -g -O0 -o program program.c

# Release 编译
gcc -O2 -o program program.c

# 查看文件信息
file program

# 查看符号表
nm program | grep main

# 查看段信息
readelf -S program

# 查看调试信息段
readelf -S program | grep debug
```

---

## 命令解释

| 命令 | 说明 |
|------|------|
| `gcc -g -O0 -o program program.c` | 生成带调试符号、无优化的可执行文件 |
| `gcc -O2 -o program program.c` | 生成不带调试符号、高优化的可执行文件 |
| `file program` | 显示文件类型和是否包含调试符号 |
| `nm program` | 列出目标文件中的符号 |
| `readelf -S program` | 显示 ELF 文件的段表头 |

---

## 示例代码

### 对比不同编译选项的效果

创建文件 `test_compile.c`：

```c
#include <stdio.h>

int global_var = 10;

int add(int a, int b) {
    return a + b;
}

int main() {
    int x = 5;
    int y = 3;
    int result;

    result = add(x, y);
    printf("Result = %d\n", result);

    // 循环用于后续优化对比
    for (int i = 0; i < 10; i++) {
        result += i;
    }

    printf("Final result = %d\n", result);
    return 0;
}
```

---

## 实际调试步骤

### 步骤 1：使用 -O0 编译（调试版本）

```bash
# 编译
gcc -g -O0 -o test_debug test_compile.c

# 查看文件信息
file test_debug
```

**输出**：
```
test_debug: ELF 64-bit LSB executable, x86-64, ...
    with debug_info, not stripped
```

注意：`with debug_info, not stripped` 表示包含调试信息。

### 步骤 2：使用 -O2 编译（Release 版本）

```bash
# 编译
gcc -O2 -o test_release test_compile.c

# 查看文件信息
file test_release
```

**输出**：
```
test_release: ELF 64-bit LSB executable, x86-64, ...
    stripped
```

注意：`stripped` 表示没有调试符号。

### 步骤 3：GDB 调试对比

```bash
# 调试 -O0 版本
gdb ./test_debug
```

```
(gdb) break main
Breakpoint 1 at 0x1149: file test_compile.c, line 12.

(gdb) run
...
Breakpoint 1, main () at test_compile.c:12
12          int x = 5;

(gdb) print x
$1 = 0     # 变量已声明但未赋值

(gdb) step
13          int y = 3;

(gdb) print x
$2 = 5     # 可以正确访问变量
```

```bash
# 尝试调试 -O2 版本
gdb ./test_release
```

```
(gdb) break main
No symbol table is available.  Do you need gdb symbols in "test_release"?

(gdb) list
No symbol table is available.
```

### 步骤 4：查看符号表差异

```bash
# -O0 版本的符号表
nm test_debug | grep add
0000000000001129 T add

# -O2 版本的符号表
nm test_release | grep add
(no output - 符号可能被内联或优化掉)
```

---

## 常见错误

### 错误 1：用 -O2 编译后调试困难

**现象**：
- GDB 无法设置断点
- 单步执行时跳过某些行
- 变量无法查看

**原因**：优化器重排或删除了代码

**解决方案**：
```bash
# 重新用 -O0 编译
gcc -g -O0 -o program program.c
```

### 错误 2：GDB 看不到变量 "optimized out"

**现象**：
```
(gdb) print variable
$1 = <optimized out>
```

**原因**：编译器认为该变量可以被优化掉

**解决方案**：
- 使用 `-O0` 重新编译
- 确保变量在代码中有实际使用

### 错误 3：Release 版本无法调试

**现象**：
```
No symbol table is available.
```

**解决方案**：
- 开发调试版本时始终使用 `-g -O0`
- 生产环境使用 `-O2` 不带 `-g`
- 如果必须调试 Release 版本，考虑使用 `-g -Og`

### 错误 4：混淆 Debug 和 Release 版本

**建议做法**：
```bash
# 项目根目录创建 Makefile
# Debug 版本
debug:
    gcc -g -O0 -o app_debug main.c

# Release 版本
release:
    gcc -O2 -DNDEBUG -o app_release main.c
```

---

## 本章练习

### 练习 1：编译选项对比
分别使用 `-O0`、`-Og`、`-O2` 编译同一个程序，然后用 GDB 尝试调试，观察差异。

### 练习 2：查看符号表
使用以下命令查看程序的符号信息：
```bash
# 查看所有符号
nm program | less

# 只看 main 函数
nm program | grep main

# 查看段信息
readelf -S program | grep debug
```

### 练习 3：理解 DWARF 信息
尝试使用 `objdump` 或 `readelf` 查看程序中的调试信息，并解释看到的内容。

---

## 小结

本章介绍了调试前必须掌握的编译知识：
- `-g` 选项生成调试符号，是调试的基础
- `-O0` 无优化，最便于调试，是开发时的推荐选项
- `-Og` 在优化和调试之间取得平衡
- `-O2` 及以上优化级别会严重影响调试
- 符号表是 GDB 能够调试程序的关键

**下一步**：阅读第 04 章，学习 GDB 的基础启动与退出。
