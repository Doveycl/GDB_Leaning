# 06 - 多文件项目调试示例

## Bug 描述

本示例演示了如何调试一个由多个源文件组成的 CMake 项目。项目包含两个工具库：
- `math_utils`: 数学函数库（加、减、乘、除）
- `string_utils`: 字符串处理库（大小写转换、长度计算）

**潜在问题**:
1. `divide` 函数在除零时返回 0，可能不是最佳的错误处理方式
2. 字符串函数没有空指针检查
3. 需要调试跨文件的函数调用

## 项目结构

```
06-cmake-project-debug/
├── CMakeLists.txt
├── src/
│   ├── main.c
│   ├── math_utils.h
│   ├── math_utils.c
│   ├── string_utils.h
│   └── string_utils.c
└── README.md
```

## 编译方法

### 使用 GCC 直接编译

```bash
gcc -g -o main src/main.c src/math_utils.c src/string_utils.c -Isrc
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
./main
```

**输出**:
```
Testing math functions:
add(5, 3) = 8
multiply(5, 3) = 15

Testing string functions:
Original: Hello, World!
Uppercase: HELLO, WORLD!
```

## GDB 调试步骤

### 第 1 步：启动 GDB

```bash
gdb ./main
```

### 第 2 步：设置断点

```gdb
(gdb) break main
(gdb) run
```

### 第 3 步：单步执行

```gdb
(gdb) next
(gdb) next
(gdb) print add(5, 3)
$1 = 8
```

### 第 4 步：进入函数内部调试

```gdb
(gdb) break math_utils.c:5
(gdb) continue
(gdb) print a
$2 = 5
(gdb) print b
$3 = 3
(gdb) finish
Run till exit from #0  add (a=5, b=3) at math_utils.c:5
0x00005555555551c9 in main () at src/main.c:8
(gdb) print result
$4 = 8
```

### 第 5 步：调试字符串函数

```gdb
(gdb) break string_utils.c:4
(gdb) continue
(gdb) print str
$5 = 0x7fffffffe060 "Hello, World!"
(gdb) next
(gdb) print *str
$6 = 72 'H'
(gdb) next
(gdb) print *str
$7 = 104 'h'
```

### 第 6 步：查看所有源文件

```gdb
(gdb) info sources
```

### 第 7 步：查看函数列表

```gdb
(gdb) info functions
```

### 第 8 步：跨文件断点

```gdb
(gdb) break to_uppercase
(gdb) run
(gdb) backtrace
```

## 预期输出

```
Testing math functions:
add(5, 3) = 8
multiply(5, 3) = 15

Testing string functions:
Original: Hello, World!
Uppercase: HELLO, WORLD!
```

## 修复建议

### 1. 改进 divide 函数的错误处理

```c
int divide(int a, int b, int *result) {
    if (b == 0) {
        return -1;  // 返回错误码
    }
    *result = a / b;
    return 0;  // 成功
}

// 使用方式
int result;
if (divide(10, 0, &result) == -1) {
    printf("Error: Division by zero\n");
}
```

### 2. 添加空指针检查

```c
void to_uppercase(char *str) {
    if (str == NULL) {
        return;
    }
    while (*str) {
        if (*str >= 'a' && *str <= 'z') {
            *str -= 32;
        }
        str++;
    }
}
```

### 3. 使用更安全的字符串处理

```c
void to_uppercase_safe(char *str, size_t size) {
    if (str == NULL || size == 0) {
        return;
    }
    for (size_t i = 0; i < size && str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] -= 32;
        }
    }
}
```

### 4. 使用静态库

修改 CMakeLists.txt 以创建库：

```cmake
# 创建数学库
add_library(math_lib STATIC src/math_utils.c)
target_include_directories(math_lib PUBLIC src)

# 创建字符串库
add_library(string_lib STATIC src/string_utils.c)
target_include_directories(string_lib PUBLIC src)

# 链接库
add_executable(main src/main.c)
target_link_libraries(main math_lib string_lib)
```

## 学习要点

1. **多文件调试**: 学习调试包含多个源文件的项目
2. **断点管理**: 在不同源文件中设置断点
3. **函数追踪**: 跨文件追踪函数调用
4. **CMake 集成**: 理解 CMake 项目的调试方法
5. **库调试**: 学习调试静态库和动态库
