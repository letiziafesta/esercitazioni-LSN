#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>

#include "../../RandomGenerator/random.h"

using namespace std;

//funzione per calcolare l'errore statistico
double errore (double, double, int);


//funzione per generare un angolo casuale tra -π/2 e π/2
double angolo(Random&);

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

   //parametri dell'esperimento
   const int M=100000; //numero totale di lanci dell'ago
   const int N=100; //numero di blocchi
   const int L=M/N; //numero di lanci per blocco

   const double l=20; //lunghezza dell'ago
   const double d=21; //distanza tra le linee (maggiore di l per validità dell'esperimento)

   //array per memorizzare medie e statistiche
   vector<double> media(N);
   vector<double> media2(N);
   vector<double> somma_prog(N);
   vector<double> somma2_prog(N);
   vector<double> errore_prog(N);

   //ciclo su ciascun blocco
   for (int i=0; i<N; i++) {

      int Nhit=0; //numero di volte che l'ago attraversa una linea

      for (int j=0; j<L; j++) {
         double r=rnd.Rannyu(-d/2,d/2); //distanza del centro dell'ago dalla linea più vicina
         double theta=angolo(rnd); //angolo dell’ago rispetto alla verticale

         //verifica se l'ago attraversa una linea
         if (l*cos(theta)>(d-2*abs(r))) {
            Nhit++;
         }
      }

      //stima di pi greco per il blocco corrente
      media[i]=2*l*L/(Nhit*d);
      media2[i]=media[i]*media[i];   
   }

   ofstream fout ("pi_greco.txt"); //file di output dei risultati

   //calcolo delle medie progressive e degli errori
   somma_prog[0]=media[0];
   somma2_prog[0]=media2[0];
   for (int i=1; i<N; i++) {
      somma_prog[i]=somma_prog[i-1]+media[i];
      somma2_prog[i]=somma2_prog[i-1]+media2[i];
   }

   for (int i=0; i<N; i++) {
      somma_prog[i]=somma_prog[i]/(i+1);
      somma2_prog[i]=somma2_prog[i]/(i+1);
      errore_prog[i]=errore(somma_prog[i], somma2_prog[i], i);

      fout<<i+1<<"\t"<<somma_prog[i]<<"\t"<<errore_prog[i]<<"\n";

   }

   fout.close();
 
   rnd.SaveSeed(); //salva lo stato del generatore per riproducibilità

   return 0;

}

//funzione per calcolare l'errore statistico
double errore (double media, double media2, int n) {
   if (n==0) {
       return 0;
   }
   else {
       return sqrt((media2-media*media)/n);
   }
}

//funzione per generare un angolo uniforme tra -π/2 e π/2
double angolo (Random &rnd) {
   double x;
   double y;
   double theta;
   do {
      x=rnd.Rannyu(-1,1);
      y=rnd.Rannyu(-1,1);
      theta=atan2(y,x); //angolo tra il punto (x,y) e l’asse x
   }
   while ((x*x+y*y)>1); //rifiuta i punti fuori dal cerchio unitario
   return theta/2; //restituisce un angolo tra -π/2 e π/2
}