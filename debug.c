#include <stdio.h>

#include "debug.h"
#include "value.h"

// 行号批注从第 COMMENT_COLUMN 列之后开始，保证纵向对齐。
#define COMMENT_COLUMN 40

// 用 switch 而不是按下标排列的数组：以后往枚举里插指令时，
// 不会把后面的名字整体错位。
const char* opName(uint8_t instruction) {
  switch (instruction) {
    case OP_CONSTANT: return "OP_CONSTANT";
    case OP_ADD:      return "OP_ADD";
    case OP_SUBTRACT: return "OP_SUBTRACT";
    case OP_MULTIPLY: return "OP_MULTIPLY";
    case OP_DIVIDE:   return "OP_DIVIDE";
    case OP_NEGATE:   return "OP_NEGATE";
    case OP_RETURN:   return "OP_RETURN";
  }
  return NULL;
}

int opSize(uint8_t instruction) {
  if (instruction == OP_CONSTANT) return 2;
  return opName(instruction) != NULL ? 1 : 0;
}

// 枚举从 0 开始连续编号，扫到第一个未登记的就结束。
int opCount(void) {
  int count = 0;
  while (count < 256 && opName((uint8_t)count) != NULL) count++;
  return count;
}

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
