# GDB 调试从 0 基础到工业级使用精通

一套从零开始、循序渐进的 GDB 调试学习文档，涵盖基础命令、内存调试、多线程调试、Core Dump 分析、远程调试等核心内容，配合可运行的示例代码，帮助你从完全不会到工业级熟练使用。

---

## 这套文档适合谁

- **完全没接触过 GDB 的 C/C++ 初学者** —— 从第一行命令开始教起，无需任何调试经验
- **使用 IDE 调试但想掌握命令行调试的开发者** —— 脱离 IDE 限制，掌握更强大的调试能力
- **需要调试 Linux/嵌入式程序的工程师** —— 在服务器和嵌入式环境中，GDB 是必备工具
- **需要定位线上崩溃问题的后端开发者** —— 通过 Core Dump 分析和远程调试快速定位生产问题
- **准备技术面试的求职者** —— 调试能力是系统编程岗位的核心考察点

---

## 学完能达到什么水平

- 能够独立使用 GDB 调试 C/C++ 程序，熟练使用断点、单步、查看变量等核心命令
- 能够定位段错误（Segmentation Fault）、内存泄漏、野指针等常见内存问题
- 能够分析 Core Dump 崩溃转储，在无调试环境的情况下还原崩溃现场
- 能够在工业项目中高效排查复杂问题，包括多线程死锁、性能瓶颈等
- 掌握远程调试和嵌入式调试基础，适应真实开发场景

---

## 推荐学习路线

建议按照以下顺序学习，每个阶段建立在前一阶段的基础上：

### 第一阶段：入门基础（第 00-04 篇）

> 目标：学会编译调试版本、启动 GDB、使用最基本的调试命令

| 序号 | 文档 | 核心内容 | 难度 |
|:---:|------|---------|:---:|
| 00 | [GDB 学习路线总览](00-GDB学习路线总览.md) | 学习路线规划、各章节概览、学习目标检查清单 | ★☆☆☆☆ |
| 01 | [GDB 是什么以及为什么要学](01-GDB是什么以及为什么要学.md) | GDB 定义、作用、与 IDE 调试器的关系、工业项目必要性 | ★☆☆☆☆ |
| 02 | [GDB 安装与环境配置](02-GDB安装与环境配置-Windows-Linux-WSL.md) | Windows/Linux/WSL 安装方式、环境变量配置 | ★☆☆☆☆ |
| 03 | [调试前必须掌握的编译知识](03-调试前必须掌握的编译知识-g-O0-Og.md) | -g 选项、-O0/-Og/-O2 优化级别、符号表概念 | ★★☆☆☆ |
| 04 | [GDB 基础启动与退出](04-GDB基础启动与退出-run-start-quit.md) | 启动方式、run/start 区别、参数传递、环境变量 | ★★☆☆☆ |

### 第二阶段：核心命令（第 05-08 篇）

> 目标：掌握 GDB 中最常用的调试手段，能独立排查简单 Bug

| 序号 | 文档 | 核心内容 | 难度 |
|:---:|------|---------|:---:|
| 05 | [断点调试](05-断点调试-break-watch-catch.md) | 行号/函数/条件断点、watch 监视点、catch 捕获点 | ★★☆☆☆ |
| 06 | [程序单步执行](06-程序单步执行-next-step-finish-continue.md) | next/step/finish/continue/until 区别与使用场景 | ★★☆☆☆ |
| 07 | [查看变量-内存-寄存器](07-查看变量-内存-寄存器-print-x-info.md) | print/x/info 命令、查看各种数据类型、修改变量值 | ★★★☆☆ |
| 08 | [函数调用栈](08-函数调用栈-backtrace-frame-up-down.md) | backtrace/frame/up/down、崩溃定位、栈帧分析 | ★★★☆☆ |

### 第三阶段：进阶调试（第 09-14 篇）

> 目标：具备调试复杂程序的能力，能处理内存和并发问题

