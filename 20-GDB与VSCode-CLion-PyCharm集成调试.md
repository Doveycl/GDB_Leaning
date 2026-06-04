# 第20章 GDB 与 VSCode / CLion / PyCharm 集成调试

## 本章目标

通过本章学习，你将掌握：
- VSCode 中配置 GDB 调试的方法
- launch.json 和 tasks.json 的配置技巧
- CLion 的调试原理和配置
- PyCharm C/C++ 扩展的使用方法
- IDE 集成调试与命令行 GDB 的对比

---

## 必备前置知识

在学习本章之前，请确保你已经掌握：

1. **GDB 基础操作**（第1-5章）
2. **VSCode 基础使用**：扩展安装、配置文件
3. **C/C++ 编译过程**：gcc/g++ 编译选项
4. **CMake 基础**：CMakeLists.txt 配置
5. **IDE 调试的基本概念**：断点、变量监视、调用栈

---

## 核心概念

### VSCode + GDB 配置

VSCode 通过 C/C++ 扩展（ms-vscode.cpptools）集成 GDB 调试功能。配置主要涉及两个文件：

- **launch.json**：调试启动配置
- **tasks.json**：构建任务配置

**调试流程：**

```
VSCode
  ├── tasks.json（构建任务）
  │     └── gcc/g++ 编译命令
  └── launch.json（调试配置）
        └── 调用 gdb 进行调试
```

### launch.json 配置

`launch.json` 定义了调试会话的参数：

```json
{
  "version": "0.2.0",
  "configurations": [
    {
      "name": "GDB Debug",
      "type": "cppdbg",
      "request": "launch",
      "program": "${workspaceFolder}/build/program",
      "args": [],
      "stopAtEntry": false,
      "cwd": "${workspaceFolder}",
      "environment": [],
      "externalConsole": false,
      "MIMode": "gdb",
      "miDebuggerPath": "/usr/bin/gdb",
      "setupCommands": [
        {
          "description": "Enable pretty-printing for gdb",
          "text": "-enable-pretty-printing",
          "ignoreFailures": true
        }
      ],
      "preLaunchTask": "build"
    }
  ]
}
```

### tasks.json 配置

`tasks.json` 定义了构建任务：

```json
{
  "version": "2.0.0",
  "tasks": [
    {
      "label": "build",
      "type": "shell",
      "command": "cmake",
      "args": [
        "--build", "${workspaceFolder}/build"
      ],
      "group": {
        "kind": "build",
        "isDefault": true
      },
      "problemMatcher": ["$gcc"]
    }
  ]
}
```

### CMake Tools 扩展

VSCode 的 CMake Tools 扩展提供了更好的 CMake 集成：

1. 自动检测 CMake 项目
2. 配置和构建一键完成
3. 调试时自动使用正确的构建目录
4. 支持多个构建变体

**安装和配置：**
```bash
# 安装扩展
code --install-extension ms-vscode.cmake-tools

# 配置 CMake Tools
# 1. 打开命令面板：Ctrl+Shift+P
# 2. 输入 "CMake: Configure"
# 3. 选择编译器和构建目录
```

### CLion 调试原理

CLion 是 JetBrains 的 C/C++ IDE，内置了 GDB/LLDB 调试器支持：

| 特性 | 说明 |
|------|------|
| 自动配置 | 自动检测 CMake 项目并配置调试 |
| 图形化调试 | 断点、变量、调用栈可视化 |
| 内存查看 | 可视化查看内存内容 |
| 多线程调试 | 图形化线程切换和查看 |
| 表达式求值 | 实时计算表达式值 |

### PyCharm C/C++ 扩展

PyCharm 可以通过 C/C++ 扩展支持 C/C++ 调试：

1. 安装 C/C++ 扩展
2. 配置 GDB 路径
3. 创建 C/C++ 调试配置

---

## 常用配置

### VSCode launch.json 完整配置

