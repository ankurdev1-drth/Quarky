CC = gcc
CFLAGS = -Wall -Wextra -g
SRC = $(wildcard  src/*.c)

Quarky: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o Quarky

clean:
	rm -f Quarky

