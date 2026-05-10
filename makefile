CC = cc
CFLAGS = -Wall -Wextra -pedantic

.PHONY: all clean

all: shlb

shlb: main.c
	$(CC) $(CFLAGS) main.c -o shlb

clean:
	rm -f shlb