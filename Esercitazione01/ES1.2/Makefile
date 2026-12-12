CC = g++
CFLAGS = -Wall -O3 --std=c++11

esercizio_1.2.exe : esercizio_1.2.o ../../RandomGenerator/random.o
	$(CC) ../../RandomGenerator/random.o esercizio_1.2.o -o esercizio_1.2.exe
esercizio_1.2.o : esercizio_1.2.cpp
	$(CC) -c esercizio_1.2.cpp -o esercizio_1.2.o $(CFLAGS)
../../RandomGenerator/random.o : ../../RandomGenerator/random.cpp ../../RandomGenerator/random.h
	$(CC) -c ../../RandomGenerator/random.cpp -o ../../RandomGenerator/random.o $(CFLAGS)
clean :
	rm *.o esercizio_1.2.exe ../../RandomGenerator/seed.out