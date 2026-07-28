# 🔧 G++ 工具链速查手册

> **适用场景**：从单文件编译到多文件工程，按学习阶段分四层逐步掌握。
> 
> **约定**：`$` 表示终端输入，`#` 表示注释。Windows 下 `.exe` 扩展名可省略。

---

## 阶段一：单文件生存包（你现在在这）

> 只写一个 `.cpp`，编译 → 运行 → 调错。

### 1.1 基本编译

```bash
# 最简单的编译（不推荐日常使用）
$ g++ hello.cpp
# → 生成 a.exe（Windows）或 a.out（Linux）

# 指定输出文件名
$ g++ -o hello hello.cpp
# → 生成 hello.exe
```

### 1.2 开启警告（必须养成习惯）

```bash
# -Wall = Warn all（常用警告全开）
$ g++ -Wall -o hello hello.cpp

# -Wextra = 额外警告（更严格）
$ g++ -Wall -Wextra -o hello hello.cpp

# -Werror = 把警告当错误（不修完编译不过）
$ g++ -Wall -Wextra -Werror -o hello hello.cpp
```

| 选项 | 能发现什么 | 你的代码实例 |
|:---|:---|:---|
| `-Wall` | 未使用的变量、缺返回值、赋值当条件 | `practice.cpp` 里 `insert_init` 的 `r`/`c` 循环变量定义了却没用 |
| `-Wextra` | 无符号比较、空函数体、未使用的参数 | — |
| `-Werror` | 以上全部 → **编译失败**，强制你修好 | — |

> 💡 **推荐学习阶段每天用**：`g++ -Wall -Wextra -Werror -o hello hello.cpp`  
> 这会逼你写出干净的代码。

### 1.3 指定 C++ 标准

```bash
# 指定 C++17（推荐，你的代码里用的模板、auto 都是 C++11+ 特性）
$ g++ -std=c++17 -Wall -o hello hello.cpp

# C++20 也行
$ g++ -std=c++20 -Wall -o hello hello.cpp
```

### 1.4 运行

```bash
# Windows
$ hello.exe
# 或
$ .\hello.exe

# Linux/Mac
$ ./hello
```

### 1.5 常用组合（直接复制用）

```bash
# 平时练习
$ g++ -std=c++17 -Wall -Wextra -o output source.cpp

# 严格模式（像考试一样）
$ g++ -std=c++17 -Wall -Wextra -Werror -o output source.cpp
```

---

## 阶段二：调试与优化（刷题 / 数据结构项目）

> 代码写多了，需要调试、需要看性能。

### 2.1 调试信息

```bash
# -g = 生成调试信息（配合 GDB/VS Code 调试器使用）
$ g++ -g -Wall -o hello hello.cpp

# -g3 = 最详细的调试信息（包含宏展开信息）
$ g++ -g3 -Wall -o hello hello.cpp
```

### 2.2 优化级别

```bash
# -O0 = 不优化（默认），编译最快，调试最方便
$ g++ -O0 -g -Wall -o hello hello.cpp

# -O2 = 标准优化，既不牺牲调试体验又能提速
$ g++ -O2 -o hello hello.cpp

# -O3 = 激进优化，追求极致性能（可能编译更慢）
$ g++ -O3 -o hello hello.cpp
```

| 级别 | 什么时候用 |
|:---|:---|
| `-O0` | **写代码和调试时**（默认就是这个，不用加） |
| `-O2` | 你的数据结构测试数据量大时（如哈夫曼编码大文件） |
| `-O3` | 竞赛 / 性能测试 |

### 2.3 条件编译（写调试代码）

```cpp
// 在代码里这样写：
#ifdef DEBUG
    cout << "DEBUG: top_idx = " << top_idx << endl;  // 调试输出
#endif

// 编译时加 -D DEBUG 就生效
$ g++ -D DEBUG -Wall -o hello hello.cpp

// 不加 -D DEBUG 时，调试代码完全消失，不影响性能
$ g++ -Wall -o hello hello.cpp
```

> 💡 建议：在你的 `draft.cpp` 的栈/队列/二叉树里，用 `#ifdef DEBUG` 包裹调试输出，编译时按需开启。

### 2.4 查看预处理结果

```bash
# -E = 只预处理，不编译（看宏展开、头文件展开后的样子）
$ g++ -E hello.cpp

# 输出到文件方便查看
$ g++ -E hello.cpp > hello.i
```

### 2.5 查看编译阶段

```bash
# -c = 只编译不链接（生成 .o 目标文件）
$ g++ -c -Wall hello.cpp
# → 生成 hello.o

# -S = 编译成汇编代码
$ g++ -S hello.cpp
# → 生成 hello.s（汇编代码，好奇可以看看）

# -v = 显示编译的详细过程
$ g++ -v -o hello hello.cpp
```

---

## 阶段三：多文件编译（headfile 库 / 分离编译）

> 代码量大了，一个文件放不下，需要模块化。

### 3.1 项目结构

```
project/
├── main.cpp          # 主程序
├── stack.h           # 栈的头文件（类声明）
├── stack.cpp         # 栈的实现（类定义）
├── queue.h
├── queue.cpp
└── Makefile          # 构建脚本
```

### 3.2 分离编译 + 链接

