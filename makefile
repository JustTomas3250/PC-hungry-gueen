CC = gcc
CFLAGS = -Wall -Wextra -g
TARGET = dama
OBJS = main.c commands.c errors.c

.PHONY: all clean
all: $(TARGET)

%.o: %.c
	$(CC) -c $< -o $@ $(CFLAGS)

$(TARGET): $(OBJS)
	$(CC) $^ -o $@ $(CFLAGS)

clean:
	rm -f $(OBJS) $(TARGET)