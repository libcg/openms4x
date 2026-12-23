# Build c166cc.
CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -O2
CPPFLAGS += -I.

.PHONY: all check clean

CC_OBJS = flags.o util.o type.o parse.o sym.o ver.o peep.o asmtext.o long.o struct.o gen.o expr.o asg.o cond.o stmt.o driver.o image.o main.o

all: c166cc

asm.o: asm.c asm.h sfr.inc
	$(CC) $(CFLAGS) $(CPPFLAGS) -c -o $@ asm.c

c166cc: $(CC_OBJS) asm.o
	$(CC) $(CFLAGS) -o $@ $(CC_OBJS) asm.o

%.o: %.c c166cc.h flags.h asm.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<

# Compiler checks: cases are listed in testdata/checks.txt and run by testdata/run_tests.py.
check: c166cc
	python3 testdata/run_tests.py

clean:
	rm -f asm.o $(CC_OBJS) c166cc
