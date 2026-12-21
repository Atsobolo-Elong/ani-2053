#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cstdint>

using namespace std;

int main() {
    string ligne;

    uint64_t binaires = 0;
    uint64_t textes = 0;
    uint64_t sommetsTotal = 0;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream flux(ligne);

        string type;
        flux >> type;

        if (type == "FICHIER") {
            string nom;
            uint64_t taille, n;

            flux >> nom >> taille >> n;

            if (taille >= 84 && taille == 84 + 50 * n) {
                uint64_t sommets = 3 * n;

                cout << nom << " BINAIRE " << n
                     << " TRIANGLES " << sommets << " SOMMETS\n";

                binaires++;
                sommetsTotal += sommets;
            } else {
                cout << nom << " TEXTE\n";
                textes++;
            }
        }
        else if (type == "EXPORT") {
            string nom;
            uint64_t triangles;

            flux >> nom >> triangles;

            uint64_t taille = 84 + 50 * triangles;

            cout << nom << " TAILLE " << taille << "\n";
        }
        else if (type == "SOURCE") {
            vector<string> gardes;
            vector<string> perdus;

            string propriete;

            while (flux >> propriete) {
                if (propriete == "POSITION" || propriete == "NORMALE") {
                    gardes.push_back(propriete);
                } else {
                    perdus.push_back(propriete);
                }
            }

            cout << "GARDE";

            if (gardes.empty()) {
                cout << " AUCUNE";
            } else {
                for (const string& p : gardes) {
                    cout << " " << p;
                }
            }

            cout << "\nPERDU";

            if (perdus.empty()) {
                cout << " AUCUNE";
            } else {
                for (const string& p : perdus) {
                    cout << " " << p;
                }
            }

            cout << "\n";
        }
    }

    cout << "BINAIRES " << binaires << "\n";
    cout << "TEXTES " << textes << "\n";
    cout << "SOMMETS " << sommetsTotal << "\n";

    return 0;
}