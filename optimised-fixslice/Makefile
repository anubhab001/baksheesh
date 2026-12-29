CC = gcc
CFLAGS = -std=c99 -O3 -Wall -Wextra

test: correctness_test
	./correctness_test

correctness_test: correctness_test.c baksheesh_gift_fixslice.c baksheesh_gift_fixslice.h
	$(CC) $(CFLAGS) -o $@ correctness_test.c baksheesh_gift_fixslice.c

clean:
	rm -f correctness_test

.PHONY: test clean
