#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>

#include "../../RandomGenerator/random.h"

using namespace std;

// Classe per la posizione 3D di una particella

class posizione {

    public:

    // Costruttore di default: posizione iniziale (0,0,0)
    posizione() {m_x=0; m_y=0; m_z=0;};

    // Costruttore con coordinate iniziali
    posizione (double x, double y, double z) {m_x=x; m_y=y; m_z=z;};

    // Metodo per spostare la particella di dx, dy, dz
    void move(double dx, double dy, double dz) {m_x+=dx; m_y+=dy; m_z+=dz; }

    // Calcola il modulo al quadrato della posizione (r^2)
    double modulo2 () const {return m_x*m_x+m_y*m_y+m_z*m_z;};

    private:
    double m_x, m_y, m_z;  // coordinate private
};

double errore (double, double, int);        // Calcola l'errore statistico
void step_discreto (posizione&, Random&);   // Esegue uno step discreto del random walk
void step_continuo (posizione&, Random&);   // Esegue uno step continuo del random walk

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
 
    // Parametri simulazione
    const int M=100000;
    const int N=100;
    const int L=M/N;

    // Vettori per memorizzare medie, quadrati e errori

    vector<vector<double>> media_discreto(N, vector<double>(100, 0.0));
    vector<vector<double>> media2_discreto(N, vector<double>(100, 0.0));
    vector<vector<double>> somma_prog_discreto(N, vector<double>(100, 0.0));
    vector<vector<double>> somma2_prog_discreto(N, vector<double>(100, 0.0));
    vector<vector<double>> errore_prog_discreto(N, vector<double>(100, 0.0));

    vector<vector<double>> media_continuo(N, vector<double>(100, 0.0));
    vector<vector<double>> media2_continuo(N, vector<double>(100, 0.0));
    vector<vector<double>> somma_prog_continuo(N, vector<double>(100, 0.0));
    vector<vector<double>> somma2_prog_continuo(N, vector<double>(100, 0.0));
    vector<vector<double>> errore_prog_continuo(N, vector<double>(100, 0.0));

    // ciclo sui blocchi
    for (int i=0; i<N; i++) {

        double somma_discreto[100]={0};
        double somma_continuo[100]={0};

        // ciclo sui cammini in ciascun blocco
        for (int j=0; j<L; j++) {
            posizione p_discreto(0,0,0);
            posizione p_continuo(0,0,0);

            // ciclo sugli step temporali
            for (int k=0; k<100; k++) {
                step_discreto(p_discreto, rnd);
                step_continuo(p_continuo, rnd);
                somma_discreto[k]+=p_discreto.modulo2();
                somma_continuo[k]+=p_continuo.modulo2();
            }
        }

        // Calcolo media e media al quadrato per ciascun passo
        for (int k=0; k<100; k++) {
            media_discreto[i][k]=sqrt(somma_discreto[k]/L);
            media2_discreto[i][k]=somma_discreto[k]/L;
            media_continuo[i][k]=sqrt(somma_continuo[k]/L);
            media2_continuo[i][k]=somma_continuo[k]/L;
        }
    }

    // Scrittura file output

    ofstream fout ("es_2.2.txt");

    for (int k=0; k<100; k++) {
        for (int i=0; i<N; i++) {
            somma_prog_discreto[i][k]=0;
            somma_prog_continuo[i][k]=0;
            for (int j=0; j<i+1; j++) {
                somma_prog_discreto[i][k]+=media_discreto[j][k];
                somma2_prog_discreto[i][k]+=media2_discreto[j][k];
                somma_prog_continuo[i][k]+=media_continuo[j][k];
                somma2_prog_continuo[i][k]+=media2_continuo[j][k];
            }

            // media progressiva
            somma_prog_discreto[i][k]=somma_prog_discreto[i][k]/(i+1);
            somma2_prog_discreto[i][k]=somma2_prog_discreto[i][k]/(i+1);
            errore_prog_discreto[i][k]=errore(somma_prog_discreto[i][k], somma2_prog_discreto[i][k], i);
            somma_prog_continuo[i][k]=somma_prog_continuo[i][k]/(i+1);
            somma2_prog_continuo[i][k]=somma2_prog_continuo[i][k]/(i+1);
            errore_prog_continuo[i][k]=errore(somma_prog_continuo[i][k], somma2_prog_continuo[i][k], i);
        }

        fout<<k+1<<"\t"<<somma_prog_discreto[N-1][k]<<"\t"<<errore_prog_discreto[N-1][k]<<"\t"<<somma_prog_continuo[N-1][k]<<"\t"<<errore_prog_continuo[N-1][k]<<"\n";
    }

    fout.close();

    // Salvataggio seed RNG
    rnd.SaveSeed();

    return 0;

}

// Funzione per calcolare l'errore statistico

double errore (double media, double media2, int n) {
    if (n==0) {
        return 0;
    }
    else {
        return sqrt((media2-media*media)/n);
    }
}

// Funzione per eseguire uno step discreto del random walk
// Direzione casuale lungo x, y o z

void step_discreto (posizione &p, Random &rnd) {
    int dir=int(rnd.Rannyu(0, 6));
    if(dir==0) p.move(1,0,0);
    if(dir==1) p.move(-1,0,0);
    if(dir==2) p.move(0,1,0);
    if(dir==3) p.move(0,-1,0);
    if(dir==4) p.move(0,0,1);
    if(dir==5) p.move(0,0,-1);
}

// Funzione per eseguire uno step continuo del random walk
// Direzione casuale sulla sfera (θ, φ)

void step_continuo (posizione &p, Random &rnd) {
    double theta=rnd.Rannyu(0, M_PI);
    double phi=rnd.Rannyu(0, 2*M_PI);
    p.move(sin(theta)*cos(phi), sin(theta)*sin(phi), cos(theta));
}