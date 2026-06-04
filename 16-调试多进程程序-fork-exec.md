# 第16章 调试多进程程序 - fork/exec

## 本章目标

通过本章学习，你将掌握：
- fork 和 exec 系统调用的调试方法
- 如何控制 GDB 跟随父进程或子进程
- 多进程调试中进程切换和管理的技巧
- 实际调试多进程程序的完整流程

---

## 必备前置知识

在学习本章之前，请确保你已经掌握：

1. **GDB 基础操作**（第1-5章）
2. **Linux 进程模型**：进程的创建、执行、终止
3. **fork 系统调用**：父子进程的关系、写时复制
4. **exec 系列函数**：`execl`、`execv`、`execvp` 等
5. **进程组和会话**：`setpgid`、`setsid`、`getsid` 等概念

---

## 核心概念

### fork 后的调试

`fork()` 创建一个子进程，父进程和子进程拥有相同的代码和数据。调试时面临选择：**继续调试父进程还是子进程？**

GDB 提供了两种模式来控制 fork 后的行为：

| 模式 | 说明 |
|------|------|
| `follow-fork-mode parent` | fork 后继续调试父进程，子进程脱离调试 |
| `follow-fork-mode child` | fork 后跟随子进程调试，父进程脱离调试 |

### detach-on-fork 控制

`detach-on-fork` 决定 fork 后**非调试目标进程**的行为：

| 值 | 行为 |
|------|------|
| `on`（默认） | 非目标进程立即脱离，继续运行 |
| `off` | 非目标进程被暂停，可通过 `inferior` 切换调试 |

### exec 后的调试

当进程调用 `exec` 族函数时，进程的地址空间被新程序替换。GDB 可以选择：

| 模式 | 说明 |
|------|------|
| `follow-exec-mode parent` | exec 后继续调试原程序（不推荐） |
| `follow-exec-mode child` | exec 后跟随新程序（默认，推荐） |

### 进程组和会话

在复杂的多进程程序中，进程可以组织成进程组和会话：

```
会话 (Session)
  └── 进程组 (Process Group)
        ├── 进程 1 (父进程)
        ├── 进程 2 (子进程1)
        └── 进程 3 (子进程2)
```

GDB 可以管理多个进程（inferior），每个 inferior 对应一个被调试的进程。

---

## 常用命令

### fork 调试控制

```bash
# 设置 fork 后跟随父进程（默认）
(gdb) set follow-fork-mode parent

# 设置 fork 后跟随子进程
(gdb) set follow-fork-mode child

# 设置 fork 后非目标进程分离（默认）
(gdb) set detach-on-fork on

# 设置 fork 后非目标进程暂停
(gdb) set detach-on-fork off
```

### 进程管理

```bash
# 查看所有被调试的进程
(gdb) info inferiors

# 切换到指定进程
(gdb) inferior 进程号

# 添加新的进程（连接到已运行的进程）
(gdb) add-inferior -exec 程序路径

# 删除进程
(gdb) remove-inferior 进程号

# 跟随新进程（fork 后）
(gdb) follow-fork
```

### exec 调试控制

```bash
# 设置 exec 后跟随子进程（新程序）
(gdb) set follow-exec-mode child

# 设置 exec 后继续调试原程序
(gdb) set follow-exec-mode parent
```

### 进程信息查看

```bash
# 查看进程组 ID
(gdb) info proc

# 查看进程详细信息
(gdb) info proc all

# 查看所有线程和进程
(gdb) info threads
```

### 信号处理

```bash
# 查看当前信号设置
(gdb) info signals

# 忽略 SIGCHLD 信号（避免 fork 后的干扰）
(gdb) handle SIGCHLD nostop noprint pass
```

---

## 命令解释

| 命令 | 作用 | 常用场景 |
|------|------|----------|
| `set follow-fork-mode parent/child` | 设置 fork 后调试哪个进程 | 多进程程序调试的第一步设置 |
| `set detach-on-fork on/off` | 控制非目标进程是否暂停 | 需要同时观察父子进程时设为 off |
| `info inferiors` | 列出所有被调试进程 | 查看当前调试了哪些进程 |
| `inferior N` | 切换到第 N 号进程 | 在父子进程间切换调试 |
| `set follow-exec-mode child` | exec 后跟随新程序 | 调试 shell、脚本解释器等程序 |
| `add-inferior` | 添加新的被调试进程 | 连接到已运行的进程 |
| `remove-inferior N` | 删除指定进程 | 清理不需要的进程 |
| `follow-fork` | 跟随 fork 产生的子进程 | 在 detach-on-fork=off 时使用 |
| `info proc` | 查看进程信息 | 确认进程 PID、进程组等 |

