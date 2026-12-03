.DEFAULT_TARGET = strlib

CC = clang
CFLAGS = -std=c11 -pipe
LDFLAGS =

DEBUG_CFLAGS = $(CFLAGS) -O0 -g

SRC = strlib.c
BIN = strlib

strlib:
	$(CC) $(CFLAGS) $(SRC) -o $(BIN) $(LDFLAGS)

debug:
	$(CC) $(DEBUG_CFLAGS) $(SRC) -o $(BIN) $(LDFLAGS)

clean:
	rm -f $(BIN) a.out
