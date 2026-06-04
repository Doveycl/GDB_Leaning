#!/bin/bash

# Core Dump 调试辅助脚本
# 此脚本帮助你配置和使用 Core Dump 进行调试

echo "=== Core Dump 调试脚本 ==="
echo ""

# 检查操作系统
if [[ "$OSTYPE" == "linux-gnu"* ]]; then
    echo "检测到 Linux 系统"
elif [[ "$OSTYPE" == "darwin"* ]]; then
    echo "检测到 macOS 系统"
    echo "注意: macOS 默认不支持 Core Dump，需要使用 LLDB"
else
    echo "检测到其他系统: $OSTYPE"
fi

echo ""

# 1. 检查并设置 Core Dump 限制
echo "1. 检查 Core Dump 限制:"
echo "当前限制: $(ulimit -c)"
if [ "$(ulimit -c)" = "0" ]; then
    echo "Core Dump 已禁用，正在启用..."
    ulimit -c unlimited
    echo "新的限制: $(ulimit -c)"
else
    echo "Core Dump 已启用"
fi

echo ""

# 2. 设置 Core Dump 文件名模式（Linux）
if [[ "$OSTYPE" == "linux-gnu"* ]]; then
    echo "2. 设置 Core Dump 文件名模式:"
    echo "当前模式: $(cat /proc/sys/kernel/core_pattern 2>/dev/null || echo '无法读取')"
    echo "建议设置: echo 'core.%e.%p' | sudo tee /proc/sys/kernel/core_pattern"
    echo ""
    echo "如果需要修改，请运行:"
    echo "  sudo sh -c 'echo \"core.%e.%p\" > /proc/sys/kernel/core_pattern'"
fi

echo ""

# 3. 编译程序
echo "3. 编译程序..."
if [ -d "build" ]; then
    cd build
    cmake -DCMAKE_BUILD_TYPE=Debug ..
    make
    cd ..
else
    mkdir build
    cd build
    cmake -DCMAKE_BUILD_TYPE=Debug ..
    make
    cd ..
fi

if [ ! -f "build/main" ]; then
    echo "编译失败，请检查错误信息"
    exit 1
fi

echo "编译成功"
echo ""

# 4. 运行程序并生成 Core Dump
echo "4. 运行程序（将产生 Core Dump）..."
echo "-----------------------------------"
./build/main 2>&1 || true
echo "-----------------------------------"
echo ""

# 5. 查找 Core Dump 文件
echo "5. 查找 Core Dump 文件..."
CORE_FILE=""
if ls core.* 1> /dev/null 2>&1; then
    CORE_FILE=$(ls -t core.* 2>/dev/null | head -1)
    echo "找到 Core Dump 文件: $CORE_FILE"
    ls -la $CORE_FILE
elif ls core 1> /dev/null 2>&1; then
    CORE_FILE="core"
    echo "找到 Core Dump 文件: $CORE_FILE"
    ls -la $CORE_FILE
else
    echo "未找到 Core Dump 文件"
    echo "可能原因:"
    echo "  1. Core Dump 已禁用"
    echo "  2. Core Dump 文件存储在其他位置"
    echo "  3. 系统限制了 Core Dump 大小"
    echo ""
    echo "请检查:"
    echo "  ulimit -c"
    echo "  cat /proc/sys/kernel/core_pattern"
fi

echo ""

# 6. 使用 GDB 分析 Core Dump
if [ -n "$CORE_FILE" ] && [ -f "$CORE_FILE" ]; then
    echo "6. 使用 GDB 分析 Core Dump..."
    echo "命令: gdb ./build/main $CORE_FILE"
    echo ""
    echo "在 GDB 中可以使用以下命令:"
    echo "  (gdb) bt              - 查看调用栈"
    echo "  (gdb) bt full         - 查看完整调用栈"
    echo "  (gdb) info registers  - 查看寄存器状态"
    echo "  (gdb) print variable  - 查看变量值"
    echo "  (gdb) list            - 查看源代码"
    echo ""
    echo "是否要启动 GDB 分析？(y/n)"
    read -r response
    if [[ "$response" =~ ^[Yy]$ ]]; then
        gdb ./build/main "$CORE_FILE"
    fi
else
    echo "6. 无法启动 GDB 分析（未找到 Core Dump 文件）"
fi

echo ""
echo "=== 脚本执行完毕 ==="
