CC = g++
CFLAGS = -Wall -O3 --std=c++11

esercizio_1.1.exe : esercizio_1.1.o ../../RandomGenerator/random.o
	$(CC) ../../RandomGenerator/random.o esercizio_1.1.o -o esercizio_1.1.exe
esercizio_1.1.o : esercizio_1.1.cpp
	$(CC) -c esercizio_1.1.cpp -o esercizio_1.1.o $(CFLAGS)
../../RandomGenerator/random.o : ../../RandomGenerator/random.cpp ../../RandomGenerator/random.h
	$(CC) -c ../../RandomGenerator/random.cpp -o ../../RandomGenerator/random.o $(CFLAGS)
clean :
	rm *.o esercizio_1.1.exe ../../RandomGenerator/seed.out