```json
{
  "version": "0.2.0",
  "configurations": [
    {
      "name": "GDB Debug",
      "type": "cppdbg",
      "request": "launch",
      "program": "${workspaceFolder}/build/program",
      "args": [],
      "stopAtEntry": false,
      "cwd": "${workspaceFolder}",
      "environment": [],
      "externalConsole": false,
      "MIMode": "gdb",
      "miDebuggerPath": "/usr/bin/gdb",
      "setupCommands": [
        {
          "description": "Enable pretty-printing for gdb",
          "text": "-enable-pretty-printing",
          "ignoreFailures": true
        },
        {
          "description": "Set disassembly flavor to Intel",
          "text": "-gdb-set disassembly-flavor intel",
          "ignoreFailures": true
        }
      ],
      "preLaunchTask": "build"
    },
    {
      "name": "GDB Launch with Args",
      "type": "cppdbg",
      "request": "launch",
      "program": "${workspaceFolder}/build/program",
      "args": ["--input", "test.txt", "--verbose"],
      "stopAtEntry": false,
      "cwd": "${workspaceFolder}",
      "environment": [],
      "externalConsole": false,
      "MIMode": "gdb",
      "miDebuggerPath": "/usr/bin/gdb",
      "preLaunchTask": "build"
    },
    {
      "name": "GDB Attach",
      "type": "cppdbg",
      "request": "attach",
      "program": "${workspaceFolder}/build/program",
      "MIMode": "gdb",
      "miDebuggerPath": "/usr/bin/gdb",
      "setupCommands": [
        {
          "description": "Enable pretty-printing for gdb",
          "text": "-enable-pretty-printing",
          "ignoreFailures": true
        }
      ]
    },
    {
      "name": "GDB Remote Debug",
      "type": "cppdbg",
      "request": "launch",
      "program": "${workspaceFolder}/build/program",
      "MIMode": "gdb",
      "miDebuggerPath": "/usr/bin/gdb",
      "miDebuggerServerAddress": "localhost:1234",
      "setupCommands": [
        {
          "description": "Enable pretty-printing for gdb",
          "text": "-enable-pretty-printing",
          "ignoreFailures": true
        }
      ]
    }
  ]
}
```

### VSCode tasks.json 完整配置

```json
{
  "version": "2.0.0",
  "tasks": [
    {
      "label": "build",
      "type": "shell",
      "command": "cmake",
      "args": [
        "--build", "${workspaceFolder}/build"
      ],
      "group": {
        "kind": "build",
        "isDefault": true
      },
      "problemMatcher": ["$gcc"],
      "detail": "使用 CMake 构建项目"
    },
    {
      "label": "build-debug",
      "type": "shell",
      "command": "cmake",
      "args": [
        "-B", "${workspaceFolder}/build",
        "-S", "${workspaceFolder}",
        "-DCMAKE_BUILD_TYPE=Debug"
      ],
      "group": "build",
      "problemMatcher": ["$gcc"],
      "detail": "配置 Debug 构建"
    },
    {
      "label": "clean",
      "type": "shell",
      "command": "rm",
      "args": [
        "-rf", "${workspaceFolder}/build/*"
      ],
      "group": "build",
      "problemMatcher": [],
      "detail": "清理构建目录"
    },
    {
      "label": "rebuild",
      "type": "shell",
      "command": "bash",
      "args": [
        "-c", "rm -rf ${workspaceFolder}/build/* && cd ${workspaceFolder}/build && cmake -DCMAKE_BUILD_TYPE=Debug .. && cmake --build ."
      ],
      "group": "build",
      "problemMatcher": ["$gcc"],
      "detail": "完全重新构建"
    }
  ]
}
```

### CLion 调试配置

CLion 的调试配置通常不需要手动编写 JSON，而是在 IDE 中图形化配置：

**步骤：**
1. 打开 CMake 项目
2. 等待 CMake 配置完成
3. 点击 Debug 按钮（绿色虫子图标）
4. 选择要调试的目标

**高级配置（.run/debugConfigs/）：**

```xml
<component name="ProjectRunConfigurationManager">
  <configuration default="false" name="Debug" type="CmakeRunConfiguration"
                  factoryName="Application">
    <option name="PROJECT_BUILDS_DIRECTORY" value="$PROJECT_DIR$/cmake-build-debug" />
    <option name="TARGET_NAME" value="debug_demo" />
    <option name="RUN_COMMANDLINE_ARGUMENTS" value="" />
    <option name="WORKING_DIRECTORY" value="$PROJECT_DIR$" />
    <option name="ENV_VARIABLES" />
    <method v="2" />
  </configuration>
</component>
```

---

## 命令解释

