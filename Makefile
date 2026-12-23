CC = clang
CFLAGS = -Wall -Wextra -std=c11
TARGET = myprog
VERSION = 1.0.0
OBJS = main.o notes.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c notes.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) *.deb
	rm -rf build_deb

test: notes.o tests/test_notes.c
	$(CC) $(CFLAGS) notes.o tests/test_notes.c -o test_runner
	./test_runner
	rm -f test_runner

deb: $(TARGET)
	$(eval ARCH := $(shell dpkg --print-architecture))
	$(eval PKG_DIR := build_deb/$(TARGET)_$(VERSION)_$(ARCH))
	mkdir -p $(PKG_DIR)/DEBIAN $(PKG_DIR)$(PREFIX)/bin
	cp $(TARGET) $(PKG_DIR)$(PREFIX)/bin/
	chmod 0755 $(PKG_DIR)/DEBIAN $(PKG_DIR)$(PREFIX)/bin/$(TARGET)
	printf "Package: $(TARGET)\nVersion: $(VERSION)\nSection: utils\nPriority: optional\nArchitecture: $(ARCH)\nMaintainer: sj8935924-cpu\nDescription: Lightweight C CLI note and file manager for Termux\n" > $(PKG_DIR)/DEBIAN/control
	dpkg-deb --build $(PKG_DIR) $(TARGET)_$(VERSION)_$(ARCH).deb
	rm -rf build_deb
