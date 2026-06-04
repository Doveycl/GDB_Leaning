# 第22章 嵌入式 GDB 调试基础

## 本章目标

通过本章学习，你将掌握：
- 交叉编译的基本概念和配置方法
- 交叉 GDB 的使用方法
- OpenOCD 的基本概念和配置
- JTAG/SWD 调试接口的工作原理
- 嵌入式调试的基本流程和常见问题

---

## 必备前置知识

在学习本章之前，请确保你已经掌握：

1. **GDB 基础操作**（第1-5章）
2. **GDB 远程调试**（第21章）
3. **Linux 命令行基础**
4. **基本的硬件概念**：MCU、ARM、寄存器
5. **串口通信基础**：波特率、数据位、停止位

---

## 核心概念

### 交叉编译

交叉编译是指在一个平台上编译出可以在另一个平台上运行的程序。例如，在 x86 Linux 上编译 ARM 程序。

**为什么需要交叉编译？**

| 场景 | 说明 |
|------|------|
| 嵌入式开发 | 目标设备资源有限，无法运行编译器 |
| 跨平台开发 | 在 PC 上开发，目标是嵌入式设备 |
| 系统移植 | 为新平台编译操作系统和工具链 |

**交叉编译工具链命名规则：**

```
arch-vendor-os-compiler
例如：
arm-linux-gnueabihf-gcc    # ARM Linux GNU EABI HF GCC
aarch64-linux-gnu-gcc      # AArch64 Linux GNU GCC
riscv32-unknown-elf-gcc    # RISC-V 32位 ELF GCC
```

### 交叉 GDB

交叉 GDB 是运行在主机上，但调试目标机器（如 ARM）程序的 GDB。

**与普通 GDB 的区别：**

| 特性 | 普通 GDB | 交叉 GDB |
|------|----------|----------|
| 运行平台 | 与目标相同 | 在主机上运行 |
| 调试目标 | 本地程序 | 远程程序 |
| 架构支持 | 主机架构 | 目标架构 |
| 调试符号 | 本地格式 | 目标架构格式 |

### OpenOCD 基本概念

OpenOCD（Open On-Chip Debugger）是一个开源的片上调试器，支持多种调试接口和目标芯片。

**OpenOCD 的作用：**

```
┌─────────────────────────────────────────────────────────┐
│                    OpenOCD 架构                          │
├─────────────────────────────────────────────────────────┤
│                                                         │
│   主机 (Host)                目标设备 (Target)          │
│  ┌──────────────┐            ┌──────────────┐          │
│  │     GDB      │            │   MCU/SoC    │          │
│  │  (调试客户端) │            │  (被调试程序) │          │
│  └──────┬───────┘            └──────▲───────┘          │
│         │                           │                   │
│         ▼                           │                   │
│  ┌──────────────┐            ┌──────┴───────┐          │
│  │   OpenOCD    │◄──USB/串口─►│   调试探针   │          │
│  │  (调试服务器) │            │  (JTAG/SWD)  │          │
│  └──────────────┘            └──────────────┘          │
│                                                         │
└─────────────────────────────────────────────────────────┘
```

**OpenOCD 支持的调试接口：**

| 接口 | 说明 | 特点 |
|------|------|------|
| JTAG | Joint Test Action Group | 标准调试接口，4线制 |
| SWD | Serial Wire Debug | ARM 专用，2线制，更少引脚 |
| SPI | Serial Peripheral Interface | 某些芯片支持 |

### JTAG/SWD 调试

**JTAG 接口：**

```
JTAG 信号：
  TDI  - Test Data In（测试数据输入）
  TDO  - Test Data Out（测试数据输出）
  TCK  - Test Clock（测试时钟）
  TMS  - Test Mode Select（测试模式选择）
  TRST - Test Reset（测试复位，可选）
```

**SWD 接口：**

```
SWD 信号：
  SWDIO - Serial Wire Debug I/O（数据线）
  SWCLK - Serial Wire Debug Clock（时钟线）
  SWO   - Serial Wire Output（可选，用于跟踪输出）
```

