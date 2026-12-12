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
vector<double> energia_media (double, double, Random&, double&, bool);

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
 
    ofstream fout ("es_8.2.txt");
    
    const int N=100;      //numero di proposte per ogni temperatura
  
    double accettazione;
    int n_step=0;         //contatore step Simulated Annealing

    //valori iniziali parametri variazionali
    double sigma=1.0;
    double mu=1.0;

    //calcolo energia iniziale
    vector<double> E;
    double delta=1.0;
    E=energia_media(mu, sigma, rnd, delta, false);


    double E_min=1000.0;
    double err_E_min;
    double sigma_best;
    double mu_best;

    //fout <<"temperatura:\tmu:\tsigma:\tE:\terrore:" << endl;

    //raffreddamento progressivo del sistema
    for (double T=2.0; T>=0.01; T*=0.99) {
        
        //N proposte di modifica dei parametri
        for (int i=0; i<N; i++) {

            //nuovi mu e sigma
            double mu_new=fabs(mu+rnd.Rannyu(-1.0, 1.0)*0.2*T);
            double sigma_new;
            do {
                sigma_new=sigma+rnd.Rannyu(-1.0, 1.0)*0.2*T;
            } while (sigma_new<=0.05);

            //calcolo energia
            vector<double> E_new;
            E_new=energia_media(mu_new, sigma_new, rnd, delta, false);

            //accettazione o rifiuto della proposta
            double A=min(1.0, exp((E[0]-E_new[0])/T));
            if (rnd.Rannyu()<A) {
                mu=mu_new;
                sigma=sigma_new;
                E=E_new;
            }
            n_step++;
        }

        //aggiornamento migliore configurazione trovata
        if (E[0] < E_min) {
            E_min = E[0];
            err_E_min = E[1];
            mu_best = mu;
            sigma_best = sigma;
        }

        fout << n_step << "\t" << T<< "\t" << mu << "\t"<< sigma << "\t"<< E[0] << "\t"<< E[1] << endl;
    }

    //stampa parametri
    cout<<"mu_best = "<<mu_best<<endl;
    cout<<"sigma_best = "<<sigma_best<<endl;

    //calcolo energia con parametri ottimali
    vector<double> E_finale=energia_media(mu_best, sigma_best, rnd, delta, true);

    fout.close();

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

//funzione d'onda di prova
double psi (double x, double mu, double sigma) {
    double psi = exp(-(x-mu)*(x-mu)/(2*sigma*sigma))+exp(-(x+mu)*(x+mu)/(2*sigma*sigma));
    return psi;
}

//calcolo energia locale
double energia (double x, double mu, double sigma) {
    double energia = -0.5*(exp(-pow(x-mu, 2)/(2*pow(sigma, 2)))*(pow(x-mu, 2)/pow(sigma, 4)-1/pow(sigma, 2))+exp(-pow(x+mu, 2)/(2*pow(sigma, 2)))*(pow(x+mu, 2)/pow(sigma, 4)-1/pow(sigma, 2)))/psi(x, mu, sigma)+(pow(x, 4)-2.5*pow(x,2));
    return energia;
}

//calcolo energia media e relativo errore
vector<double> energia_media (double mu, double sigma, Random& rnd, double& delta, bool stampa) {
    //parametri dell'esperimento
    const int M=30000;   //numero totale di lanci
    const int N=30;      //numero di blocchi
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

    //posizione iniziale particella
    double x=0.0;

    //regolazione delta per ottenere accettazione vicina al 50%
    double acc_goal=0.5;
    double acc;
    do {
        int n_tentativi=0;
        int n_accettati=0;

        //stima tasso di accettazione su 1000 tentativi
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
        //riduzione o aumento di delta
        if (acc<0.4) {
            delta*=0.9;
        }
        if (acc>0.6) {
            delta*=1.1;
        }
    } while (fabs(acc-acc_goal)>0.1);

    //termalizzazione
    for (int i=0; i<1000; i++) {
        double y=x+rnd.Rannyu(-1.0, 1.0)*delta;
        double A=min(1.0, pow(psi(y, mu, sigma), 2)/pow(psi(x, mu, sigma), 2));
        if (rnd.Rannyu()<A) {
            x=y;
        }
    }

    ofstream out ("media_blocchi.txt");
    ofstream fout ("configurazioni.txt");
    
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
            
            if(stampa==true) {
                fout<<x<<endl;
            }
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
        if (stampa==true) {
            out<<i+1<<"\t"<<somma_prog[i]<<"\t"<<errore_prog[i]<<endl;
        }
    }

     out.close();
     fout.close();
    

    vector<double> risultato(2);
    risultato[0]=somma_prog[N-1];
    risultato[1]=errore_prog[N-1];
    
    return risultato;
}
                        