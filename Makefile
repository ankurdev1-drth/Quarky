CC = gcc
CFLAGS = -Wall -Wextra -g
SRC = $(wildcard  src/*.c)

quarky: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o quarky

clean:
	rm -f quarky