| 序号 | 文档 | 核心内容 | 难度 |
|:---:|------|---------|:---:|
| 09 | [条件断点与命令断点](09-条件断点与命令断点.md) | 条件表达式、commands 自动化、ignore 命令 | ★★★☆☆ |
| 10 | [调试 C 语言程序实战](10-调试C语言程序实战.md) | 计算器/字符串处理/文件操作三个完整案例 | ★★★☆☆ |
| 11 | [调试 C++ 程序实战](11-调试C++程序实战.md) | 对象内存布局、this 指针、虚函数表、STL 容器 | ★★★★☆ |
| 12 | [调试段错误](12-调试段错误-Segmentation-Fault.md) | 空指针/越界/悬空指针/栈溢出四大原因与定位 | ★★★☆☆ |
| 13 | [调试死循环-卡死-CPU 占用过高](13-调试死循环-卡死-CPU占用过高.md) | Ctrl+C 中断、线程分析、死锁检测 | ★★★☆☆ |
| 14 | [调试内存错误](14-调试内存错误-越界-野指针-悬空指针.md) | 越界/野指针/悬空指针/double free/内存泄漏 | ★★★★☆ |

### 第四阶段：高级主题（第 15-22 篇）

> 目标：深入理解 GDB 高级功能，掌握专业调试技术

| 序号 | 文档 | 核心内容 | 难度 |
|:---:|------|---------|:---:|
| 15 | [调试多线程程序](15-调试多线程程序.md) | info threads、thread 切换、scheduler-locking、线程断点 | ★★★★☆ |
| 16 | [调试多进程程序](16-调试多进程程序-fork-exec.md) | follow-fork-mode、进程切换、exec 跟随 | ★★★★☆ |
| 17 | [调试动态库](17-调试动态库-so-dll.md) | sharedlibrary、solib-search-path、符号加载 | ★★★★☆ |
| 18 | [调试 Core Dump](18-调试Core-Dump崩溃转储.md) | ulimit 配置、core_pattern、崩溃现场还原 | ★★★★☆ |
| 19 | [GDB 与 CMake 项目调试](19-GDB与CMake项目调试.md) | CMAKE_BUILD_TYPE、Debug/Release、多文件调试 | ★★★☆☆ |
| 20 | [GDB 与 IDE 集成调试](20-GDB与VSCode-CLion-PyCharm集成调试.md) | VSCode/CLion 配置、launch.json、CMake Tools | ★★★☆☆ |
| 21 | [GDB 远程调试](21-GDB远程调试-gdbserver.md) | gdbserver、target remote、远程断点和变量查看 | ★★★★☆ |
| 22 | [嵌入式 GDB 调试基础](22-嵌入式GDB调试基础.md) | 交叉编译、gdb-multiarch、OpenOCD、JTAG/SWD | ★★★★★ |

### 第五阶段：工业实战（第 23-27 篇）

> 目标：在真实项目中应用 GDB 解决实际问题

| 序号 | 文档 | 核心内容 | 难度 |
|:---:|------|---------|:---:|
| 23 | [工业项目中的 GDB 调试流程](23-工业项目中的GDB调试流程.md) | 完整排查流程、复现/保留现场/缩小范围/分析报告 | ★★★★☆ |
| 24 | [GDB 常见错误与解决方案](24-GDB常见错误与解决方案.md) | 21 个常见错误案例，含原因、方案、完整命令 | ★★★☆☆ |
| 25 | [GDB 命令速查表](25-GDB命令速查表.md) | 14 类命令表格，快速查阅 | ★★☆☆☆ |
| 26 | [GDB 实战练习题](26-GDB实战练习题.md) | 15 道从简单到困难的练习题 | ★★★☆☆ |
| 27 | [GDB 调试案例库](27-GDB调试案例库.md) | 15 种 bug 类型的完整调试案例 | ★★★★☆ |

### 示例项目：`examples/`

| 目录 | 说明 |
|------|------|
| [01-basic-debug](examples/01-basic-debug/) | 基础调试示例：最简单的 C 程序调试 |
| [02-segfault-debug](examples/02-segfault-debug/) | 段错误调试示例：模拟常见段错误场景 |
| [03-memory-bug](examples/03-memory-bug/) | 内存问题示例：内存泄漏、越界、野指针 |
| [04-cpp-class-debug](examples/04-cpp-class-debug/) | C++ 类调试示例：对象、虚函数、模板 |
| [05-multithread-debug](examples/05-multithread-debug/) | 多线程调试示例：线程同步、死锁 |
| [06-cmake-project-debug](examples/06-cmake-project-debug/) | CMake 工程调试示例：多文件项目的调试配置 |
| [07-core-dump-debug](examples/07-core-dump-debug/) | Core Dump 分析示例：崩溃转储的生成与分析 |