---

## 示例代码

### 示例1：fork 示例

```c
// file: fork_example.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int global_var = 100;

void child_work() {
    printf("子进程 PID=%d 开始工作\n", getpid());
    global_var = 200;
    printf("子进程修改 global_var = %d\n", global_var);
    printf("子进程 PID=%d 工作完成\n", getpid());
}

void parent_work() {
    printf("父进程 PID=%d 开始工作\n", getpid());
    printf("父进程读取 global_var = %d\n", global_var);
    printf("父进程 PID=%d 工作完成\n", getpid());
}

int main() {
    printf("主进程 PID=%d\n", getpid());
    printf("fork 前 global_var = %d\n", global_var);

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork 失败");
        exit(1);
    } else if (pid == 0) {
        // 子进程
        child_work();
        exit(0);
    } else {
        // 父进程
        printf("父进程: fork 创建子进程, PID=%d\n", pid);
        parent_work();
        wait(NULL);  // 等待子进程结束
        printf("父进程: 子进程已结束, global_var = %d\n", global_var);
    }

    return 0;
}
```

### 示例2：exec 示例

```c
// file: exec_example.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    printf("主进程 PID=%d\n", getpid());

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork 失败");
        exit(1);
    } else if (pid == 0) {
        // 子进程：使用 exec 替换程序
        printf("子进程 PID=%d, 准备执行 ls 命令\n", getpid());

        char* args[] = {"ls", "-la", "/tmp", NULL};
        execvp("ls", args);

        // 如果 exec 成功，下面的代码不会执行
        perror("exec 失败");
        exit(1);
    } else {
        // 父进程
        printf("父进程: 等待子进程结束\n");
        int status;
        waitpid(pid, &status, 0);

        if (WIFEXITED(status)) {
            printf("父进程: 子进程正常退出, 退出码=%d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("父进程: 子进程被信号 %d 终止\n", WTERMSIG(status));
        }
    }

    return 0;
}
```

### 示例3：多进程管道通信

```c
// file: pipe_example.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    int pipefd[2];
    pid_t pid;

    if (pipe(pipefd) == -1) {
        perror("pipe 失败");
        exit(1);
    }

    pid = fork();

    if (pid < 0) {
        perror("fork 失败");
        exit(1);
    } else if (pid == 0) {
        // 子进程：写入端
        close(pipefd[0]);  // 关闭读端
        char msg[] = "Hello from child process!";
        write(pipefd[1], msg, strlen(msg) + 1);
        close(pipefd[1]);
        exit(0);
    } else {
        // 父进程：读取端
        close(pipefd[1]);  // 关闭写端
        char buf[256];
        int n = read(pipefd[0], buf, sizeof(buf));
        close(pipefd[0]);
        printf("父进程收到消息: %s\n", buf);
        wait(NULL);
    }

    return 0;
}
```

---

## 实际调试步骤

### 调试 fork 程序

#### 步骤1：编译

```bash
gcc -g -o fork_example fork_example.c
```

#### 步骤2：启动 GDB，设置 fork 跟随模式

```bash
gdb ./fork_example
```

```gdb
# 设置 fork 后跟随子进程
(gdb) set follow-fork-mode child
(gdb) set detach-on-fork off

# 在 fork 调用处设置断点
(gdb) break main
(gdb) run
```

#### 步骤3：fork 后切换进程

```gdb
# 在 fork 返回后，查看所有进程
(gdb) next  # 执行 fork
(gdb) info inferiors
  Num  Description       Executable
* 1    process 12345     /path/to/fork_example
  2    process 12346     /path/to/fork_example

# 切换到子进程
(gdb) inferior 2
[Switching to inferior 2 - process 12346]
```

#### 步骤4：调试子进程

