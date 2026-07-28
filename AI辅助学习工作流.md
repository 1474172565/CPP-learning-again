# AI辅助学习的代码风格

## 1. 代码结构规范

### 1.1 入口模式：`int chapter` + `switch`

每个练习文件使用统一的 `chapter` 选择器，通过 `std::cin` 输入要运行的模块编号：

```cpp
#include <iostream>
// ... 其他头文件 ...

int main() {
  int chapter{0};
  std::cin >> chapter;
  switch (chapter) {

  case 1: {
    // ... 练习代码 ...
    break;
  }

  case 2: {
    // ... 练习代码 ...
    break;
  }

  // ... 更多 case ...
  }

  return 0;
}
```

### 1.2 case 独立作用域（强制花括号）

每个 `case` 必须用 `{ }` 包裹，创建独立作用域：

```cpp
case 1: {
    // 变量声明不会跨 case 冲突
    break;
}
```

### 1.3 头文件组织

```cpp
#include <algorithm>    // 算法库（如 reverse）
#include <iomanip>      // 流操纵算子（如 setw、setprecision）
#include <iostream>     // 输入输出
#include <stdexcept>    // 异常类（如 out_of_range）
#include <string>       // 字符串类
```

按字母顺序排列，每个 `#include` 独占一行。

### 1.4 文件命名规范

练习文件命名模式：`<主题>练习.cpp`

| 规则 | 正确示例 | 错误示例 |
|------|---------|---------|
| 单一主题用主题名 | `string练习.cpp`、`vector练习.cpp` | ❌ `12345.cpp`、`test.cpp` |
| 多词主题用下划线 | `Output_Formatting练习.cpp` | ❌ `output formatting练习.cpp` |
| 主题反映代码核心内容 | `默认参数练习.cpp`（如仅含默认参数） | ❌ `temp.cpp`、`xx.cpp` |

> **AI 整理时自动命名**：整理完代码后，AI 应扫描文件中各 case 使用的核心特性（类/函数/概念），按 `<主题>练习.cpp` 格式生成规范文件名并自动重命名，同时删除旧的编译产物（`.exe`）。

---

## 2. 注释风格规范

### 2.1 函数/操作注释（行注释格式）

```
// 函数名: 传入参数说明 → 返回值说明 | 附加说明
```

**中文示例：**

```cpp
// operator+: 拼接字符串 → 返回新string
std::string fullname = real_name + family_name;

// size(): 无参 → 返回字符个数(size_t)
std::cout << s.size() << '\n';

// fixed: 固定小数点表示(粘性) | setprecision(n): 控制小数点后位数(粘性)
std::cout << std::fixed << std::setprecision(2) << x << '\n';
```

**双语示例（行内对齐至第 82 列）：**

```cpp
// Default_argument: a必传,b有默认值0 → 打印a与b | a required, b defaults 0 → prints a and b
void Default_argument(int a, int b = 0) { std::cout << a << '\t' << b; }

// vector<int>: 模板参数int → 空vector | template arg int → empty vector of ints
    std::vector<int> v;                                                  // empty

// push_back(x): 末尾追加x → 无返回值(vector增长) | appends x → no return, vector grows
    v.push_back(10);
```

### 2.2 行尾输出值标注

在输出语句行尾用 `//` 标注预期输出值。

**纯数值标注（无英文）：**

```cpp
std::cout << s1 << '\n';                                 // 23s
std::cout << str.find("fzc") << '\n';                    // 5
std::cout << std::setw(8) << 42 << "|\n";               //       42|
std::cout << std::left << std::setw(8) << 42 << "|\n";  // 42      |
```

**带英文说明的标注（对齐至第 82 列）：**

```cpp
    Default_argument(1);                                                 // 1	0
    std::cout << v.size() << '\n'                                        // 2
              << v.empty() << '\n'                                       // 0 (false — v has 2 elements)
              << v.back() << '\n';                                       // 20
```

### 2.3 多方案标注

同一功能有多种实现方式时，用 `// route N:` 标注：

```cpp
// route 1: 索引倒序遍历,size()返回长度,operator[]访问
for (int i = s.size() - 1; i >= 0; --i) { ... }

// route 2: rbegin()/rend()返回反向迭代器 → 用其构造逆序string
std::string rs(s.rbegin(), s.rend());

// route 3: reverse(begin, end): 原地反转 → 修改原string(需<algorithm>)
std::reverse(s.begin(), s.end());
```

### 2.4 概念/行为说明

对重要的语言特性或行为，在相关代码前添加说明注释：

```cpp
// 粘性演示: fixed+setprecision设定后持续生效
std::cout << 3.14159 << ' ' << 2.5 << '\n';

// 默认输出: 自动选择格式
std::cout << x << '\n';

// npos: 静态常量,find失败时的返回值(通常为-1转size_t)
std::cout << (str.find("xxx") == std::string::npos);
```

