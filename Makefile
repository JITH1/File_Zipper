CC = gcc
CFLAGS = -Wall -Wextra

zip.o : main.o file.o Compression.o decomp.o
	$(CC) $(CFLAGS) main.o file.o Compression.o decomp.o -o zip.o
main.o : common.h file.h comp.h
	$(CC) $(CFLAGS) -c main.c
file.o : common.h file.h 
	$(CC) $(CFLAGS) -c file.c
Compression.o : common.h comp.h
	$(CC) $(CFLAGS) -c Compression.c
decomp.o : common.h decomp.h
	$(CC) $(CFLAGS) -c decomp.c	

clean :
	rm -f *.o zip.o
