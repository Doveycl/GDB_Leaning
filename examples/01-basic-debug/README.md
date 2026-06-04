# 01 - 基础调试示例

## Bug 描述

程序中有一个逻辑 bug：在计算乘法时，错误地调用了 `add` 函数而不是创建一个 `multiply` 函数。这导致第三个运算的输出与预期不符。

**预期输出**:
```
multiply: 10 * 5 = 50
```

**实际输出**:
```
multiply: 10 * 5 = 15
```

## 编译方法

### 使用 GCC 直接编译

```bash
gcc -g -o main main.c
```

### 使用 CMake 编译（推荐）

```bash
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
```

## 运行程序

```bash
# 直接运行
./main

# 或在 build 目录中
./build/main
```

## GDB 调试步骤

### 第 1 步：启动 GDB

```bash
gdb ./main
```

### 第 2 步：设置断点

```gdb
(gdb) break main
```

### 第 3 步：运行程序

```gdb
(gdb) run
```

程序将在 `main` 函数入口处暂停。

### 第 4 步：查看变量

```gdb
(gdb) print x
$1 = 10
(gdb) print y
$2 = 5
```

### 第 5 步：单步执行

```gdb
(gdb) next
(gdb) next
(gdb) next
```

观察每次调用函数后的结果。

### 第 6 步：在可疑位置设置断点

```gdb
(gdb) break main.c:20
(gdb) continue
```

程序将在第 20 行暂停（bug 所在位置）。

### 第 7 步：检查函数调用

```gdb
(gdb) print result
$3 = 15
(gdb) print x + y
$4 = 15
(gdb) print x * y
$5 = 50
```

你会看到 `result` 的值是 15（加法结果），而不是预期的 50（乘法结果）。

### 第 8 步：确认问题

```gdb
(gdb) backtrace
#0  main () at main.c:20
(gdb) print result
```

## 预期输出

```
x = 10, y = 5
add: 10 + 5 = 15
subtract: 10 - 5 = 5
multiply: 10 * 5 = 50
```

## 修复建议

### 方案 1：添加 multiply 函数

```c
int multiply(int a, int b) {
    return a * b;
}
```

然后将 main 函数中的调用改为：
```c
result = multiply(x, y);
printf("multiply: %d * %d = %d\n", x, y, result);
```

### 方案 2：直接内联计算

```c
result = x * y;
printf("multiply: %d * %d = %d\n", x, y, result);
```

## 学习要点

1. **断点设置**: 学习在程序入口和可疑位置设置断点
2. **变量查看**: 使用 `print` 命令查看变量值
3. **单步执行**: 使用 `next` 命令逐步执行代码
4. **问题定位**: 通过对比预期结果和实际结果来定位问题
