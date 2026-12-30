#include <stdio.h>

#include "debug.h"
#include "value.h"

// 行号批注从第 COMMENT_COLUMN 列之后开始，保证纵向对齐。
#define COMMENT_COLUMN 40

static int simpleInstruction(const char* name, int offset, int* width);
static int constantInstruction(const char* name, Chunk* chunk, int offset,
                               int* width);

void disassembleChunk(Chunk* chunk, const char* name) {
  printf("== %s ==\n", name);

  for (int offset = 0; offset < chunk->count;) {
    offset = disassembleInstruction(chunk, offset);
  }
}

int disassembleInstruction(Chunk* chunk, int offset) {
  int width = printf("%04d ", offset);

  int next;
  switch (chunk->code[offset]) {
    case OP_CONSTANT:
      next = constantInstruction("OP_CONSTANT", chunk, offset, &width);
      break;
    case OP_ADD:
      next = simpleInstruction("OP_ADD", offset, &width);
      break;
    case OP_SUBTRACT:
      next = simpleInstruction("OP_SUBTRACT", offset, &width);
      break;
    case OP_MULTIPLY:
      next = simpleInstruction("OP_MULTIPLY", offset, &width);
      break;
    case OP_DIVIDE:
      next = simpleInstruction("OP_DIVIDE", offset, &width);
      break;
    case OP_NEGATE:
      next = simpleInstruction("OP_NEGATE", offset, &width);
      break;
    case OP_RETURN:
      next = simpleInstruction("OP_RETURN", offset, &width);
      break;
    default:
      width += printf("Unknown opcode %d", chunk->code[offset]);
      next = offset + 1;
      break;
  }

  // 只在源码行变化时补批注，避免同一行重复刷屏。
  if (offset == 0 || chunk->lines[offset] != chunk->lines[offset - 1]) {
    int pad = COMMENT_COLUMN - width;
    if (pad < 1) pad = 1;
    printf("%*s; line %d", pad, "", chunk->lines[offset]);
  }
  printf("\n");

  return next;
}

// 不打印换行：批注和换行由 disassembleInstruction 统一补。
static int simpleInstruction(const char* name, int offset, int* width) {
  *width += printf("%s", name);
  return offset + 1;
}

static int constantInstruction(const char* name, Chunk* chunk, int offset,
                               int* width) {
  uint8_t constant = chunk->code[offset + 1];

  *width += printf("%-16s %4d '", name, constant);
  *width += printValue(chunk->constants.values[constant]);
  *width += printf("'");

  return offset + 2;
}
