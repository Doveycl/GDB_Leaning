# 第24章 GDB常见错误与解决方案

## 本章目标

解决 GDB 使用中常见的问题，掌握各种错误的原因和解决方案，提高调试效率。

## 必备前置知识

- GDB 基本操作
- C/C++ 编译过程
- Linux 系统基础
- 调试符号的基本概念

## 核心概念

### 1. 启动问题

#### 错误1：No symbol table is available

**错误信息**：
```
(gdb) bt
#0  0x000055555555514a in main () at main.c:10
No symbol table is available.
```

**错误原因**：
- 程序编译时未使用 `-g` 选项
- 程序被 strip 了调试信息
- 使用了错误的可执行文件

**解决方案**：
```bash
# 1. 检查程序是否包含调试信息
file program
# 输出应包含 "not stripped" 或 "with debug_info"

# 2. 重新编译程序（包含调试信息）
gcc -g -O0 -o program program.c

# 3. 使用完整的程序路径
gdb /full/path/to/program
```

**完整命令示例**：
```bash
# 检查程序信息
$ file program
program: ELF 64-bit LSB executable, x86-64, ... stripped

# 重新编译
$ gcc -g -O0 -o program_debug program.c

# 调试新程序
$ gdb ./program_debug
(gdb) bt
# 现在可以正常显示符号信息
```

#### 错误2：No executable specified

**错误信息**：
```
(gdb) run
No executable file specified.
```

**错误原因**：
- 启动 GDB 时未指定程序
- 程序路径错误
- 程序不存在

**解决方案**：
```bash
# 1. 启动时指定程序
gdb ./program

# 2. 在 GDB 中加载程序
(gdb) file program

# 3. 使用绝对路径
gdb /absolute/path/to/program
```

**完整命令示例**：
```bash
# 方法1：启动时指定
$ gdb ./program

# 方法2：在 GDB 中加载
$ gdb
(gdb) file program
(gdb) run

# 方法3：使用绝对路径
$ gdb /home/user/project/program
```

#### 错误3：段错误调试 GDB 本身

**错误信息**：
```
Program received signal SIGSEGV, Segmentation fault.
0x00007ffff7a8b57f in ?? () from /lib/x86_64-linux-gnu/libc.so.6
```

**错误原因**：
- GDB 自身 bug
- GDB 版本与系统不兼容
- 内存损坏影响 GDB

**解决方案**：
```bash
# 1. 更新 GDB 版本
sudo apt update
sudo apt install gdb

# 2. 使用 GDB 的 batch 模式
gdb -batch -ex "bt" ./program core

# 3. 使用其他调试工具
valgrind ./program
```

### 2. 断点问题

#### 错误4：Breakpoint address rounds down to 0

**错误信息**：
```
(gdb) break main
Breakpoint 1 at 0x0: file main.c, line 10.
warning: Breakpoint address adjusted from 0x0 to 0x0.
```

**错误原因**：
- 程序未加载
- 地址空间未映射
- 断点地址无效

**解决方案**：
```bash
# 1. 先加载程序
(gdb) file program

# 2. 使用函数名设置断点
(gdb) break main

# 3. 使用文件名和行号
(gdb) break main.c:10

# 4. 运行程序后再设置断点
(gdb) run
(gdb) break function_name
```

**完整命令示例**：
```bash
$ gdb ./program
(gdb) break main
Breakpoint 1 at 0x55555555514a: file main.c, line 10.
(gdb) run
Starting program: /path/to/program
Breakpoint 1, main (argc=3, argv=0x7fffffffe588) at main.c:10
10      printf("Hello, World!\n");
```

#### 错误5：Function not defined

**错误信息**：
```
(gdb) break undefined_function
Function "undefined_function" not defined.
```

**错误原因**：
- 函数名拼写错误
- 函数未定义
- 函数被优化掉
- C++ 名称修饰（name mangling）

**解决方案**：
```bash
# 1. 检查函数名拼写
(gdb) info functions

# 2. 对于 C++ 函数，使用 demangle
(gdb) break "ClassName::methodName()"

# 3. 使用文件名和行号
(gdb) break file.cpp:42

# 4. 检查是否被优化掉
gcc -O0 -g -o program program.c
```

