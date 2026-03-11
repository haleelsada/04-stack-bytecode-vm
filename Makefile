CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g
TARGET  = vm
ASSEMBLER = assembler

BUILD_DIR = ./src/
SRCS = stack.c callstack.c loader.c vm.c main.c
BUILD_SRCS = $(addprefix $(BUILD_DIR), $(SRCS))

OBJS = $(BUILD_SRCS:.c=.o)

.PHONY: all clean

all: $(TARGET) $(ASSEMBLER)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(ASSEMBLER): ./src/assembler.c
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(OBJS) $(TARGET) $(ASSEMBLER) ./tests/valid/*.bc ./tests/invalid/*.bc