| 配置项 | 作用 | 常用场景 |
|--------|------|----------|
| `program` | 要调试的程序路径 | 指定调试目标 |
| `args` | 程序启动参数 | 传递命令行参数 |
| `cwd` | 工作目录 | 程序运行时的当前目录 |
| `MIMode` | 调试器模式（gdb/lldb） | 选择调试器 |
| `miDebuggerPath` | 调试器路径 | 指定 GDB 位置 |
| `miDebuggerServerAddress` | 远程调试地址 | 远程调试 |
| `preLaunchTask` | 调试前执行的任务 | 自动构建 |
| `setupCommands` | 调试器初始化命令 | 配置调试器选项 |
| `externalConsole` | 使用外部终端 | 需要用户输入时 |

---

## 示例代码

### 示例：VSCode 调试配置演示

```c
// file: demo.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    float score;
} Student;

void print_student(const Student* s) {
    printf("姓名: %s, 年龄: %d, 分数: %.1f\n",
           s->name, s->age, s->score);
}

Student* create_student(const char* name, int age, float score) {
    Student* s = malloc(sizeof(Student));
    if (s == NULL) {
        return NULL;
    }
    strncpy(s->name, name, sizeof(s->name) - 1);
    s->name[sizeof(s->name) - 1] = '\0';
    s->age = age;
    s->score = score;
    return s;
}

void process_array(int* arr, int size) {
    int sum = 0;
    int max = arr[0];
    int min = arr[0];

    for (int i = 0; i < size; i++) {
        sum += arr[i];
        if (arr[i] > max) max = arr[i];
        if (arr[i] < min) min = arr[i];
    }

    printf("数组统计: sum=%d, max=%d, min=%d, avg=%.2f\n",
           sum, max, min, (float)sum / size);
}

int main(int argc, char* argv[]) {
    printf("程序启动\n");
    printf("参数数量: %d\n", argc);

    for (int i = 0; i < argc; i++) {
        printf("argv[%d] = %s\n", i, argv[i]);
    }

    // 测试学生结构
    Student* s1 = create_student("张三", 20, 95.5);
    Student* s2 = create_student("李四", 21, 88.0);
    Student* s3 = create_student("王五", 19, 92.3);

    if (s1) print_student(s1);
    if (s2) print_student(s2);
    if (s3) print_student(s3);

    // 测试数组处理
    int arr[] = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3};
    int size = sizeof(arr) / sizeof(arr[0]);
    process_array(arr, size);

    // 清理
    free(s1);
    free(s2);
    free(s3);

    printf("程序结束\n");
    return 0;
}
```

---

## 实际调试步骤

### 步骤1：创建 VSCode 配置文件

**在项目根目录创建 `.vscode` 文件夹：**

```bash
mkdir -p .vscode
```

**创建 `.vscode/tasks.json`：**

```json
{
  "version": "2.0.0",
  "tasks": [
    {
      "label": "build-debug",
      "type": "shell",
      "command": "mkdir -p build && cd build && cmake -DCMAKE_BUILD_TYPE=Debug .. && cmake --build .",
      "group": {
        "kind": "build",
        "isDefault": true
      },
      "problemMatcher": ["$gcc"],
      "detail": "构建 Debug 版本"
    }
  ]
}
```

**创建 `.vscode/launch.json`：**

```json
{
  "version": "0.2.0",
  "configurations": [
    {
      "name": "Debug Demo",
      "type": "cppdbg",
      "request": "launch",
      "program": "${workspaceFolder}/build/demo",
      "args": ["--test", "hello"],
      "stopAtEntry": false,
      "cwd": "${workspaceFolder}",
      "environment": [],
      "externalConsole": false,
      "MIMode": "gdb",
      "miDebuggerPath": "/usr/bin/gdb",
      "setupCommands": [
        {
          "description": "Enable pretty-printing for gdb",
          "text": "-enable-pretty-printing",
          "ignoreFailures": true
        }
      ],
      "preLaunchTask": "build-debug"
    }
  ]
}
```

### 步骤2：配置 CMake 项目

```bash
# 创建 CMakeLists.txt
cat > CMakeLists.txt << 'EOF'
cmake_minimum_required(VERSION 3.10)
project(IDE_Demo C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS_DEBUG "-g -O0 -Wall")

add_executable(demo demo.c)
EOF
```

### 步骤3：启动调试

1. 打开 VSCode
2. 打开项目文件夹
3. 按 F5 启动调试
4. 或者点击运行菜单 -> 启动调试

### 步骤4：调试操作

在 VSCode 中调试时：

