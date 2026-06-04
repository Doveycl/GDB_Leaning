# 第21章 GDB 远程调试 - gdbserver

## 本章目标

通过本章学习，你将掌握：
- gdbserver 的作用和工作原理
- 远程调试的架构和连接方式
- GDB 远程调试的全部命令
- 实际搭建远程调试环境的完整流程

---

## 必备前置知识

在学习本章之前，请确保你已经掌握：

1. **GDB 基础操作**（第1-5章）
2. **Linux 网络基础**：TCP/IP、端口、套接字
3. **SSH 远程连接**：密钥认证、端口转发
4. **进程管理**：`ps`、`kill`、`nohup`
5. **交叉编译基础**（第22章会详细讲解）

---

## 核心概念

### gdbserver 的作用

gdbserver 是一个轻量级的远程调试服务器，运行在目标机器上，接受 GDB 客户端的调试命令。

**为什么需要远程调试？**

| 场景 | 说明 |
|------|------|
| 嵌入式设备 | 目标设备资源有限，无法运行完整的 GDB |
| 远程服务器 | 程序运行在远程服务器上 |
| 容器环境 | 程序运行在 Docker 容器中 |
| 交叉编译 | 在 x86 上调试 ARM 程序 |
| 隔离环境 | 生产环境或测试环境的程序调试 |

### 远程调试架构

```
┌─────────────────────────────────────────────────────────┐
│                    调试架构                               │
├─────────────────────────────────────────────────────────┤
│                                                         │
│   本地机器 (Host)              远程机器 (Target)         │
│  ┌──────────────┐            ┌──────────────┐          │
│  │     GDB      │◄──网络──►  │  gdbserver   │          │
│  │  (调试客户端) │            │  (调试服务端) │          │
│  └──────────────┘            └──────────────┘          │
│         │                           │                   │
│         ▼                           ▼                   │
│  ┌──────────────┐            ┌──────────────┐          │
│  │  源代码文件   │            │  被调试程序   │          │
│  │  符号文件     │            │  (目标程序)   │          │
│  └──────────────┘            └──────────────┘          │
│                                                         │
└─────────────────────────────────────────────────────────┘
```

**工作流程：**

1. 在目标机器上启动 gdbserver，监听指定端口
2. GDB 通过网络连接到 gdbserver
3. GDB 发送调试命令（设置断点、单步执行等）
4. gdbserver 在目标机器上执行命令
5. gdbserver 将结果返回给 GDB
6. GDB 显示调试信息

### 网络连接方式

gdbserver 支持两种网络连接方式：

**1. TCP 连接（默认）：**
```bash
# 服务器模式：等待 GDB 连接
gdbserver :1234 ./program

# 客户端模式：主动连接到 GDB
gdbserver --remote :1234
```

**2. 直接串口连接：**
```bash
# 使用串口连接（嵌入式常用）
gdbserver /dev/ttyUSB0 ./program
```

### 远程调试协议

GDB 和 gdbserver 之间使用 GDB Remote Serial Protocol (RSP) 通信：

- 简单的文本协议
- 支持读写内存、寄存器
- 支持断点管理
- 支持单步执行
- 支持线程管理

---

## 常用命令

### gdbserver 命令

```bash
# 启动 gdbserver（服务器模式）
gdbserver :端口 ./program

# 启动 gdbserver 并传递参数
gdbserver :端口 ./program --arg1 --arg2

# 多次连接模式（支持 GDB 断开重连）
gdbserver --multi :端口

# 附加到已运行的进程
gdbserver --attach :端口 进程号

# 直接运行程序
gdbserver :端口 --args ./program arg1 arg2

# 指定工作目录
gdbserver --directory /path/to/work :端口 ./program

# 详细输出
gdbserver --verbose :端口 ./program
```

### GDB 客户端命令

