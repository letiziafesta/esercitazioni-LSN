#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>

#include "../../RandomGenerator/random.h"

using namespace std;

//funzione per calcolare l'errore statistico
double errore (double, double, int);

int main () {

    //inizializzazione del generatore di numeri casuali
    Random rnd;
    int seed[4];    //array per i seed iniziali
    int p1, p2;     //numeri primi per il generatore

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
    const int M=100000;   //numero totale di lanci
    const int N=100;      //numero di blocchi
    const int L=M/N;      //numero di lanci per blocco

    //array per il calcolo della media
    vector<double> media(N);         //media dei valori in ogni blocco
    vector<double> media2(N);        //quadrato della media
    vector<double> somma_prog(N);    //somma progressiva delle medie
    vector<double> somma2_prog(N);   //somma progressiva dei quadrati delle medie
    vector<double> errore_prog(N);   //errore progresivo

    //array per i cacolo dela media con importance sampling
    vector<double> mediaIS(N);       //media dei valori in ogni blocco IS
    vector<double> media2IS(N);      //quadrato della media IS
    vector<double> somma_progIS(N);  //somma progressiva delle medie IS
    vector<double> somma2_progIS(N); //somma progressiva dei quadrati delle medie IS
    vector<double> errore_progIS(N); //errore progresivo IS

    //calcolo delle medie per ciascun blocco
    for (int i=0; i<N; i++) {
        double somma=0;
        double sommaIS=0;
        for (int j=0; j<L; j++) {

            //metodo diretto: valutazione dell'integranda
            somma+=0.5*M_PI*cos(0.5*M_PI*rnd.Rannyu(0,1));

            //importance sampling
            double x=rnd.IS();
            sommaIS+=(M_PI/4)*cos(0.5*M_PI*x)/(1-x);
        }

        //media e media al quadrato per il blocco corrente
        media[i]=somma/L;
        media2[i]=(somma/L)*(somma/L);
        mediaIS[i]=sommaIS/L;
        media2IS[i]=(sommaIS/L)*(sommaIS/L);
    }

    //file di output con i risultati
    ofstream fout ("es_2.1.txt");

    //calcolo delle medie progressive e degli errori
    somma_prog[0]=media[0];
    somma2_prog[0]=media2[0];
    somma_progIS[0]=mediaIS[0];
    somma2_progIS[0]=media2IS[0];

    for (int i=1; i<N; i++) {
        somma_prog[i]=somma_prog[i-1]+media[i];
        somma2_prog[i]=somma2_prog[i-1]+media2[i];
        somma_progIS[i]=somma_progIS[i-1]+mediaIS[i];
        somma2_progIS[i]=somma2_progIS[i-1]+media2IS[i];
    }

    for (int i=0; i<N; i++) {

        //calcolo della media progressiva
        somma_prog[i]=somma_prog[i]/(i+1);
        somma2_prog[i]=somma2_prog[i]/(i+1);
        errore_prog[i]=errore(somma_prog[i], somma2_prog[i], i);

        //calcolo della media progressiva (con IS)
        somma_progIS[i]=somma_progIS[i]/(i+1);
        somma2_progIS[i]=somma2_progIS[i]/(i+1);
        errore_progIS[i]=errore(somma_progIS[i], somma2_progIS[i], i);

        //scrittura su file: blocco, media, errore, media_IS, errore_IS
        fout<<i+1<<"\t"<<somma_prog[i]<<"\t"<<errore_prog[i]<<"\t"<<somma_progIS[i]<<"\t"<<errore_progIS[i]<<endl;
    }

    fout.close();   //chiude il file di output

    rnd.SaveSeed();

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