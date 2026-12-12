#include <iostream>
#include <vector>
#include <fstream>

#include "percorso.h"

using namespace std;


// Costruttori
Percorso::Percorso() {
    m_N = 0;
}

Percorso::Percorso(int N) {

    m_N = N;
    m_percorso.resize(N);
}


// Restituisce il percorso
const vector<int>& Percorso::get_percorso() const {

    return m_percorso;
}


// Modifica il percorso
void Percorso::set_percorso(const vector<int>& percorso) {

    if (percorso.size() == m_N) {

        m_percorso = percorso;

    } else {

        cout << "ERRORE: dimensione del percorso non corretta" << endl;
    }
}


// Restituisce la dimensione del percorso
int Percorso::get_N() const {
    return m_N;
}


// Controlla che il percorso sia valido
bool Percorso::controllo() const {

    // Controllo sulla dimensione
    if (m_N <= 0 || m_percorso.size() != m_N) {

        return false;
    }

    // La prima città deve essere la città 0
    if (m_percorso[0] != 0) {

        return false;
    }

    // Controllo che tutte le città siano comprese tra 0 e N-1
    // e che non ci siano duplicati
    for (int i = 0; i < m_N; i++) {

        if (m_percorso[i] < 0 || m_percorso[i] >= m_N) {
            return false;
        }

        for (int j = i + 1; j < m_N; j++) {

            if (m_percorso[i] == m_percorso[j]) {

                return false;
            }
        }
    }

    return true;
}


// Calcola la lunghezza del percorso
double Percorso::lunghezza(const vector<Citta>& mappa) const {

    double L = 0;

    // Controllo che mappa e percorso abbiano la stessa dimensione
    if (mappa.size() != m_N) {
        cout << "ERRORE: la mappa e il percorso non hanno la stessa dimensione" << endl;
        return L;
    }

    // Sommo le distanze tra città consecutive
    for (int i = 0; i < m_N - 1; i++) {
        L += distanza( mappa[m_percorso[i]] , mappa[m_percorso[i + 1]] );
    }

    // Ritorno dalla ultima città alla prima
    L += distanza( mappa[m_percorso[m_N - 1]] , mappa[m_percorso[0]] );

    return L;
}

void Percorso::mutazione_scambio(Random& rnd) {

    // Scelgo due posizioni diverse da 0
    int i = int(rnd.Rannyu(1, m_N));
    int j = int(rnd.Rannyu(1, m_N));

    // Evito che siano uguali
    while (j == i) {
        j = int(rnd.Rannyu(1, m_N));
    }

    // Scambio le due città
    int temporaneo = m_percorso[i];

    m_percorso[i] = m_percorso[j];

    m_percorso[j] = temporaneo;

    // Controllo
    if (!controllo()) {
    cout << "ERRORE: mutazione scambio non valida" << endl;
    }

}

void Percorso::mutazione_inversione(Random& rnd) {

    int i = int(rnd.Rannyu(1, m_N - 1));
    int j = int(rnd.Rannyu(i + 1, m_N));

    while (i < j) {

        int temporaneo = m_percorso[i];

        m_percorso[i] = m_percorso[j];

        m_percorso[j] = temporaneo;

        i++;
        j--;
    }

    // Controllo
    if (!controllo()) {
    cout << "ERRORE: mutazione inversione non valida" << endl;
    }

}

void Percorso::mutazione_shift(Random& rnd) {

    // Scelgo l'inizio del blocco
    int inizio = int(rnd.Rannyu(1, m_N - 1));

    // Scelgo la lunghezza del blocco
    int lunghezza = int(rnd.Rannyu(1, m_N - inizio));

    // Posizione dopo il blocco
    int fine = inizio + lunghezza;

    // Se non c'è spazio per spostare il blocco mi fermo
    if (fine >= m_N) {
        return;
    }

    // Scelgo di quanto spostare il blocco
    int shift = int(rnd.Rannyu(1, m_N - fine));

    // Vector temporaneo
    vector<int> nuovo;

    // Parte prima del blocco
    for (int i = 0; i < inizio; i++) {
        nuovo.push_back(m_percorso[i]);
    }

    // Parte che viene spostata a sinistra
    for (int i = fine; i < fine + shift; i++) {
        nuovo.push_back(m_percorso[i]);
    }

    // Blocco che viene spostato
    for (int i = inizio; i < fine; i++) {
        nuovo.push_back(m_percorso[i]);
    }

    // Parte rimanente
    for (int i = fine + shift; i < m_N; i++) {
        nuovo.push_back(m_percorso[i]);
    }

    // Sostituisco il vecchio percorso
    m_percorso = nuovo;

    // Controllo
    if (!controllo()) {
    cout << "ERRORE: mutazione shift non valida" << endl;
    }
}

void Percorso::mutazione_blocchi(Random& rnd) {

    // Scelgo la lunghezza dei due blocchi
    int lunghezza = int( rnd.Rannyu(1, m_N / 2) );

    // Scelgo l'inizio del primo blocco
    int inizio1 = int( rnd.Rannyu(1, m_N - 2 * lunghezza + 1) );

    // Scelgo l'inizio del secondo blocco
    int inizio2 = int( rnd.Rannyu(inizio1 + lunghezza, m_N - lunghezza + 1) );

    // Creo il nuovo percorso
    vector<int> nuovo;

    // Parte prima del primo blocco
    for (int i = 0; i < inizio1; i++) {

        nuovo.push_back(m_percorso[i]);
    }

    // Secondo blocco
    for (int i = inizio2; i < inizio2 + lunghezza; i++) {

        nuovo.push_back(m_percorso[i]);
    }

    // Parte tra i due blocchi
    for (int i = inizio1 + lunghezza; i < inizio2; i++) {

        nuovo.push_back(m_percorso[i]);
    }

    // Primo blocco
    for (int i = inizio1; i < inizio1 + lunghezza; i++) {

        nuovo.push_back(m_percorso[i]);
    }

    // Parte dopo il secondo blocco
    for (int i = inizio2 + lunghezza; i < m_N; i++) {

        nuovo.push_back(m_percorso[i]);
    }

    // Sostituisco il vecchio percorso
    m_percorso = nuovo;

    // Controllo
    if (!controllo()) {
    cout << "ERRORE: mutazione blocchi non valida" << endl;
    }
}

void Percorso::mutazione(Random& rnd) {

    double r = rnd.Rannyu();

    if (r < 0.1) {

        int tipo = int(rnd.Rannyu(0, 4));

        if (tipo == 0) {
            mutazione_scambio(rnd);
        }
        else if (tipo == 1) {
            mutazione_inversione(rnd);
        }
        else if (tipo == 2) {
            mutazione_shift(rnd);
        }
        else {
            mutazione_blocchi(rnd);
        }
    }
}

void Percorso::stampa_percorso(const vector<Citta>& mappa, const string& nome_file) const {

    ofstream output(nome_file);

    if (!output.is_open()) {
        cout << "ERRORE: impossibile aprire il file "<< nome_file << endl;
        return;
    }

    for (int i = 0; i < m_N; i++) {

        int indice = m_percorso[i];
        output << indice << " " << mappa[indice].get_x() << " " << mappa[indice].get_y() << endl;
    }

    // Ritorno alla città iniziale
    int indice = m_percorso[0];

    output << indice << " " << mappa[indice].get_x() << " " << mappa[indice].get_y() << endl;

    output.close();
}