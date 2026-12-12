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


    // Parametri del problema (Black-Scholes)
    const double S0=100;
    const double K=100;
    const double T=1;
    const double r=0.1;
    const double sigma=0.25;

    // Parametri discretizzazione
    const int n_steps=100;
    const double dt=T/n_steps;

    // Parametri Monte Carlo
    const int M=1000000;
    const int N=100;
    const int L=M/N;

    // Vettori per metodo diretto

    vector<double> mediaC(N);
    vector<double> media2C(N);
    vector<double> sommaC_prog(N);
    vector<double> somma2C_prog(N);
    vector<double> erroreC_prog(N);

    vector<double> mediaP(N);
    vector<double> media2P(N);
    vector<double> sommaP_prog(N);
    vector<double> somma2P_prog(N);
    vector<double> erroreP_prog(N);

    // Vettori per metodo discretizzato

    vector<double> mediaC_discreto(N);
    vector<double> media2C_discreto(N);
    vector<double> sommaC_prog_discreto(N);
    vector<double> somma2C_prog_discreto(N);
    vector<double> erroreC_prog_discreto(N);

    vector<double> mediaP_discreto(N);
    vector<double> media2P_discreto(N);
    vector<double> sommaP_prog_discreto(N);
    vector<double> somma2P_prog_discreto(N);
    vector<double> erroreP_prog_discreto(N);

    // Simulazione Monte Carlo

    for (int i=0; i<N; i++) {

        double sommaC=0;
        double sommaP=0;
        double sommaC_discreto=0;
        double sommaP_discreto=0;

        for (int j=0; j<L; j++) {

            // Metodo diretto
            double ST=S0*exp((r-0.5*sigma*sigma)*T+sigma*rnd.Gauss(0,1)*sqrt(T));
            // Profitti Call e Put scontati
            sommaC+=exp(-r*T)*max(0.0, (ST-K));
            sommaP+=exp(-r*T)*max(0.0, (K-ST));

            // Metodo discretizzato
            double S=S0;
            // Evoluzione temporale step-by-step
            for (int k=0; k<n_steps; k++) {
                S*=exp((r-0.5*sigma*sigma)*dt+sigma*rnd.Gauss(0,1)*sqrt(dt));
            }
            double ST_discreto=S;
            // Profitti Call e Put scontati (discretizzato)
            sommaC_discreto+=exp(-r*T)*max(0.0, (ST_discreto-K));
            sommaP_discreto+=exp(-r*T)*max(0.0, (K-ST_discreto));
        }

        // Medie per blocco (diretto)
        mediaC[i]=sommaC/L;
        media2C[i]=(sommaC/L)*(sommaC/L);
        mediaP[i]=sommaP/L;
        media2P[i]=(sommaP/L)*(sommaP/L);

        // Medie per blocco (discretizzato)
        mediaC_discreto[i]=sommaC_discreto/L;
        media2C_discreto[i]=(sommaC_discreto/L)*(sommaC_discreto/L);
        mediaP_discreto[i]=sommaP_discreto/L;
        media2P_discreto[i]=(sommaP_discreto/L)*(sommaP_discreto/L);
    }

    // Calcolo medie progressive

    ofstream fout("es_3.1.txt");

    // Inizializzazione primo blocco

    sommaC_prog[0]=mediaC[0];
    somma2C_prog[0]=media2C[0];
    sommaP_prog[0]=mediaP[0];
    somma2P_prog[0]=media2P[0];

    sommaC_prog_discreto[0]=mediaC_discreto[0];
    somma2C_prog_discreto[0]=media2C_discreto[0];
    sommaP_prog_discreto[0]=mediaP_discreto[0];
    somma2P_prog_discreto[0]=media2P_discreto[0];

    // Somme cumulative
    for (int i=1; i<N; i++) {
        sommaC_prog[i]=sommaC_prog[i-1]+mediaC[i];
        somma2C_prog[i]=somma2C_prog[i-1]+media2C[i];
        sommaP_prog[i]=sommaP_prog[i-1]+mediaP[i];
        somma2P_prog[i]=somma2P_prog[i-1]+media2P[i];

        sommaC_prog_discreto[i]=sommaC_prog_discreto[i-1]+mediaC_discreto[i];
        somma2C_prog_discreto[i]=somma2C_prog_discreto[i-1]+media2C_discreto[i];
        sommaP_prog_discreto[i]=sommaP_prog_discreto[i-1]+mediaP_discreto[i];
        somma2P_prog_discreto[i]=somma2P_prog_discreto[i-1]+media2P_discreto[i];
    }

    // Output finale con errori
    for (int i=0; i<N; i++) {

        // Metodo diretto

        sommaC_prog[i]=sommaC_prog[i]/(i+1);
        somma2C_prog[i]=somma2C_prog[i]/(i+1);
        erroreC_prog[i]=errore(sommaC_prog[i], somma2C_prog[i], i);

        sommaP_prog[i]=sommaP_prog[i]/(i+1);
        somma2P_prog[i]=somma2P_prog[i]/(i+1);
        erroreP_prog[i]=errore(sommaP_prog[i], somma2P_prog[i], i);

        // Metodo discretizzato

        sommaC_prog_discreto[i]=sommaC_prog_discreto[i]/(i+1);
        somma2C_prog_discreto[i]=somma2C_prog_discreto[i]/(i+1);
        erroreC_prog_discreto[i]=errore(sommaC_prog_discreto[i], somma2C_prog_discreto[i], i);

        sommaP_prog_discreto[i]=sommaP_prog_discreto[i]/(i+1);
        somma2P_prog_discreto[i]=somma2P_prog_discreto[i]/(i+1);
        erroreP_prog_discreto[i]=errore(sommaP_prog_discreto[i], somma2P_prog_discreto[i], i);

        // Scrittura su file
        fout<<i+1<<"\t"<<sommaC_prog[i]<<"\t"<<erroreC_prog[i]<<"\t"<<sommaP_prog[i]<<"\t"<<erroreP_prog[i]<<"\t"<<sommaC_prog_discreto[i]<<"\t"<<erroreC_prog_discreto[i]<<"\t"<<sommaP_prog_discreto[i]<<"\t"<<erroreP_prog_discreto[i]<<endl;
    }

    // Salvataggio stato RNG
    fout.close();
 
    rnd.SaveSeed();

    return 0;

}

// Funzione errore statistico

double errore (double media, double media2, int n) {
    if (n==0) {
        return 0;
    }
    else {
        return sqrt((media2-media*media)/n);
    }
}