all: projet

main.o: main.c projet.h
	gcc -c main.c -o main.o

avl.o: avl.c projet.h
	gcc -c avl.c -o avl.o

usine.o: usine.c projet.h
	gcc -c usine.c -o usine.o

projet: main.o avl.o usine.o 
	gcc main.o avl.o usine.o -o projet
	

1 : projet
	./projet 1 

2 : projet
	./projet 2

3 : projet
	./projet 3  
	
clean:
	rm -f *.o 
	rm -f projet
	













