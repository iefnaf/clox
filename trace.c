#include <stdio.h>
#include <time.h>

#include "debug.h"
#include "trace.h"
#include "vm.h"

static FILE* traceFile = NULL;
static int firstStep = 1;

void traceBegin(void) {
  traceFile = fopen("trace.js", "w");
  if (traceFile == NULL) return;

  time_t now = time(NULL);
  struct tm* local = localtime(&now);
  char stamp[32];

  strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", local);

  fprintf(traceFile, "window.CLOX_TRACE = {\n");
  fprintf(traceFile, "  \"generated\": \"%s\",\n", stamp);
  fprintf(traceFile, "  \"steps\": [\n");

  firstStep = 1;
}

void traceStep(int at, const char* event, int constant, double value) {
  if (traceFile == NULL) return;

  int ip = (int)(vm.ip - vm.chunk->code);

  if (!firstStep) fprintf(traceFile, ",\n");
  firstStep = 0;

  fprintf(traceFile, "    {\"at\": %d, \"ip\": %d, \"event\": \"%s\"",
          at, ip, event);
  if (constant >= 0) fprintf(traceFile, ", \"constant\": %d", constant);
  fprintf(traceFile, ", \"value\": %.17g", value);

  fprintf(traceFile, ", \"stack\": [");
  for (Value* slot = vm.stack; slot < vm.stackTop; slot++) {
    if (slot != vm.stack) fprintf(traceFile, ", ");
    fprintf(traceFile, "%.17g", *slot);
  }
  fprintf(traceFile, "]}");
}

void traceEnd(Chunk* chunk) {
  if (traceFile == NULL) return;

  fprintf(traceFile, "\n  ],\n  \"ops\": [");
  for (int code = 0; code < opCount(); code++) {
    if (code > 0) fprintf(traceFile, ", ");
    fprintf(traceFile, "{\"code\": %d, \"name\": \"%s\", \"size\": %d}",
            code, opName((uint8_t)code), opSize((uint8_t)code));
  }

  fprintf(traceFile, "],\n  \"bytes\": [");
  for (int i = 0; i < chunk->count; i++) {
    if (i > 0) fprintf(traceFile, ", ");
    fprintf(traceFile, "%d", chunk->code[i]);
  }

  fprintf(traceFile, "],\n  \"lines\": [");
  for (int i = 0; i < chunk->count; i++) {
    if (i > 0) fprintf(traceFile, ", ");
    fprintf(traceFile, "%d", chunk->lines[i]);
  }

  fprintf(traceFile, "],\n  \"constants\": [");
  for (int i = 0; i < chunk->constants.count; i++) {
    if (i > 0) fprintf(traceFile, ", ");
    fprintf(traceFile, "%.17g", chunk->constants.values[i]);
  }

  fprintf(traceFile, "]\n};\n");

  fclose(traceFile);
  traceFile = NULL;
}
