#ifndef clox_debug_h
#define clox_debug_h

#include "chunk.h"

void disassembleChunk(Chunk* chunk, const char* name);
int disassembleInstruction(Chunk* chunk, int offset);

// 供 trace 导出使用：操作码的名字、占用字节数、总数。
const char* opName(uint8_t instruction);
int opSize(uint8_t instruction);
int opCount(void);

#endif