**完整命令示例**：
```bash
# C++ 函数断点
(gdb) break "std::vector<int>::push_back(int)"

# 使用行号
(gdb) break src/main.cpp:42

# 查看所有函数
(gdb) info functions
All functions:

Regular functions:

Non-debugging symbols:
0x0000555555555100 __libc_csu_init
0x0000555555555160 __libc_csu_fini
```

#### 错误6：行号超出范围

**错误信息**：
```
(gdb) break main.c:1000
No line 1000 in file "main.c".
```

**错误原因**：
- 行号不存在
- 文件内容已修改
- 源文件路径错误

**解决方案**：
```bash
# 1. 查看文件行数
(gdb) list 1,1000

# 2. 使用正确的文件路径
(gdb) break /full/path/to/main.c:42

# 3. 使用函数名
(gdb) break main
```

### 3. 变量查看问题

#### 错误7：No symbol "xxx" in current context

**错误信息**：
```
(gdb) print variable
No symbol "variable" in current context.
```

**错误原因**：
- 变量未定义
- 变量不在当前作用域
- 变量被优化掉
- 没有在断点处停止

**解决方案**：
```bash
# 1. 确保程序已停止
(gdb) break main
(gdb) run

# 2. 检查当前帧
(gdb) frame 0

# 3. 查看所有局部变量
(gdb) info locals

# 4. 使用完整路径
(gdb) print this->variable
(gdb) print (*ptr).member

# 5. 重新编译（-O0）
gcc -O0 -g -o program program.c
```

**完整命令示例**：
```bash
$ gdb ./program
(gdb) break main
(gdb) run
(gdb) info locals
x = 10
y = 20
(gdb) print x
$1 = 10
```

#### 错误8：optimized out

**错误信息**：
```
(gdb) print variable
$1 = <optimized out>
```

**错误原因**：
- 编译器优化了变量
- 变量被内联
- 变量被寄存器分配

**解决方案**：
```bash
# 1. 使用 -O0 重新编译
gcc -O0 -g -o program program.c

# 2. 使用 -Og（调试优化）
gcc -Og -g -o program program.c

# 3. 检查编译选项
cat compile_commands.json
```

**完整命令示例**：
```bash
# 检查当前优化级别
$ gcc -v 2>&1 | grep optimization

# 使用 -O0 重新编译
$ gcc -O0 -g -o program_debug program.c

# 使用 -Og（推荐用于调试）
$ gcc -Og -g -o program_debug program.c
```

#### 错误9：变量值不正确

**错误信息**：
```
(gdb) print variable
$1 = 12345678  # 期望值是 100
```

**错误原因**：
- 变量类型错误
- 内存损坏
- 多线程竞争
- 未初始化变量

**解决方案**：
```bash
# 1. 检查变量类型
(gdb) whatis variable
(gdb) ptype variable

# 2. 查看内存内容
(gdb) x/10x &variable

# 3. 检查是否被修改
(gdb) watch variable

# 4. 查看调用栈
(gdb) bt full
```

### 4. 调用栈问题

#### 错误10：No stack

**错误信息**：
```
(gdb) bt
No stack.
```

**错误原因**：
- 程序未运行
- 程序已结束
- 没有在断点处停止

**解决方案**：
```bash
# 1. 运行程序
(gdb) run

# 2. 在断点处停止
(gdb) break main
(gdb) run

# 3. 附着到运行中的进程
gdb -p <pid>
```

#### 错误11：backtrace 错误

**错误信息**：
```
(gdb) bt
#0  0x00007ffff7a8b57f in ?? ()
#1  0x000055555555514a in ?? ()
```

**错误原因**：
- 缺少调试信息
- 栈损坏
- 指令指针错误

**解决方案**：
```bash
# 1. 使用 -g -fno-omit-frame-pointer 编译
gcc -g -fno-omit-frame-pointer -o program program.c

# 2. 使用 addr2line 转换地址
addr2line -e program -f 0x000055555555514a

# 3. 检查栈内存
(gdb) x/20x $rsp
```