1. **设置断点**：点击代码行号左侧
2. **查看变量**：在左侧 Variables 面板查看
3. **单步执行**：使用顶部工具栏或快捷键
   - F10：Step Over（单步跳过）
   - F11：Step Into（单步进入）
   - Shift+F11：Step Out（单步跳出）
4. **查看调用栈**：在左侧 Call Stack 面板查看
5. **条件断点**：右键断点 -> Edit Breakpoint

### 步骤5：CLion 调试配置

1. 打开 CLion
2. File -> Open -> 选择项目目录
3. 等待 CMake 配置完成
4. 点击 Debug 按钮（绿色虫子图标）
5. 选择要调试的目标

### 步骤6：PyCharm 调试配置

1. 安装 C/C++ 扩展
2. File -> Open -> 选择项目目录
3. 配置 GDB 路径：Settings -> Build -> Toolchains
4. 创建调试配置：Run -> Edit Configurations
5. 选择 C/C++ Application
6. 指定可执行文件路径
7. 点击 Debug 按钮

---

## 常见错误

### 1. 调试器路径错误

**问题**：VSCode 报告 "Unable to start debugging. GDB not found."

**解决**：
```json
// 检查 GDB 路径
"miDebuggerPath": "/usr/bin/gdb"

// 或者使用 which gdb 查找正确路径
$ which gdb
/usr/bin/gdb
```

### 2. 程序路径错误

**问题**：VSCode 报告 "Program path does not exist."

**解决**：
```json
// 确保程序路径正确
"program": "${workspaceFolder}/build/demo"

// 检查程序是否存在
$ ls -la build/demo
```

### 3. 构建任务未执行

**问题**：调试启动前没有自动构建。

**解决**：
```json
// 确保配置了 preLaunchTask
"preLaunchTask": "build-debug"

// 检查 tasks.json 中的任务名称是否匹配
```

### 4. 调试符号缺失

**问题**：断点不触发或变量无法查看。

**解决**：
```bash
# 确保使用 Debug 模式编译
cmake -DCMAKE_BUILD_TYPE=Debug ..

# 检查程序是否包含调试符号
file build/demo
# 应该显示 "not stripped"
```

### 5. 环境变量问题

**问题**：程序需要特定的环境变量才能运行。

**解决**：
```json
// 在 launch.json 中设置环境变量
"environment": [
  {
    "name": "LD_LIBRARY_PATH",
    "value": "/path/to/libs"
  },
  {
    "name": "HOME",
    "value": "/tmp"
  }
]
```

### 6. 多线程调试问题

**问题**：多线程程序调试时线程信息不显示。

**解决**：
```json
// 在 setupCommands 中启用 pretty-printing
"setupCommands": [
  {
    "description": "Enable pretty-printing for gdb",
    "text": "-enable-pretty-printing",
    "ignoreFailures": true
  }
]
```

---

## 本章练习

### 练习1：配置 VSCode 调试环境

创建一个 CMake 项目，配置 VSCode 调试环境：
1. 创建 `CMakeLists.txt`、源文件
2. 配置 `tasks.json`（构建任务）
3. 配置 `launch.json`（调试配置）
4. 测试调试功能：断点、单步、变量查看
5. 配置条件断点和日志点

### 练习2：对比不同 IDE 的调试体验

使用同一个项目，在以下 IDE 中配置调试：
1. VSCode + GDB
2. CLion
3. 记录每个 IDE 的：
   - 配置步骤
   - 调试功能
   - 优缺点

### 练习3：高级调试配置

配置一个支持以下功能的 VSCode 调试环境：
1. 调试前自动构建
2. 支持传递命令行参数
3. 支持环境变量设置
4. 支持远程调试
5. 支持多程序同时调试

---

## 小结

本章介绍了 IDE 集成调试的配置方法。关键要点：

1. **VSCode 配置**：`launch.json` 和 `tasks.json` 是核心配置文件
2. **CLion**：内置 GDB 支持，图形化配置更简单
3. **PyCharm**：通过 C/C++ 扩展支持 C/C++ 调试
4. **调试符号**：确保使用 Debug 模式编译
5. **自动构建**：使用 `preLaunchTask` 实现调试前自动构建

IDE 集成调试大大提高了调试效率，特别适合日常开发。掌握 IDE 调试配置后，可以更专注于问题本身，而不是调试工具的使用。
