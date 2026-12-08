CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = crypt
SOURCES = main.c crypt.c

all: $(TARGET)

$(TARGET): $(SOURCES) crypt.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
