# 第25章 GDB命令速查表

## 本章目标

提供快速查阅 GDB 命令的工具，按功能分类整理常用命令，方便日常调试使用。

## 必备前置知识

- GDB 基本操作
- C/C++ 程序基础
- Linux 命令行基础

## 核心概念

### 1. 启动与退出

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `gdb` | 启动 GDB | `gdb ./program` |
| `gdb <program>` | 启动 GDB 并加载程序 | `gdb ./myapp` |
| `gdb <program> <core>` | 同时加载程序和 core 文件 | `gdb ./myapp core.1234` |
| `gdb -batch -ex "cmd"` | 批处理模式执行命令 | `gdb -batch -ex "bt" ./myapp core` |
| `gdb -q` | 安静模式，不显示版本信息 | `gdb -q ./myapp` |
| `gdb -x <file>` | 执行 GDB 命令文件 | `gdb -x commands.txt ./myapp` |
| `gdb -p <pid>` | 附着到运行中的进程 | `gdb -p 1234` |
| `quit` 或 `q` | 退出 GDB | `(gdb) quit` |

**使用示例**：
```bash
# 启动 GDB
gdb ./program

# 附着到进程
gdb -p 12345

# 批处理模式
gdb -batch -ex "bt full" -ex "info locals" ./program core

# 安静模式
gdb -q ./program
```

### 2. 运行控制

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `run` 或 `r` | 运行程序 | `(gdb) run` |
| `run <args>` | 带参数运行 | `(gdb) run --input file.txt` |
| `start` | 运行到 main 函数入口 | `(gdb) start` |
| `continue` 或 `c` | 继续运行 | `(gdb) continue` |
| `continue <N>` | 继续运行 N 次 | `(gdb) continue 3` |
| `next` 或 `n` | 单步执行（不进入函数） | `(gdb) next` |
| `next <N>` | 执行 N 步 | `(gdb) next 5` |
| `step` 或 `s` | 单步执行（进入函数） | `(gdb) step` |
| `step <N>` | 执行 N 步（进入函数） | `(gdb) step 3` |
| `until <location>` | 运行到指定位置 | `(gdb) until 42` |
| `finish` | 执行到当前函数返回 | `(gdb) finish` |
| `return` | 立即从当前函数返回 | `(gdb) return` |
| `return <expr>` | 带返回值返回 | `(gdb) return 0` |
| `kill` | 终止当前程序 | `(gdb) kill` |
| `interrupt` | 中断程序执行 | `(gdb) interrupt` |

**使用示例**：
```bash
# 运行程序
(gdb) run

# 带参数运行
(gdb) run --port 8080 --debug

# 单步执行
(gdb) next  # 不进入函数
(gdb) step  # 进入函数

# 运行到指定行
(gdb) until 100

# 执行到函数返回
(gdb) finish
```

### 3. 断点

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `break <location>` | 设置断点 | `(gdb) break main` |
| `break <file>:<line>` | 在文件指定行设置断点 | `(gdb) break main.c:42` |
| `break <function>` | 在函数入口设置断点 | `(gdb) break process_data` |
| `break <address>` | 在内存地址设置断点 | `(gdb) break *0x401000` |
| `break ... if <cond>` | 条件断点 | `(gdb) break main.c:42 if x > 10` |
| `break <func> thread <id>` | 线程断点 | `(gdb) break worker thread 2` |
| `break <location> once` | 一次性断点 | `(gdb) break main once` |
| `tbreak <location>` | 临时断点（命中后自动删除） | `(gdb) tbreak main` |
| `rbreak <regex>` | 正则匹配断点 | `(gdb) rbreak ^process_` |
| `info breakpoints` | 查看所有断点 | `(gdb) info break` |
| `delete <N>` | 删除断点 | `(gdb) delete 1` |
| `delete` | 删除所有断点 | `(gdb) delete` |
| `disable <N>` | 禁用断点 | `(gdb) disable 1` |
| `enable <N>` | 启用断点 | `(gdb) enable 1` |
| `enable once <N>` | 启用一次 | `(gdb) enable once 1` |
| `condition <N> <expr>` | 设置断点条件 | `(gdb) condition 1 x == 10` |
| `ignore <N> <count>` | 忽略前 N 次命中 | `(gdb) ignore 1 5` |

