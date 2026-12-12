#ifndef PERCORSO_H
#define PERCORSO_H

#include <vector>
#include <string>
#include "citta.h"

#include "../../RandomGenerator/random.h"

using namespace std;

class Percorso {

public:

    // Costruttori
    Percorso();
    Percorso(int N);

    // Restituisce il percorso
    const vector<int>& get_percorso() const;

    // Modifica il percorso
    void set_percorso(const vector<int>& percorso);

    // Restituisce la dimensione del percorso
    int get_N() const;

    // Controlla che il percorso sia valido
    bool controllo() const;

    // Calcola la lunghezza del percorso
    double lunghezza(const vector<Citta>& mappa) const;

    // Mutazioni
    void mutazione_scambio(Random& rnd);
    void mutazione_inversione(Random& rnd);
    void mutazione_shift(Random& rnd);
    void mutazione_blocchi(Random& rnd);
    void mutazione(Random& rnd);

    // Stampa il percorso su un file
    void stampa_percorso(const vector<Citta>& mappa, const string& nome_file) const;

private:

    vector<int> m_percorso;
    int m_N;
};

#endif