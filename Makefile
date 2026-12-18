CC ?= cc
CFLAGS ?= -std=c11 -Wall
SRCS := $(wildcard *.c)
HDRS := $(wildcard *.h)

clox: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) $(SRCS) -o clox

run: clox
	./clox

clean:
	rm -f clox trace.js

.PHONY: run clean
