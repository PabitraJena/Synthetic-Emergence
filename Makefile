CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
LIBS = -lraylib -lopengl32 -lgdi32 -lwinmm -lm

SRC = wolfram_rule_30.c
OUT = a.exe

all:
	$(CC) $(SRC) $(CFLAGS) -o $(OUT) $(LIBS)

run: all
	./$(OUT)

clean:
	rm -rf a.exe