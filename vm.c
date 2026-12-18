#include <stdio.h>

#include "common.h"
#include "debug.h"
#include "trace.h"
#include "vm.h"

VM vm;

static void resetStack() {
  vm.stackTop = vm.stack;
}


void initVM() {
  resetStack();
}

void freeVM() {
}

void push(Value value) {
  *vm.stackTop = value;
  vm.stackTop++;
}

Value pop() {
  vm.stackTop--;
  return *vm.stackTop;
}

static InterpretResult run() {
#define READ_BYTE() (*vm.ip++)
#define READ_CONSTANT() (vm.chunk->constants.values[READ_BYTE()])
#define BINARY_OP(op) \
    do { \
      double b = pop(); \
      double a = pop(); \
      push(a op b); \
    } while (false)

  for (;;) {
#ifdef DEBUG_TRACE_EXECUTION
    printf("     ");
    for (Value* slot = vm.stack; slot < vm.stackTop; slot++) {
      printf("[ ");
      printValue(*slot);
      printf(" ]");
    }
    printf("\n");

    disassembleInstruction(vm.chunk,
                           (int)(vm.ip - vm.chunk->code));
#endif

    int at = (int)(vm.ip - vm.chunk->code);
    int pushedConstant = -1;  // OP_CONSTANT 读到的常量下标，供轨迹使用

    uint8_t instruction;
    switch (instruction = READ_BYTE()) {
      case OP_ADD:      BINARY_OP(+); break;
      case OP_SUBTRACT: BINARY_OP(-); break;
      case OP_MULTIPLY: BINARY_OP(*); break;
      case OP_DIVIDE:   BINARY_OP(/); break;
      case OP_NEGATE:
        push(-pop());
        break;
      case OP_RETURN: {
        Value value = pop();
        printValue(value);
        printf("\n");
        traceStep(at, "OP_RETURN", -1, value);
        traceEnd(vm.chunk);
        return INTERPRET_OK;
      }
      case OP_CONSTANT: {
        pushedConstant = READ_BYTE();
        push(vm.chunk->constants.values[pushedConstant]);
        break;
      }
    }

    // 统一在这里记一笔：新指令只要在 debug.c 的 opName 里登记过就有记录，
    // 不必在每个 case 里单独调用 traceStep。
    const char* name = opName(instruction);
    Value top = vm.stackTop > vm.stack ? vm.stackTop[-1] : 0;
    traceStep(at, name != NULL ? name : "OP_UNKNOWN", pushedConstant, top);
  }

#undef READ_BYTE
#undef READ_CONSTANT
#undef BINARY_OP
}

InterpretResult interpret(Chunk* chunk) {
  vm.chunk = chunk;
  vm.ip = vm.chunk->code;

  traceBegin();
  traceStep(0, "start", -1, 0);

  return run();
}