```bash
# 启动 GDB
gdb ./program

# 连接到远程 gdbserver
(gdb) target remote IP:端口

# 连接到本地 gdbserver
(gdb) target remote localhost:1234

# 使用扩展远程模式（支持程序重启）
(gdb) target extended-remote IP:端口

# 远程文件操作
(gdb) remote put 本地文件 远程文件   # 上传文件
(gdb) remote get 远程文件 本地文件   # 下载文件

# 重启远程程序
(gdb) remote restart 进程号

# 断开远程连接
(gdb) disconnect

# 关闭远程连接
(gdb) target off
```

### 远程调试专用命令

```bash
# 查看远程目标信息
(gdb) info target

# 查看远程线程
(gdb) info threads

# 远程内存操作
(gdb) monitor help              # 查看 gdbserver 支持的命令
(gdb) monitor info              # 查看目标信息
(gdb) monitor reset             # 重置目标
(gdb) monitor halt              # 暂停目标
(gdb) monitor step              # 单步执行

# 远程信号处理
(gdb) handle SIGUSR1 nostop noprint pass
```

### 文件传输命令

```bash
# 上传本地文件到远程
(gdb) remote put /local/path/file /remote/path/file

# 下载远程文件到本地
(gdb) remote get /remote/path/file /local/path/file

# 查看远程目录
(gdb) monitor ls /remote/path/
```

---

## 命令解释

| 命令 | 作用 | 常用场景 |
|------|------|----------|
| `gdbserver :端口 ./program` | 启动远程调试服务器 | 在目标机器上启动调试服务 |
| `gdbserver --multi :端口` | 多次连接模式 | 支持 GDB 断开后重连 |
| `target remote IP:端口` | 连接远程 gdbserver | GDB 连接到远程目标 |
| `target extended-remote` | 扩展远程模式 | 支持程序重启和重新连接 |
| `remote put/get` | 远程文件传输 | 上传/下载调试文件 |
| `monitor` | 发送 gdbserver 命令 | 控制目标机器 |
| `disconnect` | 断开远程连接 | 临时断开调试 |
| `info target` | 查看远程目标信息 | 确认连接状态 |

---

## 示例代码

### 示例：远程调试演示程序

```c
// file: remote_demo.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

typedef struct {
    int id;
    char name[64];
    float value;
} DataPacket;

void process_packet(const DataPacket* packet) {
    printf("处理数据包: id=%d, name=%s, value=%.2f\n",
           packet->id, packet->name, packet->value);

    // 模拟数据处理
    if (packet->value > 100.0) {
        printf("警告: 值过大 (%.2f)\n", packet->value);
    }
}

int create_server_socket() {
    int server_fd;
    struct sockaddr_in address;
    int opt = 1;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket 失败");
        return -1;
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT,
                   &opt, sizeof(opt))) {
        perror("setsockopt 失败");
        close(server_fd);
        return -1;
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind 失败");
        close(server_fd);
        return -1;
    }

    if (listen(server_fd, 3) < 0) {
        perror("listen 失败");
        close(server_fd);
        return -1;
    }

    printf("服务器监听端口 %d\n", PORT);
    return server_fd;
}

void handle_client(int client_fd) {
    DataPacket packet;
    ssize_t bytes_read;

    while ((bytes_read = read(client_fd, &packet, sizeof(packet))) > 0) {
        if (bytes_read == sizeof(packet)) {
            process_packet(&packet);

            // 发送响应
            char response[] = "OK";
            write(client_fd, response, strlen(response));
        }
    }

    close(client_fd);
}

int main(int argc, char* argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    printf("=== 远程调试演示程序 ===\n");
    printf("PID: %d\n", getpid());

    server_fd = create_server_socket();
    if (server_fd < 0) {
        return 1;
    }

    printf("等待客户端连接...\n");

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr,
                          &client_len);
        if (client_fd < 0) {
            perror("accept 失败");
            continue;
        }

        printf("客户端连接: %s:%d\n",
               inet_ntoa(client_addr.sin_addr),
               ntohs(client_addr.sin_port));

        handle_client(client_fd);
    }

    close(server_fd);
    return 0;
}
```