**使用示例**：
```bash
# 设置断点
(gdb) break main
(gdb) break main.c:42
(gdb) break process_data

# 条件断点
(gdb) break main.c:42 if x > 10

# 查看断点
(gdb) info break
Num     Type           Disp Enb Address            What
1       breakpoint     keep y   0x000055555555514a in main at main.c:10
2       breakpoint     keep y   0x0000555555555200 in process_data at data.c:42
        stop only if x > 10

# 删除断点
(gdb) delete 1
(gdb) delete  # 删除所有

# 禁用/启用
(gdb) disable 1
(gdb) enable 1
```

### 4. 单步执行

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `next` 或 `n` | 单步执行（不进入函数） | `(gdb) next` |
| `next <N>` | 执行 N 步 | `(gdb) next 10` |
| `step` 或 `s` | 单步执行（进入函数） | `(gdb) step` |
| `step <N>` | 执行 N 步（进入函数） | `(gdb) step 5` |
| `stepi` 或 `si` | 单步执行一条机器指令 | `(gdb) stepi` |
| `nexti` 或 `ni` | 单步执行一条机器指令（不进入） | `(gdb) nexti` |
| `until` | 运行到下一行或指定位置 | `(gdb) until 100` |
| `finish` | 执行到当前函数返回 | `(gdb) finish` |
| `return` | 立即从当前函数返回 | `(gdb) return` |
| `call <expr>` | 调用函数 | `(gdb) call printf("test")` |
| `jump <location>` | 跳转到指定位置 | `(gdb) jump 100` |

**使用示例**：
```bash
# 单步执行
(gdb) next    # 执行下一行
(gdb) step    # 进入函数
(gdb) nexti   # 执行下一条指令
(gdb) stepi   # 进入指令

# 运行到指定位置
(gdb) until 50

# 执行到函数返回
(gdb) finish

# 调用函数
(gdb) call my_function(arg1, arg2)
```

### 5. 查看变量

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `print <expr>` 或 `p` | 打印表达式值 | `(gdb) print x` |
| `print <type>` | 打印类型大小 | `(gdb) print sizeof(int)` |
| `print *<ptr>` | 打印指针指向的值 | `(gdb) print *ptr` |
| `print <var>@<N>` | 打印数组前 N 个元素 | `(gdb) print arr@10` |
| `print /<format> <expr>` | 指定格式打印 | `(gdb) print /x hex_val` |
| `whatis <var>` | 显示变量类型 | `(gdb) whatis x` |
| `ptype <var>` | 显示详细类型信息 | `(gdb) ptype mystruct` |
| `display <expr>` | 每次暂停时显示表达式 | `(gdb) display x` |
| `undisplay <N>` | 取消显示 | `(gdb) undisplay 1` |
| `info display` | 查看显示列表 | `(gdb) info display` |
| `set var <var>=<value>` | 修改变量值 | `(gdb) set var x = 10` |
| `set <addr>=<value>` | 修改内存值 | `(gdb) set *(int*)0x1234 = 5` |

**使用示例**：
```bash
# 打印变量
(gdb) print x
$1 = 42

# 打印指针
(gdb) print *ptr
$2 = {value = 100, name = "test"}

# 打印数组
(gdb) print arr@5
$3 = {1, 2, 3, 4, 5}

# 打印十六进制
(gdb) print /x x
$4 = 0x2a

# 显示类型
(gdb) whatis x
type = int

(gdb) ptype mystruct
struct MyStruct {
    int value;
    char *name;
    double data;
}

# 修改变量
(gdb) set var x = 100
(gdb) print x
$5 = 100
```

### 6. 查看内存

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `x/<N><f><u> <addr>` | 查看内存内容 | `(gdb) x/10x 0x1234` |
| `x/s <addr>` | 查看字符串 | `(gdb) x/s 0x1234` |
| `x/i <addr>` | 查看指令 | `(gdb) x/i 0x1234` |
| `x/b <addr>` | 查看字节 | `(gdb) x/b 0x1234` |
| `x/h <addr>` | 查看半字 | `(gdb) x/h 0x1234` |
| `x/w <addr>` | 查看字 | `(gdb) x/w 0x1234` |
| `x/g <addr>` | 查看巨字 | `(gdb) x/g 0x1234` |
| `x/10i <addr>` | 查看10条指令 | `(gdb) x/10i main` |
| `x/10x $rsp` | 查看栈顶10个值 | `(gdb) x/10x $rsp` |
| `dump binary file <file> <addr> <len>` | 导出内存到文件 | `(gdb) dump binary file mem.bin 0x1234 0x100` |

