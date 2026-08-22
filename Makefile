CC = gcc
CFLAGS = -Wall -Wextra -std=c11

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

TARGET = fahh

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET) -lSDL2

clean:
	rm -f $(OBJ) $(TARGET)
