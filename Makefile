CC = gcc

CFLAGS = -Wall -Wextra -Iinclude -pthread

SRC = $(shell find src -type f -name '*.c')

TARGET = intellisched

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
