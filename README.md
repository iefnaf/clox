# clox

A bytecode virtual machine for [Lox][book], written in C11 as a hands-on walk
through *Crafting Interpreters* by Robert Nystrom — plus a dependency-free,
single-file visualizer that replays bytecode execution step by step in the
browser.

[book]: https://craftinginterpreters.com/

## Status

Work in progress, roughly tracking the book's clox chapters:

| Component | State |
| --- | --- |
| Scanner | Done — full Lox token set; the REPL and file runner currently echo scanned tokens |
| Compiler | In progress — currently a token-echo stub; bytecode emission is the next milestone |
| Bytecode VM | Core loop in place — constants, arithmetic, negation, `return`, on a 256-slot value stack |
| Disassembler | Done — opcode table and source-line annotations |
| Tracer + visualizer | Done — every VM step is recorded to `trace.js` and replayable in the browser |

Once the compiler starts emitting bytecode, programs run through `./clox` will
flow from scanner to compiler to VM, disassembly, and trace, end to end.

## Build & run

Any C11 compiler works — on macOS, the stock Apple clang is enough.

    make run

or build directly:

    cc -std=c11 -Wall *.c -o clox

Usage:

    ./clox                # REPL
    ./clox path/to/script # run a file

## Project layout

| File | Role |
| --- | --- |
| `main.c` | Entry point — REPL and file runner, with exit codes for compile/runtime errors |
| `scanner.c` / `scanner.h` | Tokenizer for the full Lox token set |
| `compiler.c` / `compiler.h` | Front end — currently echoes scanned tokens |
| `chunk.c` / `chunk.h` | Bytecode chunks — code, line table, constant pool |
| `value.c` / `value.h` | Value type and constant arrays |
| `memory.c` / `memory.h` | Allocation and free macros |
| `vm.c` / `vm.h` | Stack-based VM and instruction dispatch |
| `debug.c` / `debug.h` | Disassembler and opcode table |
| `trace.c` / `trace.h` | Execution tracer, exports to `trace.js` |
| `visualizer.html` | Single-file execution visualizer — zero dependencies, runs offline |

## Visualizer

Open `visualizer.html` in a browser. It loads `trace.js` from the same directory
and replays the recorded run: instructions with operands, raw bytes, the operand
stack, the constant pool, and program output. Step back and forth, reset,
autoplay, or click any instruction to jump straight to that step.

The VM writes `trace.js` to the project root. After rerunning the binary, hit
**Reload** in the top-right corner of the page to pick up the fresh trace; if
`trace.js` is missing, the page reports it.

`clox` and `trace.js` are build artifacts and stay out of version control.

## Opcodes

Implemented: `OP_CONSTANT`, `OP_ADD`, `OP_SUBTRACT`, `OP_MULTIPLY`,
`OP_DIVIDE`, `OP_NEGATE`, `OP_RETURN`.

Adding a new opcode touches three places:

1. `chunk.h` — extend the `OpCode` enum.
2. `debug.c` — register the name in `opName()`, its operand size in `opSize()`,
   and a formatting case in `disassembleInstruction()`.
3. `vm.c` — add a case to the dispatch loop in `run()`.

Tracing and the visualizer pick up new opcodes automatically from the exported
opcode table — no extra wiring needed.
