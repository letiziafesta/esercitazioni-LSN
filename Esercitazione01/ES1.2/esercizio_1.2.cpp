#include <iostream>
#include <cmath>
#include <fstream>

#include "../../RandomGenerator/random.h"

using namespace std;

int main () {

   //inizializzazione del generatore di numeri casuali
   Random rnd;
   int seed[4]; //array per i seed iniziali
   int p1, p2; //numeri primi per il generatore

   //lettura dei numeri primi dal file "Primes"
   ifstream Primes("../../RandomGenerator/Primes");
   if (Primes.is_open()){
      Primes >> p1 >> p2 ;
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

   //array contenente i diversi numeri di estrazioni da mediare: N = 1, 2, 10, 100
   int N[4]={1,2,10,100};

   //matrici per salvare le medie dei 10.000 esperimenti per ciascun N
   double Unif[4][10000]; //distribuzione uniforme
   double Exp[4][10000]; //distribuzione esponenziale (lambda = 1)
   double Lorentz[4][10000]; //distribuzione di Lorentz (gamma = 1)

   //loop su ciascun valore di N (1, 2, 10, 100)
   for (int i=0; i<4; i++) {
      int n=N[i]; //numero di estrazioni da mediare

      //loop su 10.000 esperimenti per ciascun valore di N
      for (int j=0; j<10000; j++) {

         //per ogni esperimento, somma n numeri casuali
         for (int k=0; k<n; k++) {
            Unif[i][j]+=rnd.Rannyu(); //somma n numeri uniformi [0,1)
            Exp[i][j]+=rnd.Exp(1); //somma n numeri esponenziali con lambda = 1
            Lorentz[i][j]+=rnd.Lorentz(1); //somma n numeri Lorentziani con gamma = 1
         }

         //calcola la media delle n estrazioni
         Unif[i][j]/=n;
         Exp[i][j]/=n;
         Lorentz[i][j]/=n;
      }
   }

   //scrive i risultati su file
   ofstream fout("out.txt");

   //ogni riga del file contiene le medie dei 3 tipi di distribuzioni per ciascun N
   for (int j=0; j<10000; j++) {
      for (int i=0; i<4; i++) {
         fout<<Unif[i][j]<<"\t"<<Exp[i][j]<<"\t"<<Lorentz[i][j]<<"\t";
      }
      fout<<endl;
   }

   fout.close(); //chiude il file di output
 
   rnd.SaveSeed(); //salva lo stato del generatore

   return 0;

}
