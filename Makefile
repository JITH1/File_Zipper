CC = gcc
CFLAGS = -Wall -Wextra

zip.o : main.o file.o Compression.o
	$(CC) $(CFLAGS) main.o file.o Compression.o -o zip.o
main.o : common.h file.h comp.h
	$(CC) $(CFLAGS) -c main.c
file.o : common.h file.h 
	$(CC) $(CFLAGS) -c file.c
Compression.o : common.h comp.h
	$(CC) $(CFLAGS) -c Compression.c

clean :
	rm -f *.o zip.o
