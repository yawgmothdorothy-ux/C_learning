# CMake 多文件与静态库练习

2026-10-21 的引导式学习练习：输入两个整数，输出较大值。

## 文件与依赖

```text
include/math_utils.h   声明 max_value
math_uilis.cpp         定义 max_value（保留最初的文件拼写）
main.cpp               输入、调用函数并输出结果
CMakeLists.txt         构建规则
```

`math_uilis.cpp` 构建为静态库目标 `math_utils`，`hello` 通过 `target_link_libraries` 链接它。库的 `PUBLIC` 头文件目录传给 `hello`。

## 构建和运行

需要 CMake、C++ 编译器和 Make 或 Ninja。在本目录执行：

```bash
cmake -S . -B build
cmake --build build
./build/hello
```

例如输入 `13 14`，输出较大值 `14`。运行后输入两个合法整数；目前未添加输入失败处理。

## 已做实验

- 不改文件再次构建：复用已有产物。
- 只改 main.cpp：重新编译主程序并链接，静态库复用。
- 改公共头文件：两个使用它的源文件重新编译。
- 将头文件目录从 PUBLIC 改成 PRIVATE：main.cpp 找不到头文件；实验后恢复 PUBLIC。

`include/math_utils.h` 保留原学习注释，其中“程序文件在 main.cpp 中”应理解为主程序在 main.cpp；函数实现实际在 math_uilis.cpp。

`build/` 和手动编译的二进制文件仅保留本地，不提交。
