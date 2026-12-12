CC = g++
CFLAGS = -Wall -O3 --std=c++11

esercizio_1.3.exe : esercizio_1.3.o ../../RandomGenerator/random.o
	$(CC) ../../RandomGenerator/random.o esercizio_1.3.o -o esercizio_1.3.exe
esercizio_1.3.o : esercizio_1.3.cpp
	$(CC) -c esercizio_1.3.cpp -o esercizio_1.3.o $(CFLAGS)
../../RandomGenerator/random.o : ../../RandomGenerator/random.cpp ../../RandomGenerator/random.h
	$(CC) -c ../../RandomGenerator/random.cpp -o ../../RandomGenerator/random.o $(CFLAGS)
clean :
	rm *.o esercizio_1.3.exe ../../RandomGenerator/seed.out