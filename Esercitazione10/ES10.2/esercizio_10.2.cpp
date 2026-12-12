#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>
#include <string>
#include <mpi.h>

#include "../../RandomGenerator/random.h"

#include "citta.h"
#include "percorso.h"
#include "generazione.h"

using namespace std;

int main (int argc, char* argv[]) {

   int size;
   int rank;

   MPI_Init(&argc, &argv);
   MPI_Comm_size(MPI_COMM_WORLD, &size);
   MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    
   if (size > 11) {
      if (rank == 0) {
         cerr << "Errore: puoi usare al massimo 11 processi." << endl;
      }

      MPI_Finalize();
      return 1;
   }

   cout << "rank = " << rank << ", size = " << size << endl;

   //inizializzazione del generatore di numeri casuali
   Random rnd;
   int seed[4];    //array per i seed iniziali
   int p1, p2;     //numeri primi per il generatore

   //lettura dei numeri primi dal file "Primes"
   ifstream Primes("../../RandomGenerator/Primes");
   if (Primes.is_open()){
      for (int i = 0; i <= rank; i++) {
         Primes >> p1 >> p2;
      }
   } else cerr << "PROBLEM: Unable to open Primes" << endl;
   Primes.close();
 
   //lettura del seed dal file "seed.in"
   ifstream input("../../RandomGenerator/seed.in");
   string property;
   if (input.is_open()){
      while ( !input.eof() ){
         input >> property;
         if( property == "RANDOMSEED" ){
            input >> seed[0] >> seed[1] >> seed[2] >> seed[3];
            rnd.SetRandom(seed,p1,p2);
         }
      }
      input.close();
   } else cerr << "PROBLEM: Unable to open seed.in" << endl;
    
    
   // Numero città
   const int N = 110;

   // Vettori delle coordinate geografiche
   vector<double> longitudine(N);
   vector<double> latitudine(N);

   // Solo il processo 0 legge il file
   if (rank == 0) {
      
      ifstream file("cap_prov_ita.dat");

      if (!file.is_open()) {
         cerr << "Errore: impossibile aprire cap_prov_ita.dat" << endl;
         MPI_Abort(MPI_COMM_WORLD, 1);
      }

      for (int i = 0; i < N; i++) {
         if (!(file >> longitudine[i] >> latitudine[i])) {
               cerr << "Errore nella lettura della città " << i << endl;
               MPI_Abort(MPI_COMM_WORLD, 1);
         }
      }

      file.close();
   }

   // Distribuisco le longitudini a tutti i processi
   MPI_Bcast(longitudine.data(), N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

   // Distribuisco le latitudini a tutti i processi
   MPI_Bcast(latitudine.data(), N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

   // Ogni processo costruisce la stessa mappa
   vector<Citta> citta(N);

   for (int i = 0; i < N; i++) {
      citta[i].set_x(longitudine[i]);
      citta[i].set_y(latitudine[i]);
   }


   // Creo la prima generazione
   const int Npop=200;

   vector<Percorso> popolazione;

   for (int n=0; n<Npop; n++) {
      
      Percorso percorso(N);

      // Creo un percorso con tutti gli interi da 0 a N-1
      vector<int> vettore(N);

      for (int i=0; i<N; i++) {
         vettore[i]=i;
      }

      // Mescolo gli indici lasciando sempre 0 al primo posto

      for (int i=1; i<N; i++) {
         
         int j=int(rnd.Rannyu(1,N));
         int temporaneo=vettore[i];
         vettore[i]=vettore[j];
         vettore[j]=temporaneo;
      }

      percorso.set_percorso(vettore);

      // Controllo che il percorso sia valido
      if (!percorso.controllo()) {
        cout << "ERRORE: percorso non valido" << endl;
      }

      popolazione.push_back(percorso);

   }

   Generazione generazione(Npop);
   generazione.set_generazione(popolazione);

   // Evoluzione delle generazioni
   const int Ngen=10000;
   const int Nmigr=20;
   
   string nome_risultati = "risultati_" + to_string(rank) + ".dat";
   string nome_best ="best_" + to_string(rank) + ".dat";
   ofstream out(nome_risultati);

   out<<"#\t"<<"l_best\t"<<"l_media"<<endl;

   for (int i = 0; i < Ngen; i++) {
      
      // 1. Evoluzione del continente
      generazione.evolvi(citta, rnd);
      generazione.ordina(citta);

      // 2. MIGRAZIONE: ogni Nmigr generazioni
      if (size > 1 && (i + 1) % Nmigr == 0) {
         
         // FASE 1: creo un ordine casuale dei continenti
         vector<int> ordine(size);

         if (rank == 0) {
            for (int k = 0; k < size; k++) {
               ordine[k] = k;
            }

            // Mescolo i ranghi
            for (int k = size - 1; k > 0; k--) {
               int j = int(rnd.Rannyu(0, k + 1));
               swap(ordine[k], ordine[j]);
            }
         }

         // Comunico l'ordine a tutti i processi
         MPI_Bcast(ordine.data(), size, MPI_INT, 0, MPI_COMM_WORLD);

         // Salvo il mio percorso migliore prima degli scambi
         vector<int> migliore = generazione.get_generazione()[0].get_percorso();

         // Buffer per il percorso che riceverò
         vector<int> ricevuto(N);

         // FASE 2: gestisco i collegamenti consecutivi
         // ordine[0] -> ordine[1] -> ... -> ordine[size-1]

         for (int k = 0; k < size - 1; k++) {

            int mittente = ordine[k];
            int destinatario = ordine[k + 1];

            if (rank == mittente) {
               MPI_Send(migliore.data(), N, MPI_INT, destinatario, 0, MPI_COMM_WORLD);
            }

            if (rank == destinatario) {
               MPI_Recv(ricevuto.data(), N, MPI_INT, mittente, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            }

            // Tutti aspettano che lo scambio sia terminato
            MPI_Barrier(MPI_COMM_WORLD);
         }

         // FASE 3: chiudo il cerchio
         // L'ultimo continente invia al primo

         int ultimo = ordine[size - 1];
         int primo = ordine[0];

         if (rank == ultimo) {
            MPI_Send(migliore.data(), N, MPI_INT, primo, 0, MPI_COMM_WORLD);
         }

         if (rank == primo) {
            MPI_Recv(ricevuto.data(), N, MPI_INT, ultimo, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
         }

         MPI_Barrier(MPI_COMM_WORLD);

         // FASE 4: sostituisco il percorso peggiore
         Percorso migrante(N);
         migrante.set_percorso(ricevuto);

         if (!migrante.controllo()) {
            cerr << "Percorso migrante non valido, rank " << rank << endl;
            MPI_Abort(MPI_COMM_WORLD, 1);
         }

         vector<Percorso> pop = generazione.get_generazione();

         pop.back() = migrante;

         generazione.set_generazione(pop);
         generazione.ordina(citta);
      
      }

      // 3. Calcolo delle statistiche dopo l'eventuale migrazione
      double somma = 0;

      for (int j = 0; j < Npop/2; j++) {
        somma += generazione.get_generazione()[j].lunghezza(citta);
      }

      double media = 2.0 * somma / Npop;

      out << i+1 << "\t" << generazione.get_generazione()[0].lunghezza(citta) << "\t" << media << endl;
   }

   out.close();

   // Stampa percorsi migliori
   generazione.get_generazione()[0].stampa_percorso(citta, nome_best);

   vector<int> percorso_best;

   // Il processo 0 parte dal proprio percorso migliore
   double l_best;

   if (rank == 0) {
      percorso_best = generazione.get_generazione()[0].get_percorso();

      Percorso p_best(N);
      p_best.set_percorso(percorso_best);

      l_best = p_best.lunghezza(citta);

      // Ricevo i percorsi migliori dagli altri continenti
      for (int p = 1; p < size; p++) {

         vector<int> percorso_ricevuto(N);

         MPI_Recv(percorso_ricevuto.data(), N, MPI_INT, p, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

         Percorso candidato(N);
         candidato.set_percorso(percorso_ricevuto);

         double l = candidato.lunghezza(citta);

         if (l < l_best) {
            l_best = l;
            percorso_best = percorso_ricevuto;
         }
      }

      // Salvo il migliore globale
      Percorso finale(N);
      finale.set_percorso(percorso_best);
      finale.stampa_percorso(citta, "best_globale.dat");

      cout << "Lunghezza migliore globale: " << l_best << endl;
   }
   else {
      // Ogni altro processo invia il proprio percorso migliore
      vector<int> percorso_locale = generazione.get_generazione()[0].get_percorso();

      MPI_Send(percorso_locale.data(), N, MPI_INT, 0, 0, MPI_COMM_WORLD);
   }  

   MPI_Finalize();

   return 0;
}