### 5. 内存问题

#### 错误12：Cannot access memory

**错误信息**：
```
(gdb) print *ptr
Cannot access memory at address 0x0
```

**错误原因**：
- 空指针
- 野指针
- 内存已释放
- 内存越界

**解决方案**：
```bash
# 1. 检查指针值
(gdb) print ptr
(gdb) print &ptr

# 2. 检查内存映射
(gdb) info proc mappings

# 3. 使用 Valgrind 检测
valgrind --tool=memcheck ./program

# 4. 使用 AddressSanitizer
gcc -fsanitize=address -g -o program program.c
```

**完整命令示例**：
```bash
# 检查指针
(gdb) print ptr
$1 = (int *) 0x0

# 检查内存映射
(gdb) info proc mappings
    Start Addr           End Addr       Size     Offset  Perms  objfile
    0x0000555555554000 0x0000555555555000 0x1000   0x0000 r--p  /path/to/program

# 使用 Valgrind
$ valgrind --tool=memcheck ./program
==12345== Invalid read of size 4
==12345==    at 0x4E3A: main (main.c:10)
```

#### 错误13：内存地址无效

**错误信息**：
```
(gdb) x/10x 0xdeadbeef
0xdeadbeef: Cannot access memory at address 0xdeadbeef
```

**错误原因**：
- 地址未映射
- 地址越界
- 段错误

**解决方案**：
```bash
# 1. 检查地址范围
(gdb) info proc mappings

# 2. 检查指针值
(gdb) print pointer

# 3. 使用合法地址
(gdb) x/10x $rsp  # 栈地址
(gdb) x/10x &variable  # 变量地址
```

### 6. 线程问题

#### 错误14：无法切换线程

**错误信息**：
```
(gdb) thread 2
Thread ID 2 not known.
```

**错误原因**：
- 线程不存在
- 线程已结束
- 没有启用线程调试

**解决方案**：
```bash
# 1. 查看所有线程
(gdb) info threads

# 2. 切换到存在的线程
(gdb) thread 1

# 3. 检查线程 ID
(gdb) info threads
  Id   Target Id          Frame
* 1    Thread 0x7ffff7fc5740 (LWP 12345) main () at main.c:10
  2    Thread 0x7ffff77c4700 (LWP 12346) worker () at worker.c:20
```

#### 错误15：线程信息不完整

**错误信息**：
```
(gdb) info threads
  Id   Target Id          Frame
* 1    <unknown>          0x00007ffff7a8b57f in ?? ()
```

**错误原因**：
- 缺少调试信息
- 线程库问题
- 核心转储不完整

**解决方案**：
```bash
# 1. 使用 -g -pthread 编译
gcc -g -pthread -o program program.c

# 2. 使用 core 文件
gdb -batch -ex "thread apply all bt" ./program core

# 3. 检查线程库
(gdb) info sharedlibrary
```

### 7. Core Dump 问题

#### 错误16：No core dump

**错误信息**：
```
$ ./program
Segmentation fault (core dumped)
$ ls -la core
ls: cannot access 'core': No such file or directory
```

**错误原因**：
- core dump 被禁用
- core 文件路径不正确
- 权限问题

**解决方案**：
```bash
# 1. 启用 core dump
ulimit -c unlimited

# 2. 设置 core 文件路径
echo "/tmp/core.%e.%p" | sudo tee /proc/sys/kernel/core_pattern

# 3. 检查权限
ls -la /tmp/
chmod 777 /tmp/
```

**完整命令示例**：
```bash
# 启用 core dump
$ ulimit -c unlimited

# 设置 core 文件路径
$ echo "/tmp/core.%e.%p" | sudo tee /proc/sys/kernel/core_pattern
/tmp/core.%e.%p

# 运行程序
$ ./program
Segmentation fault (core dumped)

# 检查 core 文件
$ ls -la /tmp/core.*
-rw------- 1 user user 123456 Jun  1 10:00 /tmp/core.program.12345
```

