CC = gcc
CFLAGS = -g -std=c11 -Wall
TARGET = curses
SRC = main.c
OBJ = main.o


$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ) -lncurses

main.o: main.c
	$(CC) $(CFLAGS) -o main.o -c main.c

clean:
	rm -f $(TARGET) $(OBJ)


.PHONY: all clean