### 2.5 英文多行补充注释（可选）

对复杂概念可附加英文多行注释：

```cpp
/* Note: fixed and setprecision are sticky — set once,
   they apply to every later float on that stream. */
```

### 2.6 异常/边缘行为注释

标注异常抛出情况和不可达代码：

```cpp
// at(i): 带检查索引访问 → 返回字符引用(越界抛out_of_range)
<< s.at(99) << '\n'
<< s[99]; // 不会执行(上一行已抛异常)
```

### 2.7 中英双语注释对齐

行内注释采用 **"中文 | 英文"** 格式，中文在前（母语快速扫读），英文在后（保留原始术语精确性）。英文部分右对齐到**第 82 列**，用空格填充。

```cpp
// 格式: <代码部分空格填充至第82列>// <中文> | <英文>

// size(): 无参 → 元素个数(size_t) | no param → element count (size_t)
    std::cout << v.size() << '\n'                                        // 2
              << v.empty() << '\n'                                       // 0 (false — v has 2 elements)
              << v.back() << '\n';                                       // 20

// pop_back(): 无参 → 移除最后一个元素(无返回值) | no param → removes last, no return
    v.pop_back();                                                        // remove last — v now: {10}

// push_back vs emplace_back: | push_back copies/moves an existing object;
//   push_back: 传入已构造对象,可能触发拷贝 | emplace_back constructs in-place, avoids temporaries
    v.emplace_back(123);                                                 // v now: {10, 123123, 123}

// route 1: const auto& — 只读遍历(推荐默认方式) | read-only traversal (recommended default)
    for (const auto &x : v) {
      std::cout << x << ' ';                                             // 10 123123 123
    }

// sum: const&传参 → 返回元素总和(long long) | const& pass → total sum, read-only no-copy
    auto sum = [](const std::vector<int>& v) -> long long { ... };
```

**对齐规则：**
- 中文和英文之间用 ` | `（空格+竖线+空格）分隔
- 代码不足 82 列时用空格填充到第 82 列，再写 `//` 注释
- 如果代码本身已超过 82 列，注释放在行尾即可，不强制对齐
- 纯输出值标注（如 `// 2`、`// 20`）不需要英文翻译
- 多行注释（如 `push_back vs emplace_back`）只需在首行对齐，后续行正常缩进

---

## 3. 编译链

### 3.1 g++ 命令行（单文件）

```bash
g++ -std=c++17 -Wall -Wextra -o program 源文件.cpp
```

### 3.2 CMakeLists.txt（多文件项目模板）

```cmake
cmake_minimum_required(VERSION 3.16)
project(CPP_Learning_Notes LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 警告选项（跨编译器）
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 练习文件列表（每个文件独立可执行）
set(PRACTICE_FILES
    string练习.cpp
    Output_Formatting练习.cpp
)

foreach(file ${PRACTICE_FILES})
    get_filename_component(name ${file} NAME_WE)
    add_executable(${name} ${file})
endforeach()
```

### 3.3 编译命令

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### 3.4 运行方式

```bash
echo <chapter_number> | ./可执行文件名
```

---

## 4. 采用此风格的文件清单

| 文件名 | 主题 |
|--------|------|
| `string练习.cpp` | std::string 操作、字符访问、异常处理、逆序遍历 |
| `Output_Formatting练习.cpp` | 浮点数格式化、宽度/对齐/填充操纵算子 |
| `vector练习.cpp` | std::vector 操作、默认参数、lambda 表达式、const& 传参讨论 |

---

## 5. 使用说明（给 AI 的指令模板）

```
请根据《AI辅助学习工作流.md》中的规范，对以下文件进行重写/添加注释：
- [列出文件]

要求：
1. 保持原有代码结构不变
2. 按注释规范添加学习笔记注释
3. 不修改任何可执行代码逻辑
4. 整理完成后，自动按 `<主题>练习.cpp` 格式重命名（参考 §1.4 文件命名规范）
5. 删除旧的编译产物（*.exe、*.out 等）
6. 整理完毕后，自动执行以下 Git 同步流程：
   git add -A
   git commit -m "整理：<文件名> 按规范重写注释"
   git push
```

### 5.1 Git 同步规则

每次 AI 按此规范整理文件后，**必须**自动执行 Git 提交与推送：

```bash
git add -A
git commit -m "整理：<具体文件或改动说明>"
git push
```

- 提交信息用中文，形如 `整理：xxx练习.cpp 添加中英双语注释` 或 `整理：map练习.cpp 按规范重写`
- 如果 git push 因网络/认证失败，提示用户手动执行 `git push`
- 不提交编译产物（已在 `.gitignore` 中排除）
