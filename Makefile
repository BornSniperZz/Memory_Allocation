CC = gcc
CFLAGS = -Wall -std=c11

my_malloc: malloc.c testing.c
	gcc $(CFLAGS) -o my_malloc malloc.c testing.c

clean:
	rm -f my_malloc