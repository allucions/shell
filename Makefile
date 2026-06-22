# Compiler and compilation flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99

TARGET = main.exe

OBJ = main.o parser.o executor.o

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

main.o: main.c parser.h executor.h
	$(CC) $(CFLAGS) -c main.c

parser.o: parser.c parser.h
	$(CC) $(CFLAGS) -c parser.c

executor.o: executor.c executor.h
	$(CC) $(CFLAGS) -c executor.c

clean:
	del /Q $(OBJ) $(TARGET)