**JTAG vs SWD 对比：**

| 特性 | JTAG | SWD |
|------|------|-----|
| 线数 | 4-5线 | 2-3线 |
| 速度 | 较快 | 较快 |
| 引脚占用 | 较多 | 较少 |
| 支持芯片 | 广泛 | ARM 专用 |
| 调试功能 | 完整 | 完整 |

---

## 常用工具

### 交叉编译器

```bash
# ARM 32位
arm-linux-gnueabihf-gcc
arm-linux-gnueabihf-g++

# ARM 64位 (AArch64)
aarch64-linux-gnu-gcc
aarch64-linux-gnu-g++

# RISC-V 32位
riscv32-unknown-elf-gcc

# 检查交叉编译器
$ arm-linux-gnueabihf-gcc --version
```

### 交叉 GDB

```bash
# ARM 交叉 GDB
arm-linux-gnueabihf-gdb

# AArch64 交叉 GDB
aarch64-linux-gnu-gdb

# 多架构 GDB（推荐）
gdb-multiarch

# 检查 GDB 支持的架构
(gdb) set architecture
```

### OpenOCD

```bash
# 安装 OpenOCD
$ sudo apt-get install openocd

# 检查版本
$ openocd --version

# 检查支持的调试器和目标
$ openocd -c "interface_list" -c "target_list"
```

### 调试探针

| 探针 | 接口 | 特点 |
|------|------|------|
| ST-Link | SWD/JTAG | STM32 官方，便宜 |
| J-Link | SWD/JTAG | SEGGER，功能强大 |
| CMSIS-DAP | SWD/JTAG | 开源，USB-HID |
| FT232H | JTAG | 基于 FTDI 芯片 |

---

## 常用命令

### 交叉编译命令

```bash
# 使用交叉编译器编译
$ arm-linux-gnueabihf-gcc -g -o program program.c

# 使用 CMake 交叉编译
$ cmake -DCMAKE_TOOLCHAIN_FILE=toolchain.cmake ..

# toolchain.cmake 示例
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_C_COMPILER arm-linux-gnueabihf-gcc)
set(CMAKE_CXX_COMPILER arm-linux-gnueabihf-g++)
```

### 交叉 GDB 命令

```bash
# 启动交叉 GDB
$ gdb-multiarch ./program

# 或使用特定架构的 GDB
$ arm-linux-gnueabihf-gdb ./program

# 设置目标架构（如果 GDB 没有自动检测）
(gdb) set architecture arm
(gdb) set architecture aarch64

# 连接到 OpenOCD
(gdb) target remote :3333

# 连接到 gdbserver
(gdb) target remote :1234
```

### OpenOCD 命令

```bash
# 启动 OpenOCD
$ openocd -f interface/stlink.cfg -f target/stm32f4x.cfg

# 常用配置文件路径
# 接口配置：/usr/share/openocd/scripts/interface/
# 目标配置：/usr/share/openocd/scripts/target/

# OpenOCD GDB 服务器默认端口：3333
# Telnet 接口默认端口：4444

# 通过 Telnet 控制 OpenOCD
$ telnet localhost 4444
> halt              # 暂停目标
> reset             # 复位目标
> flash write_image erase program.bin 0x08000000  # 烧录程序
> resume            # 恢复运行
```

### GDB + OpenOCD 常用命令

```gdb
# 连接到 OpenOCD
(gdb) target remote :3333

# 加载程序到目标
(gdb) monitor reset halt
(gdb) load

# 查看寄存器
(gdb) info registers

# 查看内存
(gdb) x/10x 0x20000000

# 控制目标
(gdb) monitor reset          # 复位
(gdb) monitor halt           # 暂停
(gdb) monitor resume         # 恢复
(gdb) monitor step           # 单步

# 烧录 Flash
(gdb) monitor flash write_image erase program.bin 0x08000000

# 查看目标状态
(gdb) monitor targets        # 列出所有目标
(gdb) monitor poll           # 轮询目标状态
```

