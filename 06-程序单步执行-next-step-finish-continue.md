# 第六章：程序单步执行 - next / step / finish / continue

## 本章目标

通过本章的学习，您将能够：
- 熟练使用 GDB 的执行控制命令
- 准确区分 next 和 step 的不同行为
- 掌握 finish、until、return 等命令的使用场景
- 学会使用 call 命令在调试过程中调用函数

---

## 必备前置知识

在学习本章之前，您需要具备以下知识：
1. 已经掌握第五章的断点设置方法
2. 了解程序的基本执行流程
3. 理解函数调用和返回的概念
4. 了解 C 语言的函数调用机制

---

## 核心概念

### 继续执行 vs 单步执行

- **继续执行**：程序从当前位置一直运行，直到遇到下一个断点或程序结束
- **单步执行**：每次只执行一行代码，让程序员可以逐行观察程序行为

### next vs step 的区别

这是初学者最容易混淆的两个命令：

| 命令 | 行为 | 使用场景 |
|------|------|----------|
| `next` | 执行当前行，如果当前行是函数调用，则直接执行完整个函数 | 不想深入函数内部细节 |
| `step` | 执行当前行，如果当前行是函数调用，则进入函数内部 | 需要跟踪函数执行细节 |

### finish 的作用

`finish` 命令会继续执行直到当前函数返回。当您使用 `step` 进入了一个函数，但发现不需要继续跟踪时，可以使用 `finish` 快速返回。

### until 的作用

`until` 命令可以指定运行到某一特定位置。它在循环结构中特别有用，可以快速跳过循环的多次迭代。

---

## 常用命令详解

### continue / c - 继续执行

```bash
# 继续执行程序，直到遇到下一个断点或程序结束
continue
c

# 继续执行指定次数
continue 次数
continue 100    # 继续执行100次（如果有100个断点被忽略）
```

### next / n - 单步执行（不进入函数）

```bash
# 执行当前行，如果是函数调用则不进入
next
n

# 连续执行多步
next 5
n 5
```

### step / s - 单步执行（进入函数）

```bash
# 执行当前行，如果是函数调用则进入
step
s

# 连续执行多步
step 5
s 5
```

### finish - 执行到当前函数返回

```bash
# 继续执行直到当前函数返回
finish

# 该命令会显示函数的返回值
```

### until - 执行到指定位置

```bash
# 执行到指定行号
until 行号
until 50

# 执行到当前行的下一行（相当于跳过循环的一次迭代）
until
```

### return - 提前返回

```bash
# 立即从当前函数返回，不执行剩余代码
return

# 可以指定返回值
return 表达式
return 0
```

### call - 调用函数

```bash
# 在当前上下文中调用函数
call 函数名(参数)
call printf("Hello\n")
call factorial(5)

# 该命令会执行函数并显示返回值，但不会改变程序的后续执行流程
```

---

## 示例代码

创建文件 `step_demo.c`：

```c
#include <stdio.h>
#include <stdlib.h>

// 简单的加法函数
int add(int a, int b) {
    int result = a + b;
    return result;
}

// 乘法函数（调用加法函数）
int multiply(int a, int b) {
    int result = 0;
    for (int i = 0; i < b; i++) {
        result = add(result, a);
    }
    return result;
}

// 计算斐波那契数列
long fibonacci(int n) {
    if (n <= 0) {
        return 0;
    }
    if (n == 1) {
        return 1;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// 打印数组
void print_array(int arr[], int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d", arr[i]);
        if (i < size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

// 排序函数（冒泡排序）
void bubble_sort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // 交换元素
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    printf("=== 单步执行演示 ===\n\n");
    
    // 演示1：简单函数调用
    int x = 5, y = 3;
    int sum = add(x, y);
    printf("%d + %d = %d\n", x, y, sum);
    
    // 演示2：循环中的函数调用
    int product = multiply(4, 3);
    printf("%d * %d = %d\n", 4, 3, product);
    
    // 演示3：递归函数
    printf("\n斐波那契数列前10项：");
    for (int i = 0; i < 10; i++) {
        printf("%ld ", fibonacci(i));
    }
    printf("\n");
    
    // 演示4：数组操作
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int size = sizeof(arr) / sizeof(arr[0]);
    
    printf("\n排序前：");
    print_array(arr, size);
    
    bubble_sort(arr, size);
    
    printf("排序后：");
    print_array(arr, size);
    
    return 0;
}
```

---

## 实际调试步骤

### 步骤1：编译和启动

```bash
gcc -g -o step_demo step_demo.c
gdb ./step_demo
```

### 步骤2：演示 next 和 step 的区别

```bash
(gdb) break main
(gdb) run

# 此时停在 main 函数第一行
(gdb) print sum
No symbol "sum" in current context.

# 使用 next 执行一行（跳过 printf）
(gdb) next
31      int sum = add(x, y);

# 使用 step 进入 add 函数
(gdb) step
6       int result = a + b;

# 现在在 add 函数内部，使用 finish 返回
(gdb) finish
Run till exit from #0  add (a=5, b=3) at step_demo.c:6
0x0000000000401207 in main () at step_demo.c:32
32      printf("%d + %d = %d\n", x, y, sum);

# 返回值显示在结果中
Value returned is $1 = 8
```

