all: projet

main.o: main.c projet.h
	gcc -c main.c -o main.o

avl.o: avl.c projet.h
	gcc -c avl.c -o avl.o

usine.o: usine.c projet.h
	gcc -c usine.c -o usine.o

projet-eau.o: projet-eau.c projet.h
	gcc -c projet-eau.c -o projet-eau.o

projet: main.o avl.o usine.o projet-eau.o 
	gcc main.o avl.o usine.o projet-eau.o 
	
clean:
	rm -f *.o
	rm -f projet













