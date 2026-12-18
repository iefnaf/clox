#ifndef clox_trace_h
#define clox_trace_h

#include "chunk.h"

// 把一次执行导出成 trace.js（window.CLOX_TRACE = {...}），
// 供可视化页面读取。写入失败不影响虚拟机运行。
void traceBegin(void);
void traceStep(int at, const char* event, int constant, double value);
void traceEnd(Chunk* chunk);

#endif