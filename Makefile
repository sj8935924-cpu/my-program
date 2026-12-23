CC = clang
CFLAGS = -Wall -Wextra -O2
TARGET = $(PREFIX)/bin/myprog

all:
	$(CC) $(CFLAGS) main.c -o $(TARGET)
