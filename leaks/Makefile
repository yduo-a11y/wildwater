
CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -std=c11 -I.
TARGET  = leak
OBJS    = main_leakv2.o fonction_leakv2.o


all: $(TARGET)


$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)


main_leakv2.o: main_leakv2.c leak.h
	$(CC) $(CFLAGS) -c main_leakv2.c

fonction_leakv2.o: fonction_leakv2.c leak.h
	$(CC) $(CFLAGS) -c fonction_leakv2.c


clean:
	rm -f *.o

fclean: clean
	rm -f $(TARGET)

re: fclean all

