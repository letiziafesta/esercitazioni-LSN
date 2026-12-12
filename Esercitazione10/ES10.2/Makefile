CC = mpicxx

CFLAGS = -Wall -O3 -std=c++11

esercizio_10.2.exe : esercizio_10.2.o citta.o percorso.o generazione.o ../../RandomGenerator/random.o
	$(CC) ../../RandomGenerator/random.o citta.o percorso.o generazione.o esercizio_10.2.o -o esercizio_10.2.exe

esercizio_10.2.o : esercizio_10.2.cpp
	$(CC) -c esercizio_10.2.cpp -o esercizio_10.2.o $(CFLAGS)

citta.o : citta.cpp citta.h
	$(CC) -c citta.cpp -o citta.o $(CFLAGS)

percorso.o : percorso.cpp percorso.h citta.h
	$(CC) -c percorso.cpp -o percorso.o $(CFLAGS)

generazione.o : generazione.cpp generazione.h percorso.h citta.h
	$(CC) -c generazione.cpp -o generazione.o $(CFLAGS)

../../RandomGenerator/random.o : ../../RandomGenerator/random.cpp ../../RandomGenerator/random.h
	$(CC) -c ../../RandomGenerator/random.cpp -o ../../RandomGenerator/random.o $(CFLAGS)

clean :
	rm -f *.o esercizio_10.2.exe ../../RandomGenerator/seed.out