#### 错误17：Core dump 文件找不到

**错误信息**：
```
$ gdb ./program core
bash: core: No such file or directory
```

**错误原因**：
- core 文件名不正确
- core 文件在其他目录
- core 文件被删除

**解决方案**：
```bash
# 1. 查找 core 文件
find / -name "core*" -type f 2>/dev/null

# 2. 使用正确的文件名
gdb ./program /tmp/core.program.12345

# 3. 配置 core 文件路径
echo "/tmp/core.%e.%p" | sudo tee /proc/sys/kernel/core_pattern
```

### 8. 远程调试问题

#### 错误18：连接失败

**错误信息**：
```
(gdb) target remote :1234
Remote communication error: Connection refused
```

**错误原因**：
- 目标未启动 GDB server
- 端口被占用
- 防火墙阻止

**解决方案**：
```bash
# 1. 启动 GDB server
gdbserver :1234 ./program

# 2. 检查端口
netstat -tlnp | grep 1234

# 3. 使用正确的端口
gdbserver :12345 ./program
(gdb) target remote :12345
```

**完整命令示例**：
```bash
# 终端1：启动 GDB server
$ gdbserver :1234 ./program
Process ./program created; pid = 12345
Listening on port 1234

# 终端2：连接
$ gdb ./program
(gdb) target remote :1234
Remote debugging using :1234
0x00007ffff7a8b57f in ?? () from /lib/x86_64-linux-gnu/libc.so.6
```

#### 错误19：符号加载失败

**错误信息**：
```
(gdb) target remote :1234
Remote debugging using :1234
Reading symbols from ./program...
done.
warning: Unable to find dynamic linker startup routine
```

**错误原因**：
- 远程程序缺少调试信息
- 动态库路径不正确
- 架构不匹配

**解决方案**：
```bash
# 1. 在远程机器上编译时包含调试信息
gcc -g -o program program.c

# 2. 设置动态库路径
(gdb) set sysroot /path/to/remote/sysroot
(gdb) set solib-search-path /path/to/libs

# 3. 检查架构
file program
```

### 9. 编译问题

#### 错误20：编译器不支持调试

**错误信息**：
```
$ gcc -g -o program program.c
gcc: error: unrecognized command line option '-g'
```

**错误原因**：
- 编译器版本过旧
- 编译器配置问题
- 使用了错误的编译器

**解决方案**：
```bash
# 1. 检查编译器版本
gcc --version

# 2. 更新编译器
sudo apt update
sudo apt install gcc

# 3. 使用正确的编译器
g++ -g -o program program.cpp
```

#### 错误21：优化选项冲突

**错误信息**：
```
$ gcc -O3 -g -o program program.c
# 编译成功，但调试时变量显示 optimized out
```

**错误原因**：
- 高级优化导致调试信息不完整
- 变量被优化掉
- 代码被重排

**解决方案**：
```bash
# 1. 使用 -O0（完全关闭优化）
gcc -O0 -g -o program program.c

# 2. 使用 -Og（调试友好优化）
gcc -Og -g -o program program.c

# 3. 使用 -O1（轻度优化）
gcc -O1 -g -o program program.c
```

## 常用命令

```bash
# 检查程序调试信息
file program
readelf -S program | grep debug

# 检查 core 文件
file core.12345
gdb -batch -ex "info proc" ./program core.12345

# 启用 core dump
ulimit -c unlimited
echo "/tmp/core.%e.%p" | sudo tee /proc/sys/kernel/core_pattern

# 检查 GDB 版本
gdb --version

# 使用 Valgrind 检测内存问题
valgrind --tool=memcheck ./program

# 使用 AddressSanitizer
gcc -fsanitize=address -g -o program program.c
```

## 命令解释

| 命令 | 说明 |
|------|------|
| `file program` | 检查程序信息，包括是否包含调试信息 |
| `readelf -S program` | 查看程序段信息，包括调试段 |
| `ulimit -c unlimited` | 启用 core dump |
| `addr2line -e program -f addr` | 将地址转换为文件名和行号 |
| `objdump -d program` | 反汇编程序 |
| `nm program` | 查看符号表 |