**内存格式说明**：
- `x` - 十六进制
- `d` - 十进制
- `u` - 无符号十进制
- `o` - 八进制
- `t` - 二进制
- `a` - 地址
- `c` - 字符
- `s` - 字符串
- `i` - 指令

**使用示例**：
```bash
# 查看内存
(gdb) x/10x 0x7fffffffe000
0x7fffffffe000: 0x00000000 0x00000000 0x00000000 0x00000000
0x7fffffffe010: 0x00000000 0x00000000 0x00000000 0x00000000
0x7fffffffe020: 0x00000000 0x00000000

# 查看字符串
(gdb) x/s 0x555555556000
0x555555556000: "Hello, World!"

# 查看指令
(gdb) x/5i main
0x55555555514a <main>:  push   %rbp
0x55555555514b <main+1>: mov    %rsp,%rbp
0x55555555514e <main+4>: sub    $0x20,%rsp

# 查看栈
(gdb) x/10x $rsp
0x7fffffffe580: 0x00000000 0x00000000 0x00000000 0x00000000
0x7fffffffe590: 0x00000000 0x00000000 0x00000000 0x00000000
0x7fffffffe5a0: 0x00000000 0x00000000
```

### 7. 查看调用栈

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `backtrace` 或 `bt` | 显示调用栈 | `(gdb) bt` |
| `bt full` | 显示调用栈及局部变量 | `(gdb) bt full` |
| `bt full N` | 显示 N 层调用栈 | `(gdb) bt full 10` |
| `bt raw` | 显示原始栈帧 | `(gdb) bt raw` |
| `info frame` | 显示当前帧信息 | `(gdb) info frame` |
| `frame <N>` 或 `f <N>` | 切换到第 N 帧 | `(gdb) frame 0` |
| `up <N>` | 向上移动 N 帧 | `(gdb) up 2` |
| `down <N>` | 向下移动 N 帧 | `(gdb) down 1` |
| `info args` | 显示当前函数参数 | `(gdb) info args` |
| `info locals` | 显示当前帧局部变量 | `(gdb) info locals` |
| `info frame` | 显示详细帧信息 | `(gdb) info frame` |
| `info scope <location>` | 显示作用域信息 | `(gdb) info scope main` |

**使用示例**：
```bash
# 显示调用栈
(gdb) bt
#0  process_data (data=0x0, len=100) at src/data.c:42
#1  handle_request (req=0x555555559010) at src/handler.c:78
#2  main (argc=3, argv=0x7fffffffe588) at src/main.c:120

# 显示调用栈和变量
(gdb) bt full
#0  process_data (data=0x0, len=100) at src/data.c:42
        result = <optimized out>
#1  handle_request (req=0x555555559010) at src/handler.c:78
        data = 0x0
        status = 0
#2  main (argc=3, argv=0x7fffffffe588) at src/main.c:120
        req = 0x555555559010

# 切换帧
(gdb) frame 1
(gdb) info args
(gdb) info locals
```

### 8. 查看线程

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `info threads` | 显示所有线程 | `(gdb) info threads` |
| `thread <id>` | 切换到线程 id | `(gdb) thread 2` |
| `thread apply <id> <cmd>` | 在指定线程执行命令 | `(gdb) thread apply 2 bt` |
| `thread apply all <cmd>` | 在所有线程执行命令 | `(gdb) thread apply all bt` |
| `thread name <name>` | 给线程命名 | `(gdb) thread name worker` |
| `info thread <id>` | 显示指定线程详细信息 | `(gdb) info thread 2` |

**使用示例**：
```bash
# 显示所有线程
(gdb) info threads
  Id   Target Id          Frame
* 1    Thread 0x7ffff7fc5740 (LWP 12345) main () at main.c:10
  2    Thread 0x7ffff77c4700 (LWP 12346) worker () at worker.c:20
  3    Thread 0x7ffff6fc3700 (LWP 12347) io_thread () at io.c:30

# 切换到线程
(gdb) thread 2
[Switching to thread 2 (Thread 0x7ffff77c4700 (LWP 12346))]
#0  worker () at worker.c:20

# 在所有线程执行命令
(gdb) thread apply all bt
Thread 3 (Thread 0x7ffff6fc3700 (LWP 12347)):
#0  io_thread () at io.c:30
Thread 2 (Thread 0x7ffff77c4700 (LWP 12346)):
#0  worker () at worker.c:20
Thread 1 (Thread 0x7ffff7fc5740 (LWP 12345)):
#0  main () at main.c:10
```

