CC     = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -fsanitize=address,undefined
LDLIBS = -lm

bin/test_rng: bin/rng.o bin/test_rng.o
	$(CC) $(CFLAGS) bin/rng.o bin/test_rng.o -o bin/test_rng $(LDLIBS)

bin/rng.o: rng.c rng.h | bin
	$(CC) $(CFLAGS) -c rng.c -o bin/rng.o

bin/test_rng.o: test_rng.c rng.h | bin
	$(CC) $(CFLAGS) -c test_rng.c -o bin/test_rng.o

bin:
	mkdir -p bin

.PHONY: test clean
test: bin/test_rng
	./bin/test_rng

clean:
	rm -rf bin
