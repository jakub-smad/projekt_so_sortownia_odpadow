CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
TARGET = build/dyspozytor
SOURCES = src/main.c src/waste.c src/config.c src/logger.c src/clock.c
HEADERS = src/waste.h src/config.h src/logger.h src/clock.h

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	mkdir -p build
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
