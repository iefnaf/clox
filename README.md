# clox

[![CI](https://github.com/iefnaf/clox/actions/workflows/ci.yml/badge.svg)](https://github.com/iefnaf/clox/actions/workflows/ci.yml)
[![C](https://img.shields.io/badge/C-11-A8B9CC?logo=c&logoColor=white)](https://www.open-std.org/jtc1/sc22/wg14/)
[![Platforms](https://img.shields.io/badge/platform-macOS%20%7C%20Linux-lightgrey)](https://github.com/iefnaf/clox/actions/workflows/ci.yml)
[![Crafting Interpreters](https://img.shields.io/badge/based%20on-Crafting%20Interpreters-e0533d)](https://craftinginterpreters.com/)
[![License: MIT](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

A bytecode virtual machine for [Lox](https://craftinginterpreters.com/),
written in C11 while working through
[*Crafting Interpreters*](https://craftinginterpreters.com/).

![A Lox program feeds through the scanner, into the compiler, and out to the VM](docs/pipeline-sketch.png)

## Status

- **Scanner** — done; full Lox token set
- **Compiler** — in progress; echoes tokens for now, bytecode emission is next
- **VM** — constants, arithmetic, negation, `return`, over a fixed value stack
- **Disassembler** — done, with source-line annotations

## Build & run

    make
    ./clox                # REPL
    ./clox script.lox     # run a file

Any C11 compiler works (clang or gcc).

## Project layout

    main.c              entry point: REPL and file runner
    scanner.c / .h      tokenizer; full Lox token set
    compiler.c / .h     front end; currently echoes tokens
    chunk.c / .h        bytecode chunks: code, line table, constant pool
    value.c / .h        value type and constant arrays
    memory.c / .h       allocation macros
    vm.c / .h           stack-based VM and dispatch loop
    debug.c / .h        disassembler

## Adding an opcode

1. `chunk.h` — extend the `OpCode` enum
2. `debug.c` — add a case to `disassembleInstruction()`
3. `vm.c` — add a case to the dispatch loop in `run()`