---

## 命令解释

| 命令 | 作用 | 常用场景 |
|------|------|----------|
| `gdb-multiarch` | 多架构 GDB | 调试不同架构的程序 |
| `set architecture` | 设置目标架构 | GDB 未自动检测架构时 |
| `target remote :3333` | 连接到 OpenOCD | 通过 OpenOCD 调试目标 |
| `monitor reset halt` | 复位并暂停目标 | 初始化调试环境 |
| `load` | 加载程序到目标 | 烧录程序到 Flash |
| `info registers` | 查看寄存器 | 分析程序状态 |
| `x/Nfx addr` | 查看内存 | 分析内存内容 |
| `monitor flash write_image` | 烧录 Flash | 部署程序 |

---

## 示例代码

### 嵌入式调试演示程序（STM32 风格）

```c
// file: led_blink.c
// STM32 LED 闪烁示例（伪代码，用于演示嵌入式调试）

#include <stdint.h>

// 寄存器地址定义（简化）
#define RCC_AHB1ENR   (*(volatile uint32_t*)0x40023830)
#define GPIOA_MODER   (*(volatile uint32_t*)0x40020000)
#define GPIOA_ODR     (*(volatile uint32_t*)0x40020014)

// LED 引脚定义
#define LED_PIN       (1 << 5)  // PA5

// 简单的延时函数
void delay(volatile uint32_t count) {
    while (count--) {
        __asm__ volatile("nop");
    }
}

// 初始化 GPIO
void gpio_init(void) {
    // 使能 GPIOA 时钟
    RCC_AHB1ENR |= 0x01;

    // 设置 PA5 为输出模式
    GPIOA_MODER &= ~(0x3 << 10);  // 清除位
    GPIOA_MODER |= (0x1 << 10);   // 设置为输出
}

// 点亮 LED
void led_on(void) {
    GPIOA_ODR |= LED_PIN;
}

// 熄灭 LED
void led_off(void) {
    GPIOA_ODR &= ~LED_PIN;
}

// 主函数
int main(void) {
    gpio_init();

    while (1) {
        led_on();
        delay(1000000);
        led_off();
        delay(1000000);
    }

    return 0;
}
```

### 嵌入式调试演示程序（带调试输出）

