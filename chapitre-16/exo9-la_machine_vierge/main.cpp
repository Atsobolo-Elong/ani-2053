#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <sstream>

using namespace std;

struct Besoin {
    string nom;
    string moment;
};

int main() {
    vector<Besoin> besoins;
    unordered_set<string> livres;
    vector<string> actions;

    string ligne;

    // LECTURE DES DONNEES
    while (getline(cin, ligne)) {
        istringstream flux(ligne);

        string type;
        flux >> type;

        if (type == "BESOIN") {
            Besoin besoin;

            flux >> besoin.nom >> besoin.moment;

            besoins.push_back(besoin);
        }
        else if (type == "LIVRE") {
            string nom;

            flux >> nom;

            livres.insert(nom);
        }
        else if (type == "SEANCE") {
            string action;

            while (flux >> action) {
                actions.push_back(action);
            }
        }
    }

    int essais = 0;
    int ajoutes = 0;

    // REJOUER LES ESSAIS
    while (true) {
        essais++;

        bool manqueTrouve = false;
        string momentManquant;
        string fichierManquant;

        // VERIFIER LE LANCEMENT
        for (const Besoin& besoin : besoins) {
            if (besoin.moment == "LANCEMENT"
                && livres.find(besoin.nom) == livres.end()) {

                manqueTrouve = true;
                momentManquant = "LANCEMENT";
                fichierManquant = besoin.nom;
                break;
            }
        }

        // VERIFIER LES ACTIONS DANS L'ORDRE
        if (!manqueTrouve) {
            for (const string& action : actions) {
                for (const Besoin& besoin : besoins) {
                    if (besoin.moment == action
                        && livres.find(besoin.nom) == livres.end()) {

                        manqueTrouve = true;
                        momentManquant = action;
                        fichierManquant = besoin.nom;
                        break;
                    }
                }

                if (manqueTrouve) {
                    break;
                }
            }
        }

        // AFFICHER LE RESULTAT DE L'ESSAI
        if (manqueTrouve) {
            cout << "ESSAI " << essais << " "
                 << momentManquant << " MANQUE "
                 << fichierManquant << '\n';

            livres.insert(fichierManquant);
            ajoutes++;
        }
        else {
            cout << "ESSAI " << essais << " OK\n";
            break;
        }
    }

    // CALCULER LES RISQUES
    unordered_set<string> risquesDejaVus;
    vector<string> risques;

    for (const Besoin& besoin : besoins) {
        bool momentConnu = (besoin.moment == "LANCEMENT");

        for (const string& action : actions) {
            if (besoin.moment == action) {
                momentConnu = true;
                break;
            }
        }

        bool fichierLivre =
            livres.find(besoin.nom) != livres.end();

        if (!momentConnu && !fichierLivre) {
            if (risquesDejaVus.insert(besoin.nom).second) {
                risques.push_back(besoin.nom);
            }
        }
    }

    // AFFICHER LES TOTAUX
    cout << "ESSAIS " << essais << '\n';
    cout << "AJOUTES " << ajoutes << '\n';

    cout << "RISQUES";

    if (risques.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& risque : risques) {
            cout << " " << risque;
        }
    }

    cout << '\n';

    return 0;
}
