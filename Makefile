CC = gcc
CFLAGS = -g -std=c11 -Wall
TARGET = curses
SRC = main.c
OBJ = main.o


$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ) -lncurses

$(OBJ): $(SRC)
	$(CC) $(CFLAGS) -o $(OBJ) -c $(SRC) -lncurses

clean:
	rm -f $(TARGET) $(OBJ)


.PHONY: all clean