```c
// file: embedded_debug.c
// 嵌入式调试示例（简化版，可在 x86 上运行）

#include <stdio.h>
#include <stdint.h>
#include <string.h>

// 模拟的硬件寄存器
typedef struct {
    volatile uint32_t MODER;    // 模式寄存器
    volatile uint32_t OTYPER;   // 输出类型寄存器
    volatile uint32_t OSPEEDR;  // 输出速度寄存器
    volatile uint32_t PUPDR;    // 上拉下拉寄存器
    volatile uint32_t IDR;      // 输入数据寄存器
    volatile uint32_t ODR;      // 输出数据寄存器
    volatile uint32_t BSRR;    // 位设置/复位寄存器
} GPIO_TypeDef;

// 模拟的 RCC 寄存器
typedef struct {
    volatile uint32_t CR;
    volatile uint32_t PLLCFGR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t AHB1RSTR;
    volatile uint32_t AHB2RSTR;
    volatile uint32_t AHB3RSTR;
    volatile uint32_t RESERVED0;
    volatile uint32_t APB1RSTR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t RESERVED1[2];
    volatile uint32_t AHB1ENR;  // AHB1 使能寄存器
} RCC_TypeDef;

// 模拟的硬件（实际中这些是内存映射的寄存器）
static GPIO_TypeDef GPIOA;
static GPIO_TypeDef GPIOB;
static RCC_TypeDef RCC;

// 指针模拟寄存器访问
#define GPIOA_BASE (&GPIOA)
#define RCC_BASE (&RCC)

// LED 引脚定义
#define LED1_PIN    (1 << 0)   // PA0
#define LED2_PIN    (1 << 1)   // PA1
#define BUTTON_PIN  (1 << 2)   // PA2

// 系统时钟频率（模拟）
#define SYSTEM_CLOCK_FREQ  168000000  // 168 MHz

// 延时函数
void delay_ms(uint32_t ms) {
    // 模拟的延时（实际中使用定时器）
    volatile uint32_t count = ms * (SYSTEM_CLOCK_FREQ / 1000);
    while (count--) {
        __asm__ volatile("nop");
    }
}

// GPIO 初始化
void gpio_init(void) {
    // 使能 GPIOA 时钟
    RCC_BASE->AHB1ENR |= 0x01;

    // 配置 GPIOA
    GPIOA_BASE->MODER &= ~(0x3F);      // 清除 PA0-PA2 模式位
    GPIOA_BASE->MODER |= 0x15;         // PA0, PA1 为输出，PA2 为输入
    GPIOA_BASE->OTYPER &= ~(LED1_PIN | LED2_PIN);  // 推挽输出
    GPIOA_BASE->OSPEEDR |= (LED1_PIN | LED2_PIN);  // 高速
    GPIOA_BASE->PUPDR |= (0x1 << 4);   // PA2 上拉

    printf("GPIO 初始化完成\n");
    printf("  MODER = 0x%08X\n", GPIOA_BASE->MODER);
    printf("  OTYPER = 0x%08X\n", GPIOA_BASE->OTYPER);
}

// LED 控制函数
void led_on(GPIO_TypeDef* gpio, uint32_t pin) {
    gpio->ODR |= pin;
}

void led_off(GPIO_TypeDef* gpio, uint32_t pin) {
    gpio->ODR &= ~pin;
}

void led_toggle(GPIO_TypeDef* gpio, uint32_t pin) {
    gpio->ODR ^= pin;
}

// 读取按钮状态
int button_pressed(GPIO_TypeDef* gpio, uint32_t pin) {
    return (gpio->IDR & pin) == 0;  // 低电平有效
}

// 简单的中断处理模拟
volatile int interrupt_flag = 0;

void simulate_external_interrupt(void) {
    interrupt_flag = 1;
    printf("[中断] 外部中断触发\n");
}

// 处理中断
void process_interrupt(void) {
    if (interrupt_flag) {
        interrupt_flag = 0;
        printf("[中断处理] LED 翻转\n");
        led_toggle(GPIOA_BASE, LED1_PIN);
    }
}

// 主函数
int main(void) {
    printf("=== 嵌入式调试示例 ===\n\n");

    // 初始化
    gpio_init();

    int loop_count = 0;
    int led_state = 0;

    printf("开始主循环...\n\n");

    while (loop_count < 20) {
        // 模拟外部中断（每5次循环触发一次）
        if (loop_count % 5 == 0 && loop_count > 0) {
            simulate_external_interrupt();
        }

        // 处理中断
        process_interrupt();

        // 按钮检测
        if (button_pressed(GPIOA_BASE, BUTTON_PIN)) {
            printf("[按钮] 按钮按下！loop=%d\n", loop_count);
            led_toggle(GPIOA_BASE, LED2_PIN);
            delay_ms(100);  // 消抖
        }

        // LED 控制
        led_state = !led_state;
        if (led_state) {
            led_on(GPIOA_BASE, LED1_PIN);
            printf("[LED] LED1 亮 (ODR=0x%08X)\n", GPIOA_BASE->ODR);
        } else {
            led_off(GPIOA_BASE, LED1_PIN);
            printf("[LED] LED1 灭 (ODR=0x%08X)\n", GPIOA_BASE->ODR);
        }

        // 延时
        delay_ms(100);
        loop_count++;
    }

    printf("\n主循环结束\n");
    printf("最终状态: ODR=0x%08X, loop=%d\n", GPIOA_BASE->ODR, loop_count);

    return 0;
}
```

---

## 实际调试步骤

### 步骤1：安装交叉编译工具链

```bash
# Ubuntu/Debian
$ sudo apt-get install gcc-arm-linux-gnueabihf
$ sudo apt-get install gdb-multiarch

# 验证安装
$ arm-linux-gnueabihf-gcc --version
$ gdb-multiarch --version
```

