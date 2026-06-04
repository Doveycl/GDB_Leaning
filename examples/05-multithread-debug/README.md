# 05 - 多线程调试示例

## Bug 描述

本示例包含两个多线程相关的调试场景：

### 1. 多线程计数器
演示了多个线程同时操作共享变量的情况，使用 `std::atomic` 和 `std::mutex` 进行同步。

### 2. 死锁（Deadlock）
`buggy_function` 中故意制造了一个死锁条件：两个线程以不同的顺序获取两个互斥锁。

**死锁条件**:
```cpp
void buggy_function() {
    static std::mutex mutex1;
    static std::mutex mutex2;

    std::lock_guard<std::mutex> lock1(mutex1);
    std::lock_guard<std::mutex> lock2(mutex2);  // 如果另一个线程持有 mutex2，就会死锁
}
```

**注意**: 死锁函数已被注释掉，取消注释会导致程序挂起。

## 编译方法

### 使用 G++ 直接编译

```bash
g++ -g -o main main.cpp -std=c++11 -pthread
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

**输出**（正常情况）:
```
Starting multithreaded program...
Thread 0 iteration 0
Thread 1 iteration 0
Thread 2 iteration 0
Thread 3 iteration 0
...
Final counter: 20000
```

**输出**（如果取消注释 `buggy_function()`）:
```
Starting multithreaded program...
...
Acquired both locks
```
（程序会挂起，因为死锁）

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

### 第 3 步：查看线程信息

```gdb
(gdb) info threads
  Id   Target Id          Frame
* 1    Thread 0x7ffff7fc1780 (LWP 12345) "main" main () at main.cpp:30
```

### 第 4 步：运行程序后查看线程

```gdb
(gdb) next
(gdb) next
(gdb) info threads
  Id   Target Id          Frame
  1    Thread 0x7ffff7fc1780 (LWP 12345) "main" main () at main.cpp:33
  2    Thread 0x7ffff77bb700 (LWP 12346) "main" pthread_cond_wait@@GLIBC_2.3.2 () at ../sysdeps/unix/sysv/linux/x86_64/pthread.S:86
  3    Thread 0x7ffff6ffa700 (LWP 12347) "main" pthread_cond_wait@@GLIBC_2.3.2 () at ../sysdeps/unix/sysv/linux/x86_64/pthread.S:86
  4    Thread 0x7ffff67f9700 (LWP 12348) "main" pthread_cond_wait@@GLIBC_2.3.2 () at ../sysdeps/unix/sysv/linux/x86_64/pthread.S:86
  5    Thread 0x7ffff5ff8700 (LWP 12349) "main" pthread_cond_wait@@GLIBC_2.3.2 () at ../sysdeps/unix/sysv/linux/x86_64/pthread.S:86
```

### 第 5 步：切换到特定线程

```gdb
(gdb) thread 2
[Switching to thread 2 (Thread 0x7ffff77bb700 (LWP 12346))]
#0  pthread_cond_wait@@GLIBC_2.3.2 () at ../sysdeps/unix/sysv/linux/x86_64/pthread.S:86
86	../sysdeps/unix/sysv/linux/x86_64/pthread.S: No such file or directory.
```

### 第 6 步：查看线程的调用栈

```gdb
(gdb) bt
#0  pthread_cond_wait@@GLIBC_2.3.2 () at ../sysdeps/unix/sysv/linux/x86_64/pthread.S:86
#1  0x00007ffff7bc2993 in __gthread_cond_wait () at /usr/include/x86_64-linux-gnu/c++/7/bits/gthr-default.h:864
#2  std::condition_variable::wait () at /usr/include/x86_64-linux-gnu/c++/7/bits/std_mutex.h:433
#3  0x0000555555556a8a in std::thread::join() ()
#4  0x00005555555554a1 in main () at main.cpp:36
```

### 第 7 步：查看所有线程的调用栈

```gdb
(gdb) thread apply all bt
```

### 第 8 步：调试死锁（如果取消注释 `buggy_function`）

```gdb
(gdb) break buggy_function
(gdb) run
(gdb) next
(gdb) next
(gdb) info threads
```

你会看到线程卡在获取锁的位置。

### 第 9 步：设置线程特定断点

```gdb
(gdb) thread 2
(gdb) break increment
(gdb) continue
```

## 预期输出

```
Starting multithreaded program...
Thread 0 iteration 0
Thread 1 iteration 0
Thread 2 iteration 0
Thread 3 iteration 0
Thread 0 iteration 1000
Thread 1 iteration 1000
Thread 2 iteration 1000
Thread 3 iteration 1000
Thread 0 iteration 2000
Thread 1 iteration 2000
Thread 2 iteration 2000
Thread 3 iteration 2000
Thread 0 iteration 3000
Thread 1 iteration 3000
Thread 2 iteration 3000
Thread 3 iteration 3000
Thread 0 iteration 4000
Thread 1 iteration 4000
Thread 2 iteration 4000
Thread 3 iteration 4000
Final counter: 20000
```

## 修复建议

### 1. 修复死锁

使用 `std::lock` 同时获取多个锁，避免死锁：

```cpp
void buggy_function() {
    static std::mutex mutex1;
    static std::mutex mutex2;

    // 使用 std::lock 同时获取两个锁，避免死锁
    std::lock(mutex1, mutex2);
    std::lock_guard<std::mutex> lock1(mutex1, std::adopt_lock);
    std::lock_guard<std::mutex> lock2(mutex2, std::adopt_lock);

    std::cout << "Acquired both locks" << std::endl;
}
```

### 2. 或使用固定的锁顺序

```cpp
void buggy_function() {
    static std::mutex mutex1;
    static std::mutex mutex2;

    // 始终以相同的顺序获取锁
    std::lock_guard<std::mutex> lock1(mutex1);
    std::lock_guard<std::mutex> lock2(mutex2);

    std::cout << "Acquired both locks" << std::endl;
}
```

### 3. 使用 `std::scoped_lock`（C++17）

```cpp
void buggy_function() {
    static std::mutex mutex1;
    static std::mutex mutex2;

    // C++17: 自动处理锁顺序
    std::scoped_lock lock(mutex1, mutex2);

    std::cout << "Acquired both locks" << std::endl;
}
```

## 学习要点

1. **线程查看**: 使用 `info threads` 查看所有线程
2. **线程切换**: 使用 `thread` 命令切换到特定线程
3. **调用栈分析**: 使用 `bt` 查看线程的调用栈
4. **死锁调试**: 学习识别和调试死锁条件
5. **同步机制**: 理解互斥锁和条件变量的使用