### 9. 查看进程

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `info inferiors` | 显示所有进程 | `(gdb) info inferiors` |
| `inferior <id>` | 切换到进程 id | `(gdb) inferior 2` |
| `add-inferior` | 添加新进程 | `(gdb) add-inferior` |
| `remove-inferior <id>` | 删除进程 | `(gdb) remove-inferior 2` |
| `info proc` | 显示进程信息 | `(gdb) info proc` |
| `info proc mappings` | 显示内存映射 | `(gdb) info proc mappings` |
| `info proc all` | 显示详细进程信息 | `(gdb) info proc all` |
| `shell <cmd>` | 执行 shell 命令 | `(gdb) shell ps aux` |

**使用示例**：
```bash
# 显示进程信息
(gdb) info proc
process 12345
cmdline = './program'
cwd = '/home/user'
exe = '/home/user/program'

# 显示内存映射
(gdb) info proc mappings
    Start Addr           End Addr       Size     Offset  Perms  objfile
    0x0000555555554000 0x0000555555555000 0x1000   0x0000 r--p  /home/user/program
    0x0000555555555000 0x0000555555556000 0x1000   0x1000 r-xp  /home/user/program

# 执行 shell 命令
(gdb) shell ps aux | grep program
user     12345  0.0  0.1  12345  6789 ?        S    10:00   0:00 ./program
```

### 10. 修改变量

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `set var <var>=<value>` | 修改变量值 | `(gdb) set var x = 10` |
| `set var <var>=<expr>` | 使用表达式修改 | `(gdb) set var x = y + 1` |
| `set var <ptr>-><member>=<val>` | 修改结构体成员 | `(gdb) set var ptr->value = 100` |
| `set var <arr>[<i>]=<val>` | 修改数组元素 | `(gdb) set var arr[0] = 99` |
| `set *(type*)<addr>=<val>` | 修改内存值 | `(gdb) set *(int*)0x1234 = 5` |
| `set {type}<addr>=<val>` | 修改内存值（另一种语法） | `(gdb) set {int}0x1234 = 5` |
| `set $<var>=<value>` | 设置 GDB 伪变量 | `(gdb) set $tmp = x` |

**使用示例**：
```bash
# 修改变量
(gdb) set var x = 100
(gdb) print x
$1 = 100

# 修改结构体成员
(gdb) set var ptr->value = 999
(gdb) print ptr->value
$2 = 999

# 修改数组元素
(gdb) set var arr[0] = 42
(gdb) print arr[0]
$3 = 42

# 修改内存
(gdb) set *(int*)0x7fffffffe000 = 0x12345678
(gdb) x/w 0x7fffffffe000
0x7fffffffe000: 0x12345678
```

### 11. Core Dump

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `generate-core-file` | 生成 core 文件 | `(gdb) generate-core-file` |
| `generate-core-file <file>` | 生成指定名称的 core 文件 | `(gdb) generate-core-file /tmp/core.gdb` |
| `gcore <file>` | 生成 core 文件（等效命令） | `(gdb) gcore /tmp/core.dump` |
| `core <file>` | 加载 core 文件 | `(gdb) core core.12345` |

**使用示例**：
```bash
# 生成 core 文件
(gdb) generate-core-file
Saved corefile /tmp/core.12345

# 生成指定名称的 core 文件
(gdb) generate-core-file /tmp/mycore.dump
Saved corefile /tmp/mycore.dump

# 加载 core 文件
(gdb) core-file core.12345
[New LWP 12346]
Core was generated by `./program'.
```

### 12. 远程调试

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `target remote <host>:<port>` | 连接远程 GDB server | `(gdb) target remote :1234` |
| `target extended-remote <host>:<port>` | 扩展远程连接 | `(gdb) target extended-remote :1234` |
| `remote put <local> <remote>` | 上传文件到远程 | `(gdb) remote put ./program /tmp/program` |
| `remote get <remote> <local>` | 从远程下载文件 | `(gdb) remote get /tmp/core ./core` |
| `remote tty <device>` | 设置远程终端 | `(gdb) remote tty /dev/ttyS0` |
| `set remotebaud <rate>` | 设置波特率 | `(gdb) set remotebaud 115200` |
| `monitor <cmd>` | 发送监控命令 | `(gdb) monitor reset` |

**使用示例**：
```bash
# 连接远程 GDB server
(gdb) target remote 192.168.1.100:1234