## 实际调试步骤

### 场景1：程序崩溃但没有调试信息

```bash
# 1. 检查程序信息
$ file program
program: ELF 64-bit LSB executable, x86-64, ... stripped

# 2. 尝试使用 GDB
$ gdb ./program
(gdb) bt
No symbol table is available.

# 3. 检查是否有带调试信息的版本
$ ls -la program*
program
program.debug  # 找到调试版本

# 4. 使用调试版本
$ gdb ./program.debug
(gdb) bt
# 现在可以正常显示符号信息
```

### 场景2：Core dump 文件无法生成

```bash
# 1. 检查 ulimit 设置
$ ulimit -c
0  # core dump 被禁用

# 2. 启用 core dump
$ ulimit -c unlimited

# 3. 检查 core 文件路径
$ cat /proc/sys/kernel/core_pattern
core  # 当前目录

# 4. 修改 core 文件路径
$ echo "/tmp/core.%e.%p" | sudo tee /proc/sys/kernel/core_pattern
/tmp/core.%e.%p

# 5. 运行程序并验证
$ ./program
Segmentation fault (core dumped)
$ ls -la /tmp/core.*
-rw------- 1 user user 123456 Jun  1 10:00 /tmp/core.program.12345
```

### 场景3：远程调试连接失败

```bash
# 1. 在远程机器启动 GDB server
$ gdbserver :1234 ./program
Process ./program created; pid = 12345
Listening on port 1234

# 2. 在本地连接
$ gdb ./program
(gdb) target remote 192.168.1.100:1234
Remote debugging using 192.168.1.100:1234
Reading symbols from ./program...
done.

# 3. 如果连接失败，检查网络
$ ping 192.168.1.100
$ telnet 192.168.1.100 1234
```

## 常见错误

### 错误1：不看错误信息就搜索解决方案

**错误表现**：
- 看到错误直接搜索
- 没有仔细阅读错误信息
- 复制粘贴不适用的解决方案

**正确做法**：
- 仔细阅读完整错误信息
- 理解错误含义
- 根据具体错误寻找解决方案

### 错误2：忽略编译选项

**错误表现**：
- 使用默认编译选项
- 没有检查优化级别
- 忽略调试信息

**正确做法**：
- 调试时使用 `-O0 -g`
- 检查编译命令
- 使用 `compile_commands.json`

### 错误3：不验证修复

**错误表现**：
- 修改后直接运行
- 没有重新编译
- 没有测试

**正确做法**：
- 重新编译程序
- 使用相同步骤验证
- 进行回归测试

## 本章练习

### 练习1：调试信息问题
程序编译后无法在 GDB 中查看变量值，提示 "No symbol table is available"。

要求：
1. 分析可能的原因
2. 提供解决方案
3. 验证修复结果

### 练习2：Core Dump 问题
程序崩溃但没有生成 core 文件。

要求：
1. 诊断问题原因
2. 配置正确的 core dump 设置
3. 验证 core 文件生成

### 练习3：远程调试问题
无法通过 GDB 连接到远程设备。

要求：
1. 列出可能的故障点
2. 提供排查步骤
3. 解决连接问题

## 小结

本章整理了 GDB 使用中常见的错误和解决方案，包括：

1. **启动问题**：符号表、可执行文件、段错误等
2. **断点问题**：地址、函数名、行号等
3. **变量查看问题**：作用域、优化、类型等
4. **调用栈问题**：栈帧、符号信息等
5. **内存问题**：访问权限、地址有效性等
6. **线程问题**：线程切换、信息完整性等
7. **Core Dump 问题**：生成、路径、权限等
8. **远程调试问题**：连接、符号加载等
9. **编译问题**：调试信息、优化选项等

掌握这些常见错误和解决方案，可以快速定位和解决 GDB 使用中的问题，提高调试效率。

---

**下一章**：[25-GDB命令速查表](25-GDB命令速查表.md)