### 测试客户端程序

```c
// file: test_client.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080

typedef struct {
    int id;
    char name[64];
    float value;
} DataPacket;

int main() {
    int sock;
    struct sockaddr_in server_addr;
    DataPacket packet;
    char buffer[1024];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket 失败");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("连接失败");
        close(sock);
        return 1;
    }

    // 发送测试数据
    for (int i = 0; i < 5; i++) {
        packet.id = i;
        snprintf(packet.name, sizeof(packet.name), "test_%d", i);
        packet.value = 50.0 + i * 30.0;

        printf("发送数据包 %d: value=%.2f\n", i, packet.value);
        write(sock, &packet, sizeof(packet));

        read(sock, buffer, sizeof(buffer));
        printf("收到响应: %s\n", buffer);

        sleep(1);
    }

    close(sock);
    printf("测试完成\n");
    return 0;
}
```

---

## 实际调试步骤

### 步骤1：准备环境

```bash
# 在远程机器上编译程序
$ gcc -g -o remote_demo remote_demo.c

# 在本地机器上编译客户端（用于测试）
$ gcc -g -o test_client test_client.c

# 确保 gdbserver 已安装
$ which gdbserver
/usr/bin/gdbserver
```

### 步骤2：在远程机器上启动 gdbserver

```bash
# 在远程机器上执行
$ gdbserver :1234 ./remote_demo
Process ./remote_demo created; pid = 12345
Listening on port 1234
```

### 步骤3：在本地机器上连接 GDB

```bash
# 在本地机器上执行
$ gdb ./remote_demo

(gdb) target remote 192.168.1.100:1234
Remote debugging using 192.168.1.100:1234
0x00007ffff7dc10f0 in ?? () from /lib/x86_64-linux-gnu/libc.so.6
```

### 步骤4：开始调试

```gdb
# 查看远程程序状态
(gdb) info threads
  Id   Target Id          Frame
* 1    Thread 0x7ffff7fc1740 (LWP 12345) 0x00007ffff7dc10f0 in ?? ()

# 设置断点
(gdb) break main
Breakpoint 1 at 0x5555555551a0: file remote_demo.c, line 45.

(gdb) break process_packet
Breakpoint 2 at 0x5555555550a0: file remote_demo.c, line 15.

# 继续执行
(gdb) continue
Continuing.

# 等待程序到达断点
Breakpoint 1, main () at remote_demo.c:45
45      printf("=== 远程调试演示程序 ===\n");

# 单步执行
(gdb) next
=== 远程调试演示程序 ===
46      printf("PID: %d\n", getpid());

(gdb) next
PID: 12345
48      server_fd = create_server_socket();
```

### 步骤5：调试网络功能

```gdb
# 在 process_packet 处设置断点
(gdb) break process_packet
Breakpoint 2 at 0x5555555550a0: file remote_demo.c, line 15.

(gdb) continue
Continuing.

# 等待客户端连接并触发断点
Breakpoint 2, process_packet (packet=0x7fffffffe000) at remote_demo.c:15
15      printf("处理数据包: id=%d, name=%s, value=%.2f\n",
16           packet->id, packet->name, packet->value);

# 查看数据包内容
(gdb) print *packet
$1 = {id = 0, name = "test_0", '\000' <repeats 58 times>, value = 50}

(gdb) next
处理数据包: id=0, name=test_0, value=50.00
17      if (packet->value > 100.0) {

# 继续调试
(gdb) continue
```

### 步骤6：使用 extended-remote 模式

```gdb
# 使用扩展远程模式（支持程序重启）
(gdb) target extended-remote 192.168.1.100:1234

# 程序退出后可以重新启动
(gdb) run
```

### 步骤7：远程文件操作

