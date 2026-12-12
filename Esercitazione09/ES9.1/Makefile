CC = g++

CFLAGS = -Wall -O3 --std=c++11

esercizio_9.1.exe : esercizio_9.1.o citta.o percorso.o generazione.o ../../RandomGenerator/random.o

	$(CC) ../../RandomGenerator/random.o citta.o percorso.o generazione.o esercizio_9.1.o -o esercizio_9.1.exe

esercizio_9.1.o : esercizio_9.1.cpp
	$(CC) -c esercizio_9.1.cpp -o esercizio_9.1.o $(CFLAGS)

citta.o : citta.cpp citta.h
	$(CC) -c citta.cpp -o citta.o $(CFLAGS)

percorso.o : percorso.cpp percorso.h citta.h
	$(CC) -c percorso.cpp -o percorso.o $(CFLAGS)

generazione.o : generazione.cpp generazione.h percorso.h citta.h
	$(CC) -c generazione.cpp -o generazione.o $(CFLAGS)

../../RandomGenerator/random.o : ../../RandomGenerator/random.cpp ../../RandomGenerator/random.h
	$(CC) -c ../../RandomGenerator/random.cpp -o ../../RandomGenerator/random.o $(CFLAGS)

clean :
	rm *.o esercizio_9.1.exe ../../RandomGenerator/seed.out