### 步骤2：编译交叉程序

```bash
# 编译嵌入式程序
$ arm-linux-gnueabihf-gcc -g -static -o embedded_debug embedded_debug.c

# 检查生成的程序
$ file embedded_debug
embedded_debug: ELF 32-bit LSB executable, ARM, EABI5 version 1 (SYSV), statically linked, for GNU/Linux 3.2.0, not stripped
```

### 步骤3：配置 OpenOCD

```bash
# 安装 OpenOCD
$ sudo apt-get install openocd

# 启动 OpenOCD（以 STM32F4 为例）
$ openocd -f interface/stlink.cfg -f target/stm32f4x.cfg

# 输出：
# Open On-Chip Debugger 0.10.0
# Info : The selected transport took over low-level target control.
# Info : STLINK V2 JTAG v29 API v17 VID 0x0483 PID 0x3748
# Info : stm32f4x.cpu: hardware has 6 breakpoints, 4 watchpoints
# Info : Listening on port 3333 for gdb connections
# Info : Listening on port 4444 for telnet connections
```

### 步骤4：使用 GDB 连接 OpenOCD

```bash
# 启动 GDB
$ gdb-multiarch ./embedded_debug

# 连接到 OpenOCD
(gdb) target remote :3333
Remote debugging using :3333
0x08000000 in ?? ()

# 复位并暂停目标
(gdb) monitor reset halt
target halted due to debug-request, current mode: Thread
xPSR: 0x61000000 pc: 0x08000000 msp: 0x20005000

# 加载程序到 Flash
(gdb) load
Loading section .text, size 0x1234 lma 0x08000000
Loading section .data, size 0x100 lma 0x08001234
Start address 0x08000000, load size 4916
Transfer rate: 10 KB/sec, 327 bytes/write.

# 设置断点
(gdb) break main
Breakpoint 1 at 0x8000100: file embedded_debug.c, line 53.

# 运行程序
(gdb) continue
```

### 步骤5：调试程序

```gdb
# 程序到达断点
Breakpoint 1, main () at embedded_debug.c:53
53      printf("=== 嵌入式调试示例 ===\n");

# 查看寄存器
(gdb) info registers
r0             0x0                 0
r1             0x0                 0
r2             0x0                 0
...

# 单步执行
(gdb) next
=== 嵌入式调试示例 ===

55      gpio_init();

(gdb) step
gpio_init () at embedded_debug.c:26
26      RCC_BASE->AHB1ENR |= 0x01;

# 查看内存
(gdb) x/10x &GPIOA
0x20000000 <GPIOA>:    0x00000000  0x00000000  0x00000000  0x00000000
0x20000010 <GPIOA+16>: 0x00000000  0x00000000  0x00000000  0x00000000

# 继续执行
(gdb) continue
```

### 步骤6：使用 GDB 调试（本地模式）

如果不使用 OpenOCD，可以使用 gdbserver 进行本地模拟调试：

```bash
# 在本地启动 gdbserver
$ gdbserver :1234 ./embedded_debug

# 在另一个终端连接 GDB
$ gdb-multiarch ./embedded_debug
(gdb) target remote :1234
(gdb) break main
(gdb) continue
```

---

## 常见错误

### 1. 交叉编译器配置错误

**问题**：`arm-linux-gnueabihf-gcc: command not found`。

**解决**：
```bash
# 检查是否安装
$ dpkg -l | grep gcc-arm-linux-gnueabihf

# 安装
$ sudo apt-get install gcc-arm-linux-gnueabihf

# 添加到 PATH
$ export PATH=/usr/bin/arm-linux-gnueabihf:$PATH

# 或者创建符号链接
$ sudo ln -s /usr/bin/arm-linux-gnueabihf-gcc /usr/local/bin/arm-gcc
```

### 2. 连接超时

**问题**：OpenOCD 报告 "Error: JTAG-DP STICKY ERROR" 或连接超时。

