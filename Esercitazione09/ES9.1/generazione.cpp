#include <iostream>
#include <vector>
#include <cmath>

#include "generazione.h"

using namespace std;


// Costruttore
Generazione::Generazione(int Npop) {

    m_Npop = Npop;
}


// Restituisce la generazione
const vector<Percorso>& Generazione::get_generazione() const {

    return m_generazione;
}


// Modifica la generazione
void Generazione::set_generazione(const vector<Percorso>& generazione) {

    m_generazione = generazione;
}


// Ordina i percorsi dal più corto al più lungo
void Generazione::ordina(const vector<Citta>& mappa) {

    int N = m_generazione.size();

    for (int i = 0; i < N; i++) {

        for (int j = i + 1; j < N; j++) {

            if ( m_generazione[j].lunghezza(mappa) < m_generazione[i].lunghezza(mappa) ) {

                Percorso temporaneo = m_generazione[j];

                m_generazione[j] = m_generazione[i];

                m_generazione[i] = temporaneo;
            }
        }
    }
}

// Seleziona un percorso (prima devo ordinare)
Percorso Generazione::selezione(Random& rnd) {

    double p=2.0;

    int N = m_generazione.size();

    double r = rnd.Rannyu();

    int indice = int(N * pow(r, p));

    return m_generazione[indice];
}

// Incrocio tra due percorsi
vector<Percorso> Generazione::incrocio(const Percorso& percorso1, const Percorso& percorso2, Random& rnd) {

    // Controllo che i due percorsi abbiano lo stesso numero di città
    if (percorso1.get_N() != percorso2.get_N()) {

        cout << "ERRORE: i due percorsi hanno dimensioni diverse"<< endl;

        return {};
    }

    int N = percorso1.get_N();

    double r = rnd.Rannyu();

    // Probabilità di incrocio = 50%
    if (r >= 0.5) {

        vector<Percorso> figli(2);

        figli[0] = percorso1;
        figli[1] = percorso2;

        return figli;
    }

    // Prendo i vector<int> contenuti nei due percorsi
    const vector<int>& p1 = percorso1.get_percorso();
    const vector<int>& p2 = percorso2.get_percorso();

    // Scelgo il punto di taglio
    // parto da 1 per non modificare la città iniziale 0
    int taglio = int(rnd.Rannyu(1, N));

    vector<int> p3(N);
    vector<int> p4(N);

    // Prima parte:
    // figlio 1 prende dal genitore 1
    // figlio 2 prende dal genitore 2
    for (int i = 0; i < taglio; i++) {

        p3[i] = p1[i];
        p4[i] = p2[i];
    }

    // Completo il primo figlio con le città del secondo genitore
    for (int i = taglio; i < N; i++) {

        for (int j = 0; j < N; j++) {

            bool presente = false;

            for (int k = 0; k < i; k++) {

                if (p2[j] == p3[k]) {

                    presente = true;
                    break;
                }
            }

            if (!presente) {

                p3[i] = p2[j];
                break;
            }
        }
    }

    // Completo il secondo figlio con le città del primo genitore
    for (int i = taglio; i < N; i++) {

        for (int j = 0; j < N; j++) {

            bool presente = false;

            for (int k = 0; k < i; k++) {

                if (p1[j] == p4[k]) {

                    presente = true;
                    break;
                }
            }

            if (!presente) {

                p4[i] = p1[j];
                break;
            }
        }
    }

    // Creo i due oggetti Percorso
    Percorso figlio1(N);
    Percorso figlio2(N);

    figlio1.set_percorso(p3);
    figlio2.set_percorso(p4);

    // Controllo che siano validi
    if (!figlio1.controllo() || !figlio2.controllo()) {

        cout << "ERRORE: incrocio non corretto" << endl;

        return {};
    }

    // Creo il vector dei figli
    vector<Percorso> figli(2);

    figli[0] = figlio1;
    figli[1] = figlio2;

    return figli;
}

void Generazione::evolvi(const vector<Citta>& mappa, Random& rnd) {
    
    // Ordino i percorsi da quello di lunghezza minore a quello di lunghezza maggiore
    ordina(mappa);

    vector<Percorso> nuova_generazione;

    // Copio direttamente il miglior percorso nella nuova generazione senza modificarlo
    nuova_generazione.push_back(m_generazione[0]);

    while (nuova_generazione.size()<m_Npop) {
        
        // Seleziono due percorsi e li incrocio

        Percorso p1=selezione(rnd);
        Percorso p2=selezione(rnd);

        vector<Percorso> figli=incrocio(p1, p2, rnd);

        if (figli.size() != 2) {
            cout << "ERRORE nella generazione dei figli" << endl;
            return;
        }

        // Applico le mutazioni ai figli ottenuti
        figli[0].mutazione(rnd);
        figli[1].mutazione(rnd);

        // Riempio il vector fino ad avere Npop percorsi
        nuova_generazione.push_back(figli[0]);

        if (nuova_generazione.size() < m_Npop) {
            nuova_generazione.push_back(figli[1]);
        }
    }

    // Sostituisco la vecchia generazione con la nuova
    m_generazione = nuova_generazione;

}