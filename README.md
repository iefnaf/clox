# clox

跟着《Crafting Interpreters》写的 clox 学习项目，附带一个把字节码执行过程可视化的网页。

## 目录

| 文件 | 作用 |
| --- | --- |
| main.c | 手工拼一段 chunk 并交给虚拟机执行 |
| chunk.c / chunk.h | 字节码块、行号表、常量池 |
| value.c / value.h | 值类型与常量数组 |
| memory.c / memory.h | 内存分配宏 |
| vm.c / vm.h | 虚拟机与指令分发 |
| debug.c / debug.h | 反汇编、操作码表 |
| trace.c / trace.h | 把执行过程导出成 trace.js |
| visualizer.html | 单文件可视化页面，无外部依赖 |

## 编译与运行

    /usr/bin/cc -std=c11 -Wall *.c -o clox && ./clox

或者用 Makefile：

    make run

运行会打印反汇编和逐条执行轨迹，并写出 trace.js。运行环境需要 C11 编译器（macOS 自带 Apple clang 即可）。

## 可视化页面

用浏览器打开 visualizer.html，它会读取同目录的 trace.js，逐步展示指令、操作数栈、常量池和输出，支持上一步/下一步、自动播放和点击指令行跳转。

改完 C 代码后：

    make run

然后点页面右上角的「重新读取」。trace.js 必须在项目根目录生成，否则页面会提示找不到轨迹。

clox 和 trace.js 都是生成物，不纳入版本控制。

## 进度

已实现指令：OP_CONSTANT、OP_ADD、OP_SUBTRACT、OP_MULTIPLY、OP_DIVIDE、OP_NEGATE、OP_RETURN。

添加新指令需要改三处：chunk.h 的枚举、debug.c 的 opName（带操作数的再改 opSize）、vm.c 的 switch 分支。轨迹和页面会自动跟上。
