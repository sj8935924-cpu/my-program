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

test: notes.o tests/test_notes.c
	$(CC) $(CFLAGS) notes.o tests/test_notes.c -o test_runner
	./test_runner
	rm -f test_runner
