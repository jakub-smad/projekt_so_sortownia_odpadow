CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
TARGET = build/dyspozytor
SOURCES = src/main.c src/waste.c src/config.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	mkdir -p build
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
