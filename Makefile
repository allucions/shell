# Compiler and compilation flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c23 -Iinclude 

TARGET = build/main.exe

ifeq ($(DEBUG), 1)
    CFLAGS += -DDEBUG
endif

SRC = src/main.c \
      src/lexer.c \
      src/executor.c

OBJ = build/main.o \
      build/lexer.o \
      build/executor.o

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	del /Q build\*.o build\main.exe 2>NUL

.PHONY: all clean
