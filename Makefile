CC = gcc

CFLAGS = -lncurses -g -Wall -Wextra -Iinclude -O2

TARGET = clitype

SRCS = $(wildcard src/*.c)

OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "Build complete! Run with ./$(TARGET)"

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
	@echo "Cleaned up project files."

.PHONY: all clean
