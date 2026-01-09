CC = gcc
CFLAGS = -std=c11 -Wall -Wextra
SRCS = main.c uart_protocol.c
OBJS = $(SRCS:.c=.o)
TARGET = main.exe

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
