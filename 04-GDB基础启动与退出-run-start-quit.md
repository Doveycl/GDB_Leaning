# GDB基础启动与退出（run、start、quit）

---

## 本章目标

- 掌握 GDB 的各种启动方式
- 理解 run 和 start 命令的区别
- 掌握如何传递命令行参数
- 熟练使用 quit 命令退出 GDB

---

## 必备前置知识

- 已完成 GDB 安装（第02章）
- 已了解 -g 编译选项（第03章）
- 能使用基本的终端命令

---

## 核心概念

### GDB 启动方式

| 命令格式 | 说明 |
|---------|------|
| `gdb` | 启动 GDB，不加载任何程序 |
| `gdb ./program` | 启动 GDB 并加载要调试的程序 |
| `gdb --args ./program arg1 arg2` | 加载程序并传递命令行参数 |
| `gdb -q ./program` | 静默模式启动，不显示版权信息 |

### run 命令

`run`（或简写 `r`）用于启动被调试程序的执行。

**基本用法**：
```
(gdb) run          # 从头开始运行
(gdb) run arg1 arg2  # 带参数运行
```

**特性**：
- 从程序入口开始执行
- 如果有断点，会在断点处暂停
- 如果没有断点，会一直运行到程序结束

### start 命令

`start` 命令会运行程序并在 `main` 函数的第一条语句处暂停。

**基本用法**：
```
(gdb) start        # 运行到 main 函数第一行
```

**特性**：
- 自动在 main 函数设置临时断点
- 运行后立即暂停在 main 函数开头
- 适合快速开始调试

### run 和 start 的区别

| 特性 | run | start |
|------|-----|-------|
| 暂停位置 | 断点处或程序结束 | main 函数第一行 |
| 需要断点 | 不需要 | 不需要 |
| 带参数运行 | 支持 | 不支持 |
| 使用场景 | 已知问题位置 | 快速进入调试 |

### quit 命令

`quit`（或简写 `q`）用于退出 GDB。

**基本用法**：
```
(gdb) quit         # 退出 GDB
(gdb) q            # 简写形式
```

**特性**：
- 如果程序正在运行，会先终止程序
- 不保存调试会话（下次启动重新开始）
- 可以在任何状态下使用

### 参数传递

GDB 支持多种方式传递参数给被调试程序：

1. **启动时传递**：
   ```bash
   gdb --args ./program arg1 arg2
   ```

2. **run 命令传递**：
   ```
   (gdb) run arg1 arg2
   ```

3. **GDB 内设置参数**：
   ```
   (gdb) set args arg1 arg2
   (gdb) run
   ```

### 环境变量设置

在 GDB 中设置环境变量：

```
(gdb) set env MY_VAR=value
(gdb) run
```

---

## 常用命令

```bash
# 启动 GDB（不加载程序）
gdb

# 启动 GDB 并加载程序
gdb ./program

# 静默模式启动
gdb -q ./program

# 启动并传递参数
gdb --args ./program arg1 arg2

# 启动后执行命令
gdb -ex "break main" -ex "run" ./program
```

```
# GDB 内部命令
run                    # 运行程序
run arg1 arg2          # 带参数运行
start                  # 运行到 main 函数
quit                   # 退出 GDB
q                      # quit 的简写
```

---

## 命令解释

| 命令 | 说明 |
|------|------|
| `gdb` | 启动 GDB 交互模式，不加载任何程序 |
| `gdb ./program` | 启动 GDB 并加载 program 程序 |
| `gdb -q ./program` | 静默模式启动，不显示版权和启动信息 |
| `gdb --args ./program arg1 arg2` | 启动 GDB 并传递参数 arg1、arg2 |
| `run` | 在 GDB 中运行被调试程序 |
| `run arg1 arg2` | 带参数运行程序 |
| `start` | 运行程序并在 main 函数第一行暂停 |
| `quit` | 退出 GDB |
| `set args arg1 arg2` | 设置程序运行参数 |
| `set env VAR=value` | 设置环境变量 |

---

## 示例代码

### 一个带命令行参数的 C 程序

创建文件 `args_demo.c`：

```c
#include <stdio.h>
#include <stdlib.h>

// 这个程序接受命令行参数
int main(int argc, char *argv[]) {
    printf("程序名: %s\n", argv[0]);
    printf("参数个数: %d\n", argc);

    if (argc < 2) {
        printf("用法: %s <name> [age]\n", argv[0]);
        printf("示例: %s Alice 25\n", argv[0]);
        return 1;
    }

    // 打印所有参数
    printf("\n所有参数:\n");
    for (int i = 0; i < argc; i++) {
        printf("  argv[%d] = %s\n", i, argv[i]);
    }

    // 处理参数
    const char *name = argv[1];
    int age = 0;

    if (argc >= 3) {
        age = atoi(argv[2]);
    }

    printf("\nHello, %s!", name);
    if (age > 0) {
        printf(" You are %d years old.", age);
    }
    printf("\n");

    // 计算一个值
    int result = 0;
    for (int i = 0; i < age; i++) {
        result += i;
    }
    printf("计算结果: %d\n", result);

    return 0;
}
```

