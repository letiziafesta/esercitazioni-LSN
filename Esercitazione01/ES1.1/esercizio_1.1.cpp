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

    //parametri dell'esperimento
    const int M=100000; //numero totale di lanci
    const int N=100; //numero di blocchi
    const int L=M/N; //numero di lanci per blocco

    //array per il calcolo della media
    vector<double> media(N); //media dei valori in ogni blocco
    vector<double> media2(N); //quadrato della media
    vector<double> somma_prog(N); //somma progressiva delle medie
    vector<double> somma2_prog(N); //somma progressiva dei quadrati delle medie
    vector<double> errore_prog(N); //errore progresivo

    //array per il calcolo della varianza
    vector<double> s2_media(N); //varianza per ogni blocco
    vector<double> s2_media2(N); //quadrato della varianza
    vector<double> s2_somma_prog(N); //somma progressiva delle varianze
    vector<double> s2_somma2_prog(N); //somma progressiva dei quadrati delle varianze
    vector<double> s2_errore_prog(N); //errore progressivo sulla varianza

    //calcolo delle medie e delle varianze per ciascun blocco
    for (int i=0; i<N; i++) {
        double somma=0; //variabile per sommare i numeri casuali nel blocco
        double s2_somma=0; //variabile per sommare la varianza nel blocco
        for (int j=0; j<L; j++) {
            double x=rnd.Rannyu(0,1); //genera numero casuale
            somma+=x; //somma dei numeri casuali
            s2_somma+=pow((x-0.5),2);//somma dei quadrati degli scarti dalla media teorica 0.5
        }
        
        //calcolo delle medie del blocco
        media[i]=somma/L;
        media2[i]=(somma/L)*(somma/L);
        s2_media[i]=s2_somma/L;
        s2_media2[i]=(s2_somma/L)*(s2_somma/L);
    }

    //file di output per le medie
    ofstream fout ("media.txt");

    //calcolo delle medie progressive e degfli errori associati
    somma_prog[0]=media[0];
    somma2_prog[0]=media2[0];
    s2_somma_prog[0]=s2_media[0];
    s2_somma2_prog[0]=s2_media2[0];

    for (int i=1; i<N; i++) {

        somma_prog[i]=somma_prog[i-1]+media[i];
        somma2_prog[i]=somma2_prog[i-1]+media2[i];
        s2_somma_prog[i]=s2_somma_prog[i-1]+s2_media[i];
        s2_somma2_prog[i]=s2_somma2_prog[i-1]+s2_media2[i];
    }
    
    for (int i=0; i<N; i++) {
        
        //calcolo media e varianza progrerssive
        somma_prog[i]=somma_prog[i]/(i+1);
        somma2_prog[i]=somma2_prog[i]/(i+1);
        errore_prog[i]=errore(somma_prog[i], somma2_prog[i], i);

        s2_somma_prog[i]=s2_somma_prog[i]/(i+1);
        s2_somma2_prog[i]=s2_somma2_prog[i]/(i+1);
        s2_errore_prog[i]=errore(s2_somma_prog[i], s2_somma2_prog[i], i);

        //scrive su file: numero bocchi, media, errore, varianza, errore varianza
        fout<<i+1<<"\t"<<somma_prog[i]<<"\t"<<errore_prog[i]<<"\t"<<s2_somma_prog[i]<<"\t"<<s2_errore_prog[i]<<"\n";

    }

    fout.close(); //chiude il file delle medie

    //calcolo del test del chi-quadro per verificare l'uniformità del generatore
    vector<double> chi2(100, 0.0); //array per i valori del chi-quadro

    ofstream fout1 ("chi2.txt"); //file di output per il chi-quadro

    //eseguo 100 test
    for (int j=0; j<100; j++) {
        vector<int> intervalli(100, 0); //suddivido [0,1) in 100 intervalli

        //lancio 10.000 numeri casuali per ogni test
        for (int i=0; i<10000; i++) {
            int n=rnd.Rannyu()*100; //trovo l'intervallo (0-99) in cui cade il numero
            intervalli[n]++;
        }

        //calcolo del chi-quadro: sommatoria [(O - E)^2 / E]
        for (int k=0; k<100; k++) {
            chi2[j]+=pow(intervalli[k]-100, 2)/100.0;
        }

        fout1<<j+1<<"\t"<<chi2[j]<<"\n";
    }

    fout1.close();; //chiude il file del chi-quadro

    rnd.SaveSeed(); //salva lo stato del generatore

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