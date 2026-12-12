#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>
#include <string>

#include "../../RandomGenerator/random.h"

#include "citta.h"
#include "percorso.h"
#include "generazione.h"

using namespace std;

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


    //numero città
    const int N=34;


    // Costruisco le mappe delle città (punti su una circonferenza e punti in un quadrato)
    vector<Citta> cerchio(N);
    vector<Citta> quadrato(N);

    for (int i=0; i<N; i++) {
        double theta=rnd.Rannyu(0, 2*M_PI);
        cerchio[i].set_x(cos(theta));
        cerchio[i].set_y(sin(theta));
        quadrato[i].set_x(rnd.Rannyu(-0.5, 0.5));
        quadrato[i].set_y(rnd.Rannyu(-0.5, 0.5));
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

    Generazione generazione_cerchio(Npop);
    Generazione generazione_quadrato(Npop);
    generazione_cerchio.set_generazione(popolazione);
    generazione_quadrato.set_generazione(popolazione);

    // Evoluzione delle generazioni
    const int Ngen=400;

    ofstream out1 ("cerchio.dat");
    ofstream out2 ("quadrato.dat");

    out1<<"#\t"<<"l_best\t"<<"l_media"<<endl;
    out2<<"#\t"<<"l_best\t"<<"l_media"<<endl;

    for (int i=0; i<Ngen; i++) {

      generazione_cerchio.evolvi(cerchio, rnd);
      generazione_quadrato.evolvi(quadrato, rnd);

      generazione_cerchio.ordina(cerchio);
      generazione_quadrato.ordina(quadrato);

      double somma_cerchio=0;
      double somma_quadrato=0;

      for (int j=0; j<Npop/2; j++) {
         somma_cerchio+=generazione_cerchio.get_generazione()[j].lunghezza(cerchio);
         somma_quadrato+=generazione_quadrato.get_generazione()[j].lunghezza(quadrato);
      }

      double media_cerchio=2*somma_cerchio/Npop;
      double media_quadrato=2*somma_quadrato/Npop;

      out1<<i+1<<"\t"<<generazione_cerchio.get_generazione()[0].lunghezza(cerchio)<<"\t"<<media_cerchio<<endl;
      out2<<i+1<<"\t"<<generazione_quadrato.get_generazione()[0].lunghezza(quadrato)<<"\t"<<media_quadrato<<endl;
    }

    out1.close();
    out2.close();

    // Stampa percorsi migliori
    generazione_cerchio.get_generazione()[0].stampa_percorso(cerchio, "CerchioBest.dat");
    generazione_quadrato.get_generazione()[0].stampa_percorso(quadrato, "QuadratoBest.dat");

    return 0;
}