# 扩展远程连接（支持重启）
(gdb) target extended-remote 192.168.1.100:1234

# 上传文件
(gdb) remote put ./program /tmp/program

# 发送监控命令
(gdb) monitor reset
(gdb) monitor halt
```

### 13. 调试配置

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `set logging on` | 开启日志记录 | `(gdb) set logging on` |
| `set logging file <file>` | 设置日志文件 | `(gdb) set logging file gdb.log` |
| `set logging off` | 关闭日志记录 | `(gdb) set logging off` |
| `set pagination on` | 开启分页 | `(gdb) set pagination on` |
| `set pagination off` | 关闭分页 | `(gdb) set pagination off` |
| `set confirm on` | 开启确认提示 | `(gdb) set confirm on` |
| `set confirm off` | 关闭确认提示 | `(gdb) set confirm off` |
| `set print pretty on` | 美化打印结构体 | `(gdb) set print pretty on` |
| `set print array on` | 美化打印数组 | `(gdb) set print array on` |
| `set print elements <N>` | 设置数组显示元素数 | `(gdb) set print elements 100` |
| `set history save on` | 保存命令历史 | `(gdb) set history save on` |
| `set history filename <file>` | 设置历史文件 | `(gdb) set history filename ~/.gdb_history` |
| `show <setting>` | 显示设置值 | `(gdb) show logging` |

**使用示例**：
```bash
# 开启日志
(gdb) set logging on
(gdb) set logging file gdb_debug.log
(gdb) set logging overwrite on

# 美化打印
(gdb) set print pretty on
(gdb) set print array on
(gdb) set print elements 200

# 关闭分页（批处理时）
(gdb) set pagination off
```

### 14. 常见排错命令

| 命令 | 说明 | 常用参数示例 |
|------|------|--------------|
| `info functions` | 显示所有函数 | `(gdb) info functions` |
| `info functions <regex>` | 显示匹配的函数 | `(gdb) info functions ^process` |
| `info variables` | 显示所有全局变量 | `(gdb) info variables` |
| `info variables <regex>` | 显示匹配的变量 | `(gdb) info variables ^global` |
| `info types` | 显示所有类型 | `(gdb) info types` |
| `info sources` | 显示所有源文件 | `(gdb) info sources` |
| `info sharedlibrary` | 显示共享库 | `(gdb) info sharedlibrary` |
| `info signals` | 显示信号处理 | `(gdb) info signals` |
| `info catchpoints` | 显示捕获点 | `(gdb) info catchpoints` |
| `info terminal` | 显示终端信息 | `(gdb) info terminal` |
| `list` | 显示当前代码 | `(gdb) list` |
| `list <N>` | 显示第 N 行附近代码 | `(gdb) list 42` |
| `list <start>,<end>` | 显示指定范围代码 | `(gdb) list 10,30` |
| `list <function>` | 显示函数代码 | `(gdb) list main` |
| `search <text>` | 向前搜索文本 | `(gdb) search "TODO"` |
| `reverse-search <text>` | 向后搜索文本 | `(gdb) reverse-search "FIXME"` |
| `where` | 显示当前位置 | `(gdb) where` |

**使用示例**：
```bash
# 查看函数
(gdb) info functions process
All functions matching regular expression "process":

File src/data.c:
void process_data(Data*, int);

File src/handler.c:
static void process_request(Request*);

# 查看变量
(gdb) info variables global
File src/main.c:
int global_counter;

# 查看源文件
(gdb) info sources
Source files for which symbols have been read in:
/home/user/project/src/main.c,
/home/user/project/src/data.c,

