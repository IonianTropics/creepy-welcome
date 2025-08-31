TARGET = ./main

CC := gcc
CFLAGS := -g3 -Wall -Wextra
LDFLAGS := 

CFLAGS += $(shell pkg-config sdl3 --cflags)
LDFLAGS += $(shell pkg-config sdl3 --libs)

$(TARGET): ./main.c
	$(CC) $(CFLAGS) $(LDFLAGS) ./main.c -o $(TARGET)

all: $(TARGET)

clean:
	rm ./main