```gdb
# 上传文件到远程
(gdb) remote put /local/data.txt /remote/data.txt

# 下载远程文件
(gdb) remote get /remote/log.txt /local/log.txt

# 使用 monitor 命令控制远程
(gdb) monitor help
```

---

## 常见错误

### 1. 网络连接问题

**问题**：`target remote` 报告 "Connection refused" 或 "Connection timed out"。

**原因**：
- gdbserver 未启动
- 端口未监听
- 防火墙阻止连接
- IP 地址或端口错误

**解决**：
```bash
# 检查 gdbserver 是否运行
$ ps aux | grep gdbserver

# 检查端口是否监听
$ netstat -tlnp | grep 1234
# 或
$ ss -tlnp | grep 1234

# 测试网络连通性
$ telnet 192.168.1.100 1234

# 检查防火墙
$ sudo iptables -L -n | grep 1234
```

### 2. 程序路径错误

**问题**：gdbserver 报告 "No such file or directory"。

**解决**：
```bash
# 使用绝对路径
$ gdbserver :1234 /full/path/to/program

# 或者确保在正确的目录下运行
$ cd /path/to/program/dir
$ gdbserver :1234 ./program
```

### 3. 调试符号缺失

**问题**：GDB 无法显示源代码或变量名。

**解决**：
```bash
# 确保编译时包含调试信息
$ gcc -g -o program program.c

# 检查是否包含调试符号
$ file program
# 应该显示 "not stripped"
```

### 4. GDB 版本不匹配

**问题**：本地 GDB 和远程 gdbserver 版本不兼容。

**解决**：
```bash
# 检查版本
$ gdb --version
$ gdbserver --version

# 使用相同版本的 gdb 和 gdbserver
# 或者使用最新版本
```

### 5. 多线程调试问题

**问题**：远程多线程程序调试时线程信息不正确。

**解决**：
```gdb
# 在 GDB 中启用线程调试
(gdb) set target-async on
(gdb) target remote 192.168.1.100:1234

# 查看线程信息
(gdb) info threads
(gdb) thread apply all bt
```

### 6. 远程程序崩溃

**问题**：远程程序崩溃，GDB 无法捕获信号。

**解决**：
```gdb
# 在 GDB 中设置信号处理
(gdb) handle SIGSEGV stop print

# 使用 core 文件分析
(gdb) generate-core-file

# 或者在远程机器上配置 Core Dump
$ ulimit -c unlimited
```

---

## 本章练习

### 练习1：搭建基本远程调试环境

完成以下任务：
1. 在本地机器上编译一个简单的 C 程序
2. 在本地机器上启动 gdbserver（模拟远程）
3. 使用 GDB 连接到 gdbserver
4. 设置断点、单步执行、查看变量
5. 验证远程调试功能正常

### 练习2：调试网络程序

编写一个简单的 TCP 服务器程序，使用远程调试：
1. 在远程机器上启动 gdbserver 调试服务器
2. 在本地机器上使用 GDB 连接
3. 在网络处理函数中设置断点
4. 使用客户端连接服务器
5. 调试网络数据的接收和处理

### 练习3：远程调试进阶

配置一个支持以下功能的远程调试环境：
1. 使用 `--multi` 模式支持断开重连
2. 使用 `remote put/get` 传输文件
3. 使用 `monitor` 命令控制远程目标
4. 调试多线程远程程序
5. 处理远程程序崩溃并生成 core 文件

---

## 小结

本章介绍了 GDB 远程调试的核心方法。关键要点：

1. **gdbserver**：轻量级远程调试服务器，运行在目标机器上
2. **连接方式**：`target remote IP:端口` 连接远程目标
3. **extended-remote**：支持程序重启和重新连接
4. **文件传输**：`remote put/get` 传输调试文件
5. **monitor 命令**：控制远程 gdbserver 和目标程序

远程调试是调试嵌入式设备、远程服务器、容器环境的必备技能。掌握 gdbserver 的使用，可以大大扩展 GDB 的调试能力。
