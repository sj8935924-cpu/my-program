CC = clang
CFLAGS = -Wall -Wextra -O2
TARGET = $(PREFIX)/bin/myprog
SRCS = main.c notes.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c notes.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)
