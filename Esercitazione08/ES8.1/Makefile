CC = g++
CFLAGS = -Wall -O3 --std=c++11

esercizio_8.1.exe : esercizio_8.1.o ../../RandomGenerator/random.o
	$(CC) ../../RandomGenerator/random.o esercizio_8.1.o -o esercizio_8.1.exe
esercizio_8.1.o : esercizio_8.1.cpp
	$(CC) -c esercizio_8.1.cpp -o esercizio_8.1.o $(CFLAGS)
../../RandomGenerator/random.o : ../../RandomGenerator/random.cpp ../../RandomGenerator/random.h
	$(CC) -c ../../RandomGenerator/random.cpp -o ../../RandomGenerator/random.o $(CFLAGS)
clean :
	rm *.o esercizio_8.1.exe ../../RandomGenerator/seed.out