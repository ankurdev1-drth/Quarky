CC = gcc
CFLAGS = -Wall -Wextra -g
LDLIBS = -lreadline
SRC = $(wildcard  src/*.c)

quarky: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o quarky $(LDLIBS)
clean:
	rm -f quarky

