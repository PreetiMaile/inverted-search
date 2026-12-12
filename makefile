CC := gcc
CFLAGS := -Wall -Wextra -std=c11
SRCS := $(wildcard *.c)
OBJ := $(patsubst %.c,%.o,$(SRCS))

ifeq ($(OS),Windows_NT)
TARGET := inverted_search.exe
RM_CMD := del /Q *.o $(TARGET) 2>nul
else
TARGET := inverted_search
RM_CMD := rm -f *.o $(TARGET)
endif

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	$(RM_CMD)
