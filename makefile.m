CC=gcc
CFLAGS=-Wall -Wextra -std=c11

OBJ=main.o usine.o avl.o

all: projet

projet: $(OBJ)
	$(CC) $(CFLAGS) -o projet $(OBJ)

main.o: main.c usine.h
	$(CC) $(CFLAGS) -c main.c

usine.o: usine.c usine.h avl.h
	$(CC) $(CFLAGS) -c usine.c

avl.o: avl.c avl.h usine.h
	$(CC) $(CFLAGS) -c avl.c

clean:
	rm -f *.o projet
