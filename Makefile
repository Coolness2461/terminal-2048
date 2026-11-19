CC = gcc
CFLAGS = -Wall -g

program: game2048.o utility.o
		$(CC) $(CFLAGS) -o game2048 game2048.o utility.o

game2048.o: src/game2048.c src/utility.h
		$(CC) $(CFLAGS) -c src/game2048.c

utility.o: src/utility.c src/utility.h
		$(CC) $(CFLAGS) -c src/utility.c

clean:
		rm -f *.o game2048