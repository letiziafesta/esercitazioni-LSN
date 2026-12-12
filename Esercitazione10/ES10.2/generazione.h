#ifndef GENERAZIONE_H
#define GENERAZIONE_H

#include <vector>

#include "percorso.h"

#include "../../RandomGenerator/random.h"

using namespace std;

class Generazione {

public:

    // Costruttore
    Generazione(int Npop);

    // Restituisce la generazione
    const vector<Percorso>& get_generazione() const;

    // Imposta la generazione
    void set_generazione(const vector<Percorso>& generazione);

    // Ordina i percorsi dal più corto al più lungo
    void ordina(const vector<Citta>& mappa);
    
    // Seleziona un percorso (prima devo ordinare)
    Percorso selezione(Random& rnd);

    // Incrocio tra due percorsi
    vector<Percorso> incrocio(const Percorso& percorso1, const Percorso& percorso2, Random& rnd);

    // Evoluzione della generazione
    void evolvi(const vector<Citta>& mappa, Random& rnd);


private:

    vector<Percorso> m_generazione;
    int m_Npop;
};

#endif