### 步骤3：演示 next 在循环中的行为

```bash
(gdb) break 75
(gdb) run

# 停在 bubble_sort 函数调用处
(gdb) next
76      printf("排序后：");

# 注意：next 会执行完整个 bubble_sort 函数
```

### 步骤4：演示 step 进入循环

```bash
(gdb) break bubble_sort
(gdb) run

# 进入 bubble_sort 函数
(gdb) step
58      for (int i = 0; i < size - 1; i++) {

# 继续单步
(gdb) step
59          for (int j = 0; j < size - i - 1; j++) {

# 使用 until 跳过外层循环的多次迭代
(gdb) until 58
58      for (int i = 0; i < size - 1; i++) {
```

### 步骤5：演示 finish 命令

```bash
(gdb) break fibonacci
(gdb) run

# 进入 fibonacci 函数
(gdb) step
40      if (n <= 0) {

# 使用 finish 快速返回
(gdb) finish
Run till exit from #0  fibonacci (n=10) at step_demo.c:40
0x0000000000401256 in main () at step_demo.c:51
51          printf("%ld ", fibonacci(i));
```

### 步骤6：演示 return 命令

```bash
(gdb) break 70
(gdb) run

# 在 bubble_sort 函数中间
(gdb) break bubble_sort
(gdb) run
(gdb) step  # 进入函数

# 立即返回，不执行排序
(gdb) return
```

### 步骤7：演示 call 命令

```bash
(gdb) break 32
(gdb) run

# 此时在 printf 之前
(gdb) call add(10, 20)
$1 = 30

# 检查返回值
(gdb) print sum
$2 = 8

# call 不会改变程序状态，只是执行函数并返回结果
```

### 步骤8：演示 continue 和断点配合

```bash
(gdb) break 48
(gdb) break 51
(gdb) run

# 第一次停止
(gdb) info breakpoints
Num     Type           Disp Enb Address            What
1       breakpoint     keep y   0x0000000000401236 in main at step_demo.c:48
2       breakpoint     keep y   0x0000000000401246 in main at step_demo.c:51

# continue 到下一个断点
(gdb) continue
Continuing.

Breakpoint 2, main () at step_demo.c:51
51          printf("%ld ", fibonacci(i));

# continue 可以指定跳过的断点次数
(gdb) continue 3
```

---

## 常见错误

### 错误1：step 和 next 混淆

```bash
# 情况：想要跟踪函数内部，却使用了 next
(gdb) next
# 结果：直接执行完整个函数，没有看到内部细节

# 正确：应该使用 step
(gdb) step
```

**解决方案**：记住口诀 - "step 进入，next 跳过"

### 错误2：在没有返回值的函数中使用 finish

```bash
# void 函数中使用 finish
(gdb) finish
Run till exit from #0  print_array (...) at step_demo.c:46
# 虽然不会报错，但不会显示返回值
```

**解决方案**：这是正常行为，finish 在 void 函数中依然有效，只是没有返回值显示。

### 错误3：无限循环中使用 next

```bash
# 如果代码有无限循环
while(1) {
    // ...
}

# 使用 next 会一直循环，永远无法停止
# 解决：按 Ctrl+C 中断程序
```

### 错误4：在循环中错误使用 until

```bash
# 错误：指定的行号不在当前循环中
(gdb) until 100
# 可能导致程序运行到很远的地方

# 正确：确保 until 的目标行在逻辑上可达
```

---

## 本章练习

### 练习1：next 和 step 对比

编写一个包含三层嵌套函数调用的程序（A 调用 B，B 调用 C）。使用 GDB 分别演示：
1. 使用 `step` 逐层进入函数
2. 使用 `next` 跳过函数调用
3. 使用 `finish` 从内层函数返回

### 练习2：until 命令应用

编写一个包含 for 循环（循环100次）的程序，在循环中设置断点，然后使用：
1. `next` 命令观察前几次迭代
2. `until` 命令跳到循环末尾
3. `continue` 命令继续执行

### 练习3：综合练习

编写一个程序，包含：
- 一个递归函数（如阶乘）
- 一个循环函数
- 主函数调用上述函数

任务：
1. 使用 `step` 追踪递归函数的执行
2. 使用 `finish` 从递归的某一层返回
3. 使用 `return` 提前终止函数执行
4. 使用 `call` 在调试过程中调用函数并观察结果

---

## 小结

本章我们学习了 GDB 中控制程序执行的核心命令：

| 命令 | 功能 | 使用场景 |
|------|------|----------|
| `continue` | 继续执行到下一个断点 | 跳过不需要调试的代码段 |
| `next` | 单步执行，不进入函数 | 快速执行当前函数 |
| `step` | 单步执行，进入函数 | 需要跟踪函数内部细节 |
| `finish` | 执行到当前函数返回 | 从函数内部快速退出 |
| `until` | 执行到指定位置 | 跳过循环的多次迭代 |
| `return` | 立即返回 | 终止当前函数执行 |
| `call` | 调用函数 | 在调试中执行函数 |

掌握这些命令的正确使用时机，可以让您的调试效率大幅提升。记住：**step 进入，next 跳过，finish 返回，continue 继续**。

在下一章中，我们将学习如何查看和修改程序中的变量、内存和寄存器值。
