# CAST-128 in C
# Written by Steve Reid <sreid@sea-to-sky.net>
# 100% Public Domain - no warranty
# Released 1997.10.11
# Updated: Added CLI utility

CC = gcc
CFLAGS = -O2 -Wall -Wextra -std=c99
LDFLAGS = 

# Executable names
TARGET = cast128
TEST_TARGET = casttest

# Object files
OBJS = cast.o cast_cli.o
TEST_OBJS = cast.o casttest.o

# Default target - build CLI utility
all: $(TARGET)

# Build main CLI utility
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LDFLAGS)
	@echo ""
	@echo "===================================="
	@echo "Build completed successfully!"
	@echo "Executable: $(TARGET)"
	@echo "===================================="

# Build and run test program
test: $(TEST_TARGET)
	@echo ""
	@echo "Running tests..."
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJS)
	$(CC) $(CFLAGS) -o $(TEST_TARGET) $(TEST_OBJS) $(LDFLAGS)

# Compile object files
cast.o: cast.c cast.h cast_sboxes.h
	$(CC) $(CFLAGS) -c cast.c

cast_cli.o: cast_cli.c cast.h
	$(CC) $(CFLAGS) -c cast_cli.c

casttest.o: casttest.c cast.h
	$(CC) $(CFLAGS) -c casttest.c

# Clean build artifacts
clean:
	rm -f *.o *.core $(TARGET) $(TEST_TARGET)

# Install to system
install: $(TARGET)
	install -d $(DESTDIR)/usr/local/bin
	install -m 755 $(TARGET) $(DESTDIR)/usr/local/bin/

# Uninstall
uninstall:
	rm -f $(DESTDIR)/usr/local/bin/$(TARGET)

.PHONY: all test clean install uninstall