# 查看信号
(gdb) info signals SIGSEGV
SIGSEGV   Async  Stop  Pseudo-terminal  Pass to program  Notify for GDB
```

## 命令解释

### 格式说明

**内存查看格式**：
- `b` - 字节 (byte)
- `h` - 半字 (halfword, 2字节)
- `w` - 字 (word, 4字节)
- `g` - 巨字 (giant, 8字节)

**打印格式**：
- `x` - 十六进制 (hex)
- `d` - 十进制 (decimal)
- `u` - 无符号十进制
- `o` - 八进制 (octal)
- `t` - 二进制 (binary)
- `a` - 地址 (address)
- `c` - 字符 (char)
- `s` - 字符串 (string)
- `f` - 浮点 (float)

### 常用组合

```bash
# 查看内存的常用组合
x/10x $rsp      # 查看栈顶10个十六进制值
x/10i $rip      # 查看当前指令及后续10条
x/s 0x1234      # 查看字符串
x/10xg 0x1234   # 查看10个8字节值（十六进制）
x/20xb 0x1234   # 查看20个字节（十六进制）
```

## 实际调试步骤

### 综合调试示例

```bash
# 1. 启动 GDB
$ gdb ./program

# 2. 设置断点
(gdb) break main
(gdb) break process_data
(gdb) break data.c:42

# 3. 运行程序
(gdb) run --input test.txt

# 4. 程序在 main 函数暂停
Breakpoint 1, main (argc=3, argv=0x7fffffffe588) at main.c:10

# 5. 查看变量
(gdb) info args
(gdb) info locals
(gdb) print argv[1]

# 6. 单步执行
(gdb) next  # 不进入函数
(gdb) step  # 进入函数

# 7. 到达 process_data 断点
Breakpoint 2, process_data (data=0x555555559010, len=100) at data.c:42

# 8. 查看详细信息
(gdb) bt full
(gdb) info args
(gdb) info locals

# 9. 查看内存
(gdb) x/10x data
(gdb) x/s data->name

# 10. 修改变量并继续
(gdb) set var len = 50
(gdb) continue

# 11. 在另一个断点暂停
Breakpoint 3, process_data (data=0x555555559010, len=50) at data.c:42

# 12. 生成 core 文件
(gdb) generate-core-file /tmp/debug.core

# 13. 退出
(gdb) quit
```

## 常见错误

### 错误1：忘记加载程序就设置断点

**错误**：
```bash
(gdb) break main
Breakpoint address rounds down to 0.
```

**正确**：
```bash
(gdb) file program  # 或启动时 gdb ./program
(gdb) break main
```

### 错误2：在优化代码中调试

**错误**：
```bash
# 编译时使用了 -O3
(gdb) print variable
$1 = <optimized out>
```

**正确**：
```bash
# 使用 -O0 重新编译
gcc -O0 -g -o program program.c
```

### 错误3：忘记启用分页导致输出过多

**错误**：
```bash
(gdb) info functions
# 输出很多，按回车继续...
```

**正确**：
```bash
(gdb) set pagination off
(gdb) info functions
```

## 本章练习

### 练习1：命令记忆
尝试不看速查表，回忆以下命令的用法：
- 如何查看调用栈？
- 如何查看线程？
- 如何修改变量值？
- 如何生成 core 文件？

### 练习2：命令组合
使用 GDB 命令完成以下任务：
1. 在函数入口设置断点
2. 运行到断点
3. 查看所有局部变量
4. 查看调用栈
5. 查看当前指令

### 练习3：排错命令
程序崩溃后，使用以下命令收集信息：
1. 查看崩溃时的调用栈
2. 查看所有线程状态
3. 查看内存映射
4. 生成 core 文件

## 小结

本章提供了 GDB 命令的完整速查表，按功能分为14个类别：

1. **启动与退出**：启动 GDB、附着进程、批处理模式
2. **运行控制**：运行、单步、继续、停止
3. **断点**：设置、删除、禁用、条件断点
4. **单步执行**：next、step、until、finish
5. **查看变量**：print、whatis、ptype、display
6. **查看内存**：x 命令的各种格式
7. **查看调用栈**：bt、frame、info args/locals
8. **查看线程**：info threads、thread apply
9. **查看进程**：info proc、shell
10. **修改变量**：set var、set memory
11. **Core Dump**：generate-core-file
12. **远程调试**：target remote
13. **调试配置**：logging、pagination、print
14. **常见排错命令**：info、list、search

掌握这些命令可以快速定位和解决调试中的各种问题。

---

**下一章**：[26-GDB实战练习题](26-GDB实战练习题.md)
