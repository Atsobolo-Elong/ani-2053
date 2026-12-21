#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <set>

using namespace std;

int main() {
    int n;
    cin >> n;

    map<pair<string, string>, string> contrat;

    for (int i = 0; i < n; i++) {
        string format, propriete, etat;
        cin >> format >> propriete >> etat;

        contrat[{format, propriete}] = etat;
    }

    int m;
    cin >> m;

    int portees = 0;
    int definitives = 0;
    int revisables = 0;
    int muettes = 0;

    vector<string> formatsADocumenter;
    set<string> formatsDejaVus;

    for (int i = 0; i < m; i++) {
        string format, propriete;
        cin >> format >> propriete;

        auto it = contrat.find({format, propriete});

        if (it == contrat.end()) {
            cout << format << " " << propriete << " MUET\n";
            muettes++;

            if (formatsDejaVus.insert(format).second) {
                formatsADocumenter.push_back(format);
            }
        }
        else if (it->second == "LU") {
            cout << format << " " << propriete << " PORTE\n";
            portees++;
        }
        else if (it->second == "FORMAT_NON") {
            cout << format << " " << propriete << " PERDU_DEFINITIF\n";
            definitives++;
        }
        else if (it->second == "CHARGEUR_NON") {
            cout << format << " " << propriete << " PERDU_REVISABLE\n";
            revisables++;
        }
    }

    cout << "PORTEES " << portees << "\n";
    cout << "DEFINITIVES " << definitives << "\n";
    cout << "REVISABLES " << revisables << "\n";
    cout << "MUETTES " << muettes << "\n";

    cout << "A_DOCUMENTER";

    if (formatsADocumenter.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& format : formatsADocumenter) {
            cout << " " << format;
        }
    }

    cout << "\n";

    return 0;
}