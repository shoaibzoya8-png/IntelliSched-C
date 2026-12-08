CC = gcc

CFLAGS = -Wall -Wextra -Iinclude

SRC = $(shell find src -type f -name '*.c')

TARGET = intellisched

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) -lm

test: $(TARGET)
	bash tests/run_tests.sh

clean:
	rm -f $(TARGET) results.csv

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run test