**原因**：
- 硬件连接问题
- 调试探针未正确连接
- 目标芯片未供电
- 时钟频率过高

**解决**：
```bash
# 检查硬件连接
$ lsusb  # 检查 USB 设备

# 降低 JTAG 时钟频率
$ openocd -f interface/stlink.cfg -c "adapter speed 100" -f target/stm32f4x.cfg

# 检查目标芯片状态
$ openocd -f interface/stlink.cfg -f target/stm32f4x.cfg
> targets
> poll
```

### 3. GDB 无法识别目标架构

**问题**：GDB 报告 "The target is not running" 或架构不匹配。

**解决**：
```gdb
# 手动设置架构
(gdb) set architecture arm
Architecture (set:arm, expect:arm) is arm.

# 或者使用 gdb-multiarch
$ gdb-multiarch ./program
```

### 4. 程序无法加载到 Flash

**问题**：`load` 命令失败，报告 "Error: flash_write_image error"。

**原因**：
- Flash 地址错误
- Flash 未擦除
- 程序太大

**解决**：
```bash
# 使用 OpenOCD 擦除 Flash
$ telnet localhost 4444
> flash erase_address 0x08000000 0x10000
> flash write_image erase program.bin 0x08000000

# 或者在 GDB 中
(gdb) monitor flash erase_address 0x08000000 0x10000
(gdb) load
```

### 5. 断点不触发

**问题**：在 GDB 中设置断点，但程序没有在断点处暂停。

**原因**：
- 代码在 Flash 中执行，断点在 RAM 中
- 硬件断点数量有限
- 编译器优化了代码

**解决**：
```bash
# 使用软件断点（默认）
(gdb) break main

# 如果硬件断点不足，使用软件断点
(gdb) hbreak main  # 硬件断点
(gdb) swbreak main  # 软件断点

# 确保编译时包含调试信息
$ arm-linux-gnueabihf-gcc -g -O0 -o program program.c
```

### 6. 调试信息缺失

**问题**：GDB 无法显示源代码或变量名。

**解决**：
```bash
# 编译时包含调试信息
$ arm-linux-gnueabihf-gcc -g -o program program.c

# 检查是否包含调试符号
$ arm-linux-gnueabihf-readelf -S program | grep debug

# 使用 strip 之前备份
$ cp program program.debug
$ arm-linux-gnueabihf-strip program
```

---

## 本章练习

### 练习1：搭建交叉编译环境

完成以下任务：
1. 安装 ARM 交叉编译工具链
2. 安装 gdb-multiarch
3. 编译一个简单的 C 程序
4. 验证生成的程序是 ARM 架构
5. 使用 gdb-multiarch 尝试调试（可以使用 gdbserver 模拟）

### 练习2：配置 OpenOCD

完成以下任务：
1. 安装 OpenOCD
2. 配置 OpenOCD 支持你的调试探针
3. 启动 OpenOCD 并验证连接
4. 使用 Telnet 连接到 OpenOCD
5. 执行基本的控制命令（halt、reset、targets）

### 练习3：完整的嵌入式调试流程

完成以下任务：
1. 使用交叉编译器编译程序
2. 配置 OpenOCD 连接目标芯片
3. 使用 GDB 连接 OpenOCD
4. 加载程序到目标
5. 设置断点并调试程序
6. 查看寄存器和内存内容
7. 记录调试过程中遇到的问题和解决方法

---

## 小结

本章介绍了嵌入式 GDB 调试的基础知识。关键要点：

1. **交叉编译**：使用交叉编译工具链在主机上编译目标程序
2. **交叉 GDB**：使用 gdb-multiarch 调试不同架构的程序
3. **OpenOCD**：通过 OpenOCD 连接调试探针和目标芯片
4. **JTAG/SWD**：使用标准调试接口连接目标设备
5. **调试流程**：配置工具链 -> 连接调试器 -> 加载程序 -> 调试运行

嵌入式调试比桌面调试更复杂，需要理解硬件和工具链的配置。掌握这些基础知识后，可以高效地调试嵌入式系统。
