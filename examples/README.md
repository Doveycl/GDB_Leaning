# GDB 调试示例项目

本目录包含 7 个示例项目，用于学习和练习 GDB 调试技巧。每个示例都包含一个或多个故意留下的 bug，帮助你在实践中掌握调试方法。

## 示例项目列表

| 序号 | 项目名称 | 语言 | 调试主题 | 说明 |
|------|----------|------|----------|------|
| 01 | basic-debug | C | 基础调试 | 算术运算中的逻辑 bug，学习断点和变量查看 |
| 02 | segfault-debug | C | 段错误调试 | 空指针解引用导致的段错误 |
| 03 | memory-bug | C | 内存错误调试 | 内存泄漏、数组越界、野指针 |
| 04 | cpp-class-debug | C++ | C++ 类调试 | 多态、虚函数表、类继承结构 |
| 05 | multithread-debug | C++ | 多线程调试 | 线程间同步、锁、死锁 |
| 06 | cmake-project-debug | C | 多文件项目调试 | CMake 构建的多文件项目 |
| 07 | core-dump-debug | C | Core Dump 分析 | 生成和分析 core dump 文件 |

## 环境要求

- **操作系统**: Linux / macOS / Windows (WSL2 或 MinGW)
- **编译器**: GCC 或 Clang (C), G++ 或 Clang++ (C++)
- **构建工具**: CMake 3.10+
- **调试器**: GDB (GNU Debugger)
- **操作系统支持**:
  - Linux: 原生支持所有功能
  - macOS: GDB 需要代码签名，或使用 LLDB 作为替代
  - Windows: 使用 MinGW + GDB，或在 WSL2 中操作

### 安装依赖

```bash
# Ubuntu/Debian
sudo apt update
sudo apt install gcc g++ gdb cmake

# CentOS/RHEL
sudo yum install gcc gcc-c++ gdb cmake

# macOS (使用 Homebrew)
brew install gcc gdb cmake

# Windows (MinGW)
# 安装 MinGW-w64，确保 gcc, g++, gdb 在 PATH 中
```

## 如何使用示例项目

### 1. 进入示例目录

```bash
cd examples/01-basic-debug
```

### 2. 使用 CMake 编译（推荐）

```bash
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
```

### 3. 或使用 gcc 直接编译

```bash
# C 项目
gcc -g -o main main.c

# C++ 项目
g++ -g -o main main.cpp -std=c++11 -lpthread
```

### 4. 运行程序

```bash
./main
```

### 5. 使用 GDB 调试

```bash
gdb ./main
```

## 编译和调试方法

### 编译选项说明

| 选项 | 说明 |
|------|------|
| `-g` | 生成调试信息（必须） |
| `-O0` | 关闭优化（便于调试） |
| `-Wall` | 开启所有警告 |
| `-DCMAKE_BUILD_TYPE=Debug` | CMake Debug 模式 |
| `-fsanitize=address` | 启用 AddressSanitizer（检测内存错误） |
| `-fsanitize=undefined` | 启用 UndefinedBehaviorSanitizer |

### GDB 常用命令速查

```bash
# 启动 GDB
gdb ./program

# 基本操作
(gdb) run                    # 运行程序
(gdb) run arg1 arg2          # 带参数运行
(gdb) quit                   # 退出 GDB

# 断点操作
(gdb) break main             # 在 main 函数设置断点
(gdb) break 15               # 在第 15 行设置断点
(gdb) break func_name        # 在指定函数设置断点
(gdb) info breakpoints       # 列出所有断点
(gdb) delete 1               # 删除断点 1
(gdb) enable 1               # 启用断点 1
(gdb) disable 1              # 禁用断点 1

# 执行控制
(gdb) step                   # 单步执行（进入函数）
(gdb) next                   # 单步执行（跳过函数）
(gdb) finish                 # 执行到当前函数返回
(gdb) continue               # 继续执行
(gdb) next 5                 # 执行 5 步

# 变量查看
(gdb) print variable         # 打印变量值
(gdb) print *ptr             # 打印指针指向的值
(gdb) print arr[0]           # 打印数组元素
(gdb) p/x variable           # 以十六进制打印
(gdb) p/t variable           # 以二进制打印
(gdb) p sizeof(variable)     # 查看大小

# 调用栈
(gdb) backtrace              # 显示调用栈
(gdb) bt full                # 显示完整调用栈（含局部变量）
(gdb) frame 2                # 切换到栈帧 2
(gdb) info locals            # 显示当前栈帧的局部变量

# 内存查看
(gdb) x/10x address          # 查看内存地址起始的 10 个十六进制值
(gdb) x/s address            # 以字符串形式查看内存

# 多线程
(gdb) info threads           # 列出所有线程
(gdb) thread 3               # 切换到线程 3
(gdb) thread apply all bt    # 显示所有线程的调用栈

# 信号处理
(gdb) info signals           # 查看信号处理
(gdb) handle SIGSEGV stop    # 捕获 SIGSEGV 信号

# Core Dump
(gdb) core-file core.xxx     # 加载 core dump 文件
(gdb) info registers         # 查看寄存器状态
```

## 调试技巧

### 1. 快速定位问题

```bash
# 程序崩溃时立即查看调用栈
(gdb) run
# 程序崩溃后
(gdb) backtrace
(gdb) bt full
```

### 2. 设置条件断点

```bash
(gdb) break main.c:15 if i == 100
```

### 3. 观察点（Watchpoint）

```bash
(gdb) watch variable         # 当变量值改变时中断
(gdb) rwatch variable        # 当变量被读取时中断
(gdb) awatch variable        # 当变量被读写时中断
```

### 4. 修复后验证

```bash
# 在 GDB 中直接修改变量值
(gdb) set variable = 5

# 修改后继续执行验证修复效果
(gdb) continue
```

### 5. 使用 AddressSanitizer

```bash
gcc -g -fsanitize=address -o main main.c
./main
# 程序会自动检测内存错误并输出详细报告
```

## 注意事项

1. **始终使用 `-g` 编译**：没有调试信息的程序无法使用 GDB 有效调试
2. **关闭优化或使用 `-Og`**：优化会改变代码执行顺序，增加调试难度
3. **Core Dump 需要开启**：`ulimit -c unlimited`
4. **调试多线程程序**：使用 `thread apply all bt` 查看所有线程状态
5. **Windows 用户**：建议使用 WSL2 以获得完整的 GDB 体验
