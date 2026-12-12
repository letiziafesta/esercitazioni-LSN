#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>

#include "../../RandomGenerator/random.h"

using namespace std;

//funzione per calcolare l'errore statistico
double errore (double, double, int);
double psi (double, double, double);
double energia (double, double, double); //  Hpsi/psi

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

    vector<int> n_tentativi(N);
    vector<int> n_accettati(N);
    vector<double> accettazione(N);

    double x=0.0;
    double sigma;
    double mu;

    double E_min=1000.0;
    double sigma_best;
    double mu_best;
    double delta_best;

    //file di output con i risultati
    ofstream fout ("es_8.1.txt");

    // Scansione dei valori dei parametri variazionali mu e sigma
    for (mu=0.5; mu<1.5; mu+=0.05) {
        for (sigma=0.5; sigma<1.5; sigma+=0.05) {
            
            double delta=1.0;        // Ampiezza iniziale degli spostamenti proposti
            double acc_goal=0.5;     // Tasso di accettazione desiderato
            double acc;

            // Regolazione di delta per ottenere un tasso di accettazione compreso tra 0.4 e 0.6
            do {
                int n_tentativi=0;
                int n_accettati=0;

                 // Stima del tasso di accettazione su 1000 tentativi
                for (int j=0; j<1000; j++) {
                    double y=x+rnd.Rannyu(-1.0, 1.0)*delta;
                    double A=min(1.0, pow(psi(y, mu, sigma), 2)/pow(psi(x, mu, sigma), 2));
                    if (rnd.Rannyu()<A) {
                        x=y;
                        n_accettati++;
                    }
                    n_tentativi++; 
                }
                acc=double(n_accettati)/n_tentativi;

                // Se il tasso di accettazione è troppo basso, riduce delta
                if (acc<0.4) {
                    delta*=0.9;
                }
                // Se il tasso di accettazione è troppo alto, aumenta delta
                if (acc>0.6) {
                    delta*=1.1;
                }
            } while (fabs(acc-acc_goal)>0.1);

            // Termalizzazione: si riparte da x=0 e si eseguono 10000 passi di Metropolis senza raccogliere misure
            x=0.0;
            for (int i=0; i<10000; i++) {
                double y=x+rnd.Rannyu(-1.0, 1.0)*delta;
                double A=min(1.0, pow(psi(y, mu, sigma), 2)/pow(psi(x, mu, sigma), 2));
                if (rnd.Rannyu()<A) {
                    x=y;
                }
            }
            //calcolo delle medie per ciascun blocco
            for (int i=0; i<N; i++) {
                double somma=0;
                n_tentativi[i]=0;
                n_accettati[i]=0;
                for (int j=0; j<L; j++) {
                    double y=x+rnd.Rannyu(-1.0, 1.0)*delta;
                    double A=min(1.0, pow(psi(y, mu, sigma), 2)/pow(psi(x, mu, sigma), 2));
                    if (rnd.Rannyu()<A) {
                        x=y;
                        n_accettati[i]++;
                    }
                    somma+=energia(x, mu, sigma);
                    n_tentativi[i]++;
                }

                //media e media al quadrato per il blocco corrente
                media[i]=somma/L;
                media2[i]=(somma/L)*(somma/L);
                accettazione[i]=double(n_accettati[i])/n_tentativi[i];
            }

            //calcolo delle medie progressive e degli errori
            somma_prog[0]=media[0];
            somma2_prog[0]=media2[0];

            for (int i=1; i<N; i++) {
                somma_prog[i]=somma_prog[i-1]+media[i];
                somma2_prog[i]=somma2_prog[i-1]+media2[i];
            }

            for (int i=0; i<N; i++) {
                //calcolo della media progressiva
                somma_prog[i]=somma_prog[i]/(i+1);
                somma2_prog[i]=somma2_prog[i]/(i+1);
                errore_prog[i]=errore(somma_prog[i], somma2_prog[i], i);
            }

            if (somma_prog[N-1] < E_min) {
                E_min = somma_prog[N-1];
                mu_best = mu;
                sigma_best = sigma;
                delta_best = delta;
            }

            fout << mu << "\t"<< sigma << "\t"<< somma_prog[N-1] << "\t"<< errore_prog[N-1]<< endl;

        }
    }

    fout.close();   //chiude il file di output

    cout<<"energia minima:\t"<<E_min<<"\nmu:\t"<<mu_best<<"\nsigma:\t"<<sigma_best<<"\ndelta:\t"<<delta_best<<"\n";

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

double psi (double x, double mu, double sigma) {
    double psi = exp(-(x-mu)*(x-mu)/(2*sigma*sigma))+exp(-(x+mu)*(x+mu)/(2*sigma*sigma));
    return psi;
}

double energia (double x, double mu, double sigma) {
    double energia = -0.5*(exp(-pow(x-mu, 2)/(2*pow(sigma, 2)))*(pow(x-mu, 2)/pow(sigma, 4)-1/pow(sigma, 2))+exp(-pow(x+mu, 2)/(2*pow(sigma, 2)))*(pow(x+mu, 2)/pow(sigma, 4)-1/pow(sigma, 2)))/psi(x, mu, sigma)+(pow(x, 4)-2.5*pow(x,2));
    return energia;
}
                        