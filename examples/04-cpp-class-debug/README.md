# 04 - C++ 类调试示例

## Bug 描述

本示例演示了 C++ 多态和类继承结构的调试。虽然代码本身没有明显的 bug，但这是一个很好的练习，用于学习如何调试 C++ 类层次结构、虚函数和多态。

**关键调试点**:
1. 虚函数表（vtable）的使用
2. 对象内存布局
3. 基类和派生类的指针转换
4. 动态多态的调试

## 编译方法

### 使用 G++ 直接编译

```bash
g++ -g -o main main.cpp -std=c++11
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
Buddy says: Woof!
Name: Buddy, Age: 3
Breed: Golden Retriever
---
Cat speaks
Name: Cat, Age: 2
---
Max says: Woof!
Name: Max, Age: 5
Breed: German Shepherd
---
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

### 第 3 步：查看对象内存布局

```gdb
(gdb) next
(gdb) next
(gdb) next
(gdb) print animals
$1 = std::vector of length 3 = {
  0x5555556032b0,
  0x5555556032e0,
  0x555555603310
}
```

### 第 4 步：检查虚函数表

```gdb
(gdb) print *animals[0]
$2 = {_vptr.Animal = 0x555555601090 <vtable for Dog+16>, name = "Buddy", age = 3,
  breed = "Golden Retriever"}
```

`_vptr.Animal` 是虚函数表指针，指向 `Dog` 类的虚函数表。

### 第 5 步：查看虚函数表内容

```gdb
(gdb) print *(void***)animals[0]
$3 = (void **) 0x555555601090 <vtable for Dog+16>
(gdb) x/3g 0x555555601090
0x555555601090: 0x0000000000000000  0x00005555555553a0
0x5555556010a0: 0x0000555555555380
```

### 第 6 步：调试虚函数调用

```gdb
(gdb) break Dog::speak
(gdb) continue
```

当调用 `animal->speak()` 时，如果 `animal` 指向 `Dog` 对象，会中断在 `Dog::speak`。

### 第 7 步：查看对象类型

```gdb
(gdb) print typeid(*animals[0]).name()
$4 = "3Dog"
(gdb) print typeid(*animals[1]).name()
$5 = "6Animal"
```

### 第 8 步：检查指针转换

```gdb
(gdb) print (Dog*)animals[0]
$6 = (Dog *) 0x5555556032b0
(gdb) print ((Dog*)animals[0])->breed
$7 = "Golden Retriever"
```

## 预期输出

```
Buddy says: Woof!
Name: Buddy, Age: 3
Breed: Golden Retriever
---
Cat speaks
Name: Cat, Age: 2
---
Max says: Woof!
Name: Max, Age: 5
Breed: German Shepherd
---
```

## 修复建议

本示例代码是正确的，但以下是一些改进建议：

### 1. 使用智能指针避免内存泄漏

```cpp
#include <memory>

int main() {
    std::vector<std::unique_ptr<Animal>> animals;

    animals.push_back(std::make_unique<Dog>("Buddy", 3, "Golden Retriever"));
    animals.push_back(std::make_unique<Animal>("Cat", 2));
    animals.push_back(std::make_unique<Dog>("Max", 5, "German Shepherd"));

    for (const auto& animal : animals) {
        animal->speak();
        animal->printInfo();
        std::cout << "---" << std::endl;
    }

    // 不需要手动 delete，unique_ptr 会自动释放
    return 0;
}
```

### 2. 添加虚析构函数的检查

```cpp
class Animal {
    // ...
    virtual ~Animal() {
        // 确保析构函数是虚函数
        std::cout << "Animal destroyed" << std::endl;
    }
};
```

### 3. 使用 const 正确性

```cpp
class Animal {
public:
    virtual void speak() const = 0;  // 纯虚函数
    virtual ~Animal() = default;
};
```

## 学习要点

1. **虚函数表**: 学习 C++ 多态的实现机制
2. **对象内存布局**: 理解类对象在内存中的组织方式
3. **调试多态**: 学习调试动态绑定的函数调用
4. **智能指针**: 了解现代 C++ 的内存管理最佳实践
5. **类型识别**: 使用 `typeid` 查看对象的实际类型
