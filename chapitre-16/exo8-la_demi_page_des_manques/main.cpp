#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <cctype>

using namespace std;

bool estCaractereMot(unsigned char c) {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') ||
           c >= 128;
}

string normaliser(const string& mot) {
    string resultat = mot;

    for (char& c : resultat) {
        unsigned char caractere = static_cast<unsigned char>(c);

        if (caractere >= 'A' && caractere <= 'Z') {
            c = static_cast<char>(caractere + ('a' - 'A'));
        }
    }

    return resultat;
}

bool estAnnee(const string& mot) {
    if (mot.size() != 4 ||
        mot[0] != '2' ||
        mot[1] != '0') {
        return false;
    }

    return mot[2] >= '0' && mot[2] <= '9' &&
           mot[3] >= '0' && mot[3] <= '9';
}

int main() {
    const unordered_set<string> excuses = {
        "désolé",
        "désolée",
        "désolés",
        "malheureusement",
        "pardon",
        "excusez",
        "hélas"
    };

    const unordered_set<string> promesses = {
        "bientôt",
        "prochaine",
        "prochainement",
        "futur",
        "future",
        "ultérieurement"
    };

    const unordered_set<string> jargon = {
        "texture",
        "sérialiser",
        "sérialisation",
        "importer",
        "instance",
        "compiler",
        "pointeur",
        "mémoire",
        "bibliothèque",
        "shader"
    };

    string ligne;

    int nombreLignes = 0;
    int nombreExcuses = 0;
    int nombrePromesses = 0;
    int nombreJargons = 0;

    // LECTURE DES LIGNES
    while (getline(cin, ligne)) {
        vector<string> mots;
        string mot;

        // SEPARATION DES MOTS
        for (unsigned char c : ligne) {
            if (estCaractereMot(c)) {
                mot += static_cast<char>(c);
            }
            else if (!mot.empty()) {
                mots.push_back(normaliser(mot));
                mot.clear();
            }
        }

        if (!mot.empty()) {
            mots.push_back(normaliser(mot));
        }

        // IGNORER LES LIGNES VIDES
        if (mots.empty()) {
            continue;
        }

        nombreLignes++;

        bool contientExcuse = false;
        bool contientPromesse = false;
        bool contientJargon = false;

        // VERIFICATION DES MOTS
        for (const string& motActuel : mots) {
            if (excuses.find(motActuel) != excuses.end()) {
                contientExcuse = true;
            }

            if (promesses.find(motActuel) != promesses.end() ||
                estAnnee(motActuel)) {
                contientPromesse = true;
            }

            if (jargon.find(motActuel) != jargon.end()) {
                contientJargon = true;
            }
        }

        // COMPTAGE DES FAUTES
        if (contientExcuse) {
            nombreExcuses++;
        }

        if (contientPromesse) {
            nombrePromesses++;
        }

        if (contientJargon) {
            nombreJargons++;
        }

        // AFFICHAGE DU RESULTAT DE LA LIGNE
        cout << nombreLignes;

        if (!contientExcuse &&
            !contientPromesse &&
            !contientJargon) {
            cout << " OK";
        }
        else {
            if (contientExcuse) {
                cout << " EXCUSE";
            }

            if (contientPromesse) {
                cout << " PROMESSE";
            }

            if (contientJargon) {
                cout << " JARGON";
            }
        }

        cout << '\n';
    }

    // AFFICHAGE DES TOTAUX
    cout << "LIGNES " << nombreLignes << '\n';
    cout << "EXCUSES " << nombreExcuses << '\n';
    cout << "PROMESSES " << nombrePromesses << '\n';
    cout << "JARGONS " << nombreJargons << '\n';

    // VERIFICATION DE LA LONGUEUR
    bool tropLong = nombreLignes > 20;

    cout << "LONGUEUR "
         << (tropLong ? "TROP_LONG" : "OK") << '\n';

    // VERDICT FINAL
    if (nombreLignes == 0) {
        cout << "VERDICT VIDE\n";
    }
    else if (nombreExcuses == 0 &&
             nombrePromesses == 0 &&
             nombreJargons == 0 &&
             !tropLong) {
        cout << "VERDICT HONNETE\n";
    }
    else {
        cout << "VERDICT A_RECRIRE\n";
    }

    return 0;
}