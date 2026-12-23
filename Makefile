CC = clang
CFLAGS = -Wall -Wextra -std=c11
TARGET = myprog
OBJS = main.o notes.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c notes.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

test: notes.o tests/test_notes.c
	$(CC) $(CFLAGS) notes.o tests/test_notes.c -o test_runner
	./test_runner
	rm -f test_runner