```bash
# 第一步：分别编译每个 .cpp 为 .o
$ g++ -c -Wall main.cpp    # → main.o
$ g++ -c -Wall stack.cpp   # → stack.o
$ g++ -c -Wall queue.cpp   # → queue.o

# 第二步：链接所有 .o 为可执行文件
$ g++ -o program main.o stack.o queue.o
```

> 💡 好处：改了 `stack.cpp` 只需重编译 `stack.o`，不用重编整个项目。

### 3.3 头文件搜索路径

```
project/
├── main.cpp
└── include/
    ├── stack.h
    └── queue.h
```

```bash
# -I = 添加头文件搜索目录
$ g++ -I ./include -c main.cpp
$ g++ -I ./include -o program main.cpp
```

### 3.4 创建静态库

```bash
# 1. 编译成 .o
$ g++ -c stack.cpp queue.cpp

# 2. 打包成静态库（Windows 下是 .lib 或 .a）
$ ar rcs libds.a stack.o queue.o
# libds.a = 你的数据结构库（ds = data structures）

# 3. 链接静态库
$ g++ -o program main.cpp -L. -lds
# -L. = 库文件在当前目录
# -lds = 链接 libds.a（省略 lib 前缀和 .a 后缀）
```

> 🎯 这就是你**把二叉树/堆/图整理成一个库**的最终形态——别人用你的库只需 `#include "tree.h"` + `-lds`。

### 3.5 创建动态库

```bash
# Windows (DLL)
$ g++ -shared -o mylib.dll stack.cpp queue.cpp

# Linux (SO)
$ g++ -shared -fPIC -o libmylib.so stack.cpp queue.cpp
```

---

## 阶段四：工程化工具链（大项目 / SideDock Pro）

> 文件 10+ 个，需要构建系统、检测工具。

### 4.1 Sanitizer（运行时错误检测）

```bash
# AddressSanitizer：检测内存泄漏、越界、野指针
$ g++ -fsanitize=address -g -o hello hello.cpp
$ ./hello
# 如果有内存问题，会在运行时打印详细报告

# UndefinedBehaviorSanitizer：检测未定义行为（溢出、除零等）
$ g++ -fsanitize=undefined -o hello hello.cpp

# 两个一起开
$ g++ -fsanitize=address,undefined -g -o hello hello.cpp
```

> 💡 你的二叉树用了 `new`，应该用 Sanitizer 检查一下有没有内存泄漏。

### 4.2 查看符号表

```bash
# nm：列出目标文件中的符号（函数名、变量名）
$ nm program.exe

# objdump：反汇编（看编译器生成的汇编代码）
$ objdump -d program.exe

# file：查看文件类型
$ file program.exe
# → PE32+ executable (console) x86-64, for MS Windows
```

### 4.3 生成依赖关系

```bash
# -M：生成 Makefile 格式的依赖关系
$ g++ -M main.cpp
# → main.o: main.cpp stack.h queue.h

# -MM：同上但不包含系统头文件
$ g++ -MM main.cpp
```

### 4.4 Makefile 最简模板

```makefile
# 保存为 Makefile，然后在终端输入 make
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = program
OBJS = main.o stack.o queue.o

$(TARGET): $(OBJS)
	$(CXX) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(TARGET) $(OBJS)
```

用法：
```bash
$ make           # 编译
$ make clean     # 清理
```

### 4.5 CMake 最简模板

```cmake
# 保存为 CMakeLists.txt
cmake_minimum_required(VERSION 3.10)
project(MyProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "-Wall -Wextra -O2")

add_executable(program main.cpp stack.cpp queue.cpp)
```

用法：
```bash
$ mkdir build && cd build
$ cmake ..
$ cmake --build .
```

---

## 📋 速查卡（打印用）

### 日常练习

| 命令 | 说明 |
|:---|:---|
| `g++ -std=c++17 -Wall -Wextra -o a a.cpp` | 标准编译 |
| `g++ -std=c++17 -Wall -Wextra -Werror -o a a.cpp` | 严格模式 |
| `g++ -g -O0 -o a a.cpp` | 调试模式 |
| `g++ -D DEBUG -o a a.cpp` | 开启调试宏 |
| `a.exe` 或 `./a.out` | 运行 |

### 多文件

| 命令 | 说明 |
|:---|:---|
| `g++ -c a.cpp` | 只编译不链接 → `a.o` |
| `g++ -o prog a.o b.o` | 链接多个 `.o` |
| `g++ -I ./include -o prog main.cpp` | 指定头文件路径 |
| `ar rcs libx.a a.o b.o` | 打包静态库 |
| `g++ -o prog main.cpp -L. -lx` | 链接静态库 `libx.a` |

### 调试与检查

| 命令 | 说明 |
|:---|:---|
| `g++ -fsanitize=address -g -o a a.cpp` | 内存检查 |
| `g++ -E a.cpp` | 只看预处理 |
| `g++ -S a.cpp` | 生成汇编 |
| `g++ -v -o a a.cpp` | 看完整编译过程 |

---

> 📅 创建：2026-07-26  
> 📂 学习顺序：阶段一 → 三 → 二 → 四（二和三可交换）  
> 🔗 关联文档：`学习路线规划_数学系进阶指南.md`