---

## 实际调试步骤

### 步骤 1：编译程序

```bash
gcc -g -O0 -o args_demo args_demo.c
```

### 步骤 2：普通启动 GDB

```bash
gdb ./args_demo
```

**输出示例**：
```
GNU gdb (Ubuntu 12.1-0ubuntu1) 12.1
Copyright (C) 2022 Free Software Foundation, Inc.
...
Reading symbols from args_demo...
(gdb)
```

### 步骤 3：使用 run 命令运行

```
(gdb) run
```

**输出**：
```
Starting program: /home/user/args_demo
程序名: /home/user/args_demo
参数个数: 1
用法: ./args_demo <name> [age]
示例: ./args_demo Alice 25

Program exited normally.
```

### 步骤 4：使用 run 带参数运行

```
(gdb) run Alice 25
```

**输出**：
```
Starting program: /home/user/args_demo Alice 25
程序名: /home/user/args_demo
参数个数: 3

所有参数:
  argv[0] = ./args_demo
  argv[1] = Alice
  argv[2] = 25

Hello, Alice! You are 25 years old.
计算结果: 300

Program exited normally.
```

### 步骤 5：使用 start 命令

```
(gdb) start
```

**输出**：
```
Temporary breakpoint 1 at 0x1159: file args_demo.c, line 6.
Starting program: /home/user/args_demo

Temporary breakpoint 1, main (argc=1, argv=0x7fffffffe0a8) at args_demo.c:6
6           printf("程序名: %s\n", argv[0]);
```

可以看到程序停在了 main 函数的第一行。

### 步骤 6：使用 --args 启动

```bash
# 退出当前 GDB
(gdb) quit

# 使用 --args 启动
gdb --args ./args_demo Bob 30
```

```
(gdb) run
```

**输出**：
```
Starting program: /home/user/args_demo Bob 30
程序名: /home/user/args_demo
参数个数: 3
...
```

### 步骤 7：在 GDB 内设置参数

```
(gdb) set args Charlie 35
(gdb) run
```

**输出**：
```
Starting program: /home/user/args_demo Charlie 35
...
```

### 步骤 8：设置环境变量

```
(gdb) set env DEBUG_MODE=1
(gdb) run
```

### 步骤 9：退出 GDB

```
(gdb) quit
A debugging session is active.

        Inferior 1 will be killed.

Quit anyway? (y or n) y
```

---

## 常见错误

### 错误 1：忘记编译时加 -g

**现象**：
```
$ gdb ./program
Reading symbols from program...
(No debugging symbols found in program)
```

**解决方案**：
```bash
# 重新编译，添加 -g 选项
gcc -g -O0 -o program program.c
```

### 错误 2：程序不存在

**现象**：
```
$ gdb ./nonexistent
gdb: ./nonexistent: No such file or directory
```

**解决方案**：
```bash
# 确认程序是否存在
ls -la program

# 确认当前目录
pwd

# 使用完整路径
gdb /full/path/to/program
```

### 错误 3：权限问题

**现象**：
```
$ gdb ./program
...
Cannot access memory at address 0x...
```

**解决方案**：
```bash
# 确保程序有执行权限
chmod +x program

# 如果是动态库问题，检查库路径
ldd program
```

### 错误 4：混淆 run 和 start

**问题**：想快速调试但用了 run，结果程序直接运行结束

**解决方案**：
- 快速进入调试：使用 `start`
- 从断点开始：使用 `run`
- 带参数运行：使用 `run arg1 arg2`

---

## 本章练习

### 练习 1：基础启动练习
创建一个简单的 "Hello World" 程序，使用 GDB 启动并运行它：
```bash
# 1. 创建 hello.c
# 2. 编译
gcc -g -O0 -o hello hello.c
# 3. 启动 GDB
gdb ./hello
# 4. 运行程序
(gdb) run
# 5. 退出
(gdb) quit
```

### 练习 2：参数传递练习
修改示例代码，尝试以下参数传递方式：
```bash
# 方式1：启动时传递
gdb --args ./args_demo TestUser 100

# 方式2：run 命令传递
(gdb) run TestUser 100

# 方式3：set args 设置
(gdb) set args TestUser 100
(gdb) run
```

### 练习 3：start 和 run 对比
分别使用 `start` 和 `run` 启动同一个程序，观察两者的行为差异。思考：什么时候用 start？什么时候用 run？

---

## 小结

本章介绍了 GDB 的基础启动与退出：
- `gdb ./program` 是最常见的启动方式
- `run` 从头运行程序，`start` 在 main 函数第一行暂停
- 命令行参数可以通过 `--args`、`run`、`set args` 三种方式传递
- `quit` 或 `q` 可以退出 GDB
- 始终使用 `-g` 选项编译，否则无法调试

**下一步**：阅读第 05 章，学习断点操作。
