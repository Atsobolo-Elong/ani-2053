#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct Composant {
    string nom;
    int couche;
};

struct Operation {
    string type;
    string a;
    string b;
};

int main() {
    unordered_map<string, Composant> composants;
    vector<Operation> operations;

    int couches[4] = {0, 0, 0, 0};

    string commande;

    // LECTURE DE TOUTE L'ENTREE
    while (cin >> commande) {
        if (commande == "COMPOSANT") {
            string nom;
            int couche;

            cin >> nom >> couche;

            composants[nom] = {nom, couche};
            couches[couche]++;
        }
        else if (commande == "UTILISE") {
            string a, b;

            cin >> a >> b;

            operations.push_back({"UTILISE", a, b});
        }
        else if (commande == "TESTE") {
            string a, mot;

            cin >> a >> mot;

            operations.push_back({"TESTE", a, mot});
        }
    }

    int montees = 0;
    int gardeFou = 0;
    int inconnus = 0;

    vector<string> aRevoir;
    unordered_set<string> dejaSignales;

    // EVALUATION DES OPERATIONS
    for (const Operation& operation : operations) {
        string verdict;

        auto itA = composants.find(operation.a);

        if (operation.type == "UTILISE") {
            auto itB = composants.find(operation.b);

            if (itA == composants.end() ||
                itB == composants.end()) {
                verdict = "INCONNU";
                inconnus++;
            }
            else if (itA->second.couche < itB->second.couche) {
                verdict = "MONTEE";
                montees++;

                if (dejaSignales.insert(operation.a).second) {
                    aRevoir.push_back(operation.a);
                }
            }
            else {
                verdict = "OK";
            }

            cout << "UTILISE "
                 << operation.a << " "
                 << operation.b << " "
                 << verdict << '\n';
        }
        else if (operation.type == "TESTE") {
            if (itA == composants.end()) {
                verdict = "INCONNU";
                inconnus++;
            }
            else if (itA->second.couche == 1 ||
                     itA->second.couche == 2) {
                verdict = "GARDE_FOU";
                gardeFou++;

                if (dejaSignales.insert(operation.a).second) {
                    aRevoir.push_back(operation.a);
                }
            }
            else {
                verdict = "OK";
            }

            cout << "TESTE "
                 << operation.a << " "
                 << operation.b << " "
                 << verdict << '\n';
        }
    }

    // AFFICHAGE DES COMPTEURS
    cout << "COUCHE1 " << couches[1] << '\n';
    cout << "COUCHE2 " << couches[2] << '\n';
    cout << "COUCHE3 " << couches[3] << '\n';

    cout << "MONTEES " << montees << '\n';
    cout << "GARDE_FOU " << gardeFou << '\n';
    cout << "INCONNUS " << inconnus << '\n';

    // AFFICHAGE DES COMPOSANTS A REVOIR
    cout << "A_REVOIR";

    if (aRevoir.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& nom : aRevoir) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}