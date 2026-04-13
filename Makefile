CC = clang
CFLAGS = -O2 -Wall -Wno-unused-function $(shell sdl2-config --cflags)
LDFLAGS = $(shell sdl2-config --libs)
SOURCES = main.c game.c render.c
OBJECTS = $(SOURCES:.c=.o)
TARGET = HappyQQT
RES_DIR = ./res

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c game.h render.h
	$(CC) $(CFLAGS) -c -o $@ $<

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)
