# CPP-learning-again

以练代记的 C++ 学习笔记仓库。每个 .cpp 文件围绕一个标准库主题，通过可运行的代码片段强化理解。

## 学习方法

1. 一主题一文件，用 `chapter` 变量 + `switch` 选择练习模块，按需运行。
2. 代码即笔记：注释采用中英双语，行尾标注预期输出，方便扫读和回顾。
3. 同一功能给出多方案对比（route 1/2/3），培养选择意识。
4. 概念写在报错/陷阱代码旁边，强化边缘行为记忆。
5. 文件命名反映核心特性，一目了然（如 `map练习.cpp`、`vector练习.cpp`）。
6. 所有代码遵循统一的 `AI辅助学习工作流.md` 规范（含 Git 自动同步）。

## 速览

- `string练习.cpp` — std::string 操作、异常处理、逆序遍历
- `vector练习.cpp` — std::vector 操作、默认参数、lambda、const& 传参
- `map练习.cpp` — std::map 基础 API、operator[] 陷阱、有序遍历、计数惯用法
- `Output_Formatting练习.cpp` — 浮点格式化、宽度/对齐/填充操纵算子
- `杂项参考/` — 工具链速查、static/inline 详解等补充文档