---

## Windows 用户怎么开始

Windows 系统不能直接使用原生 GDB，推荐以下两种方案：

**方案一：MinGW-w64（推荐）**

1. 从 [MSYS2](https://www.msys2.org/) 下载并安装
2. 在 MSYS2 终端中执行：`pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-gdb`
3. 将 `C:\msys64\mingw64\bin` 添加到系统 PATH 环境变量
4. 打开命令行，输入 `gcc --version` 和 `gdb --version` 验证安装

**方案二：WSL Ubuntu（更接近真实 Linux 环境）**

1. 在 Microsoft Store 中安装 Ubuntu（WSL2）
2. 打开 Ubuntu 终端，执行：
   ```bash
   sudo apt update
   sudo apt install build-essential gdb
   ```
3. 所有示例代码均可在 WSL 中直接编译和调试

**建议**：如果你主要在 Linux 服务器上工作，优先选择 WSL 方案，这样学习环境与实际工作环境一致。

---

## Linux / WSL 用户怎么开始

Linux 系统可以直接安装 GDB，操作非常简单：

**Ubuntu / Debian：**
```bash
sudo apt update
sudo apt install build-essential gdb
```

**CentOS / RHEL：**
```bash
sudo yum install gcc gdb
```

**Fedora：**
```bash
sudo dnf install gcc gdb
```

安装完成后验证：
```bash
gcc --version
gdb --version
```

如果能正常输出版本信息，就可以开始学习了。

---

## 建议学习周期

- **总时长**：约 2-3 周，每天投入 1-2 小时
- **节奏建议**：
  - 第 1 周：完成第一阶段（00-04）和第二阶段（05-08），打好基础
  - 第 2 周：完成第三阶段（09-14），掌握核心调试能力
  - 第 3 周：选择性学习第四阶段（15-22）和第五阶段（23-27），根据实际需要深入
- **重要原则**：每学完一篇文档，务必打开 `examples/` 目录中的对应示例亲手操作一遍，看懂和会用是两回事

---

## 学习时需要安装的软件

| 软件 | 用途 | 是否必须 | 安装方式 |
|------|------|:---:|---------|
| **GCC 编译器** | 编译 C/C++ 程序，生成带调试信息的可执行文件 | 是 | `sudo apt install build-essential`（Linux）<br>MSYS2 `pacman -S mingw-w64-x86_64-gcc`（Windows） |
| **GDB 调试器** | 本课程的主角，用于调试程序 | 是 | `sudo apt install gdb`（Linux）<br>MSYS2 `pacman -S mingw-w64-x86_64-gdb`（Windows） |
| **CMake** | 构建多文件工程（第 19 章需要） | 否 | `sudo apt install cmake`（Linux）<br>从官网下载安装（Windows） |
| **VSCode** | 图形化编辑和调试（第 20 章需要） | 否 | 从 [VSCode 官网](https://code.visualstudio.com/) 下载 |

**最低配置**：只需要 GCC + GDB 即可完成全部学习内容。

---

## 如何使用 examples 练习

`examples/` 目录中包含了与文档配套的可运行示例代码。每个示例都是一个独立的 C 或 C++ 项目，可以直接编译和调试。

**通用步骤**：

```bash
# 1. 进入示例目录
cd examples/01-basic-debug

# 2. 查看源代码，了解程序逻辑
cat main.c

# 3. 编译程序（注意 -g 选项，生成调试信息）
gcc -g -o program main.c

# 4. 启动 GDB 调试
gdb ./program

# 5. 在 GDB 中进行调试练习
# (gdb) break main
# (gdb) run
# (gdb) step
# (gdb) print variable_name
# ...
```

**对于 CMake 工程**（如 `06-cmake-project-debug`）：

```bash
cd examples/06-cmake-project-debug
mkdir -p build && cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
gdb ./your_program
```

**关键点**：编译时务必加上 `-g` 选项，否则 GDB 无法显示源代码和变量信息。

---

**最后更新：2026 年 6 月**
