#include <iostream>
#include <vector>

using namespace std;

int main() {
    int profondeur;
    int valeur;

    cin >> profondeur >> valeur;

    vector<int> passe;
    vector<int> futur;

    int dernierGeste = 0;

    int passesOublies = 0;
    int empiles = 0;
    int fusionnes = 0;
    int oublies = 0;

    string ordre;

    while (cin >> ordre) {
        if (ordre == "AVANT") {
            int geste;
            cin >> geste;

            if (geste != 0 && geste == dernierGeste && !passe.empty()) {
                ++fusionnes;
            } else {
                dernierGeste = geste;

                passe.push_back(valeur);
                ++empiles;

                futur.clear();

                if (static_cast<int>(passe.size()) > profondeur) {
                    passe.erase(passe.begin());
                    ++oublies;
                }
            }
        } else if (ordre == "POSER") {
            cin >> valeur;
        } else if (ordre == "FIN") {
            dernierGeste = 0;
        } else if (ordre == "ANNULER") {
            dernierGeste = 0;

            if (passe.empty()) {
                cout << "ANNULER RIEN\n";
            } else {
                futur.push_back(valeur);

                valeur = passe.back();
                passe.pop_back();

                cout << "ANNULER " << valeur << '\n';
            }
        } else if (ordre == "REFAIRE") {
            dernierGeste = 0;

            if (futur.empty()) {
                cout << "REFAIRE RIEN\n";
            } else {
                passe.push_back(valeur);

                valeur = futur.back();
                futur.pop_back();

                cout << "REFAIRE " << valeur << '\n';
            }
        } else if (ordre == "VIDER") {
            passe.clear();
            futur.clear();
            dernierGeste = 0;
        }
    }

    cout << "VALEUR " << valeur << '\n';
    cout << "PASSES " << passe.size() << '\n';
    cout << "FUTURS " << futur.size() << '\n';
    cout << "EMPILES " << empiles << '\n';
    cout << "FUSIONNES " << fusionnes << '\n';
    cout << "OUBLIES " << oublies << '\n';

    return 0;
}