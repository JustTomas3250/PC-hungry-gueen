CC = gcc
CFLAGS = -Wall -Wextra -g
TARGET = dama.exe
OBJS = main.o commands.o errors.o game.o files.o minimax.o

.PHONY: all clean
all: $(TARGET)

%.o: %.c
	$(CC) -c $< -o $@ $(CFLAGS)

$(TARGET): $(OBJS)
	$(CC) $^ -o $@ $(CFLAGS)

clean:
	rm -f $(OBJS) $(TARGET)