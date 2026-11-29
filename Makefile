CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude
TARGET = btmp-contador
GENERA = generar-prueba

SRCS = $(wildcard src/*.c)

all: $(TARGET) $(GENERA)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

$(GENERA): tools/generar_prueba.c
	$(CC) $(CFLAGS) -o $(GENERA) tools/generar_prueba.c

clean:
	rm -f $(TARGET) $(GENERA)

.PHONY: all clean