```gdb
(gdb) break child_work
(gdb) continue
# 子进程到达断点
(gdb) print getpid()
$1 = 12346
(gdb) step
# 单步执行子进程代码
```

#### 步骤5：切换回父进程

```gdb
(gdb) inferior 1
[Switching to inferior 1 - process 12345]
(gdb) break parent_work
(gdb) continue
```

### 调试 exec 程序

#### 步骤1：编译

```bash
gcc -g -o exec_example exec_example.c
```

#### 步骤2：设置 exec 跟随模式

```gdb
(gdb) set follow-exec-mode child
(gdb) break main
(gdb) run
```

#### 步骤3：exec 发生时跟随新程序

```gdb
(gdb) break execvp
(gdb) continue
# 到达 execvp 调用
(gdb) print args[0]
$1 = 0x7fffffffe5a0 "ls"
(gdb) finish
# exec 成功后，GDB 自动加载新程序的符号
(gdb) info inferiors  # 可以看到程序已经变成 ls
```

---

## 常见错误

### 1. fork 后不知道调试哪个进程

**问题**：fork 后 GDB 自动跟随了父进程，但你想调试子进程。

**解决**：
```bash
# 方法1：提前设置
set follow-fork-mode child
set detach-on-fork off

# 方法2：fork 后手动切换
info inferiors
inferior 2
```

### 2. fork 后子进程丢失

**问题**：`set detach-on-fork on`（默认），子进程脱离后无法再调试。

**解决**：
```bash
set detach-on-fork off
# 这样 fork 后两个进程都会被保留，可以随时切换
```

### 3. exec 后符号丢失

**问题**：exec 后新程序没有调试符号，无法设置断点。

**解决**：
```bash
# 确保新程序也有调试符号
gcc -g -o new_program new_program.c

# 设置 exec 跟随模式
set follow-exec-mode child
```

### 4. 无法同时观察父子进程

**问题**：只想观察一个进程，另一个进程的行为影响了调试。

**解决**：
```bash
set detach-on-fork off  # 保留两个进程
# 在不需要的进程上设置断点后 continue
# 或者使用 remove-inferior 删除不需要的进程
```

### 5. 多进程程序中的信号干扰

**问题**：fork 后子进程收到不需要的信号，干扰调试。

**解决**：
```bash
# 忽略 SIGCHLD 信号
handle SIGCHLD nostop noprint pass

# 或者停止传递该信号
handle SIGCHLD nostop noprint nopass
```

---

## 本章练习

### 练习1：调试 fork 程序

编写一个程序，父进程创建子进程，子进程计算 1+2+...+100 的和并写入管道，父进程从管道读取结果。使用 GDB 调试：
1. 设置 `follow-fork-mode child` 和 `detach-on-fork off`
2. 在父子进程中分别设置断点
3. 在两个进程间切换，观察管道数据的传递

### 练习2：调试 exec 程序

编写一个程序，使用 `fork()` + `execvp()` 执行 `echo "Hello World"`。使用 GDB 调试：
1. 设置 `follow-exec-mode child`
2. 在 `execvp` 调用前设置断点，查看参数
3. 在 `execvp` 调用后，观察 GDB 是否加载了新程序的符号
4. 确认 exec 成功后程序的行为

### 练习3：多进程调试进阶

编写一个程序，父进程创建 3 个子进程，每个子进程执行不同的工作（如执行不同的 shell 命令）。使用 GDB 调试：
1. 使用 `info inferiors` 查看所有进程
2. 使用 `inferior N` 在不同进程间切换
3. 统计每个子进程的执行时间

---

## 小结

本章介绍了多进程程序调试的核心方法。关键要点：

1. **fork 调试**：通过 `set follow-fork-mode` 控制跟随父进程还是子进程
2. **进程管理**：使用 `info inferiors`、`inferior N` 管理和切换多个进程
3. **exec 调试**：通过 `set follow-exec-mode` 控制 exec 后的行为
4. **detach-on-fork**：控制非目标进程是分离还是暂停
5. **调试策略**：建议同时保留父子进程（`detach-on-fork off`），便于灵活切换

多进程调试比多线程调试更直观，因为进程间有独立的地址空间，但需要理解进程间通信的方式（管道、共享内存、信号等）。
