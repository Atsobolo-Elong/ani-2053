#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

struct Correction {
    string nom;
    int valeur;
    int cout;
    int position;
};

int main() {
    vector<Correction> corrections;
    unordered_map<string, int> indices;

    vector<string> abandons;

    int notes = 0;
    int hesitations = 0;
    int questions = 0;
    int contournements = 0;
    int nonEssayes = 0;
    int abandonsTotal = 0;
    int annulations = 0;

    string premiereAnnulation = "AUCUNE";

    string heure;
    string genre;
    string nom;

    int secondes;
    int valeur;
    int coutCorrection;

    // LECTURE DES NOTES
    while (cin >> heure >> genre >> secondes
              >> valeur >> coutCorrection >> nom) {

        // IGNORER LES HESITATIONS DE MOINS DE 3 SECONDES
        if (genre == "HESITATION" && secondes < 3) {
            continue;
        }

        notes++;

        // COMPTAGE DES GENRES
        if (genre == "HESITATION") {
            hesitations++;
        }
        else if (genre == "QUESTION") {
            questions++;
        }
        else if (genre == "CONTOURNEMENT") {
            contournements++;
        }
        else if (genre == "NON_ESSAYE") {
            nonEssayes++;
        }
        else if (genre == "ABANDON") {
            abandonsTotal++;
            abandons.push_back(nom);
        }
        else if (genre == "ANNULATION") {
            annulations++;

            if (premiereAnnulation == "AUCUNE") {
                premiereAnnulation = heure;
            }
        }

        // RECHERCHE OU CREATION DE LA CORRECTION
        auto it = indices.find(nom);

        if (it == indices.end()) {
            int position = static_cast<int>(corrections.size());

            indices[nom] = position;

            corrections.push_back({
                nom,
                valeur,
                coutCorrection,
                position
            });
        }
        else {
            Correction& correction = corrections[it->second];

            if (valeur > correction.valeur) {
                correction.valeur = valeur;
            }
        }
    }

    // SEPARATION DES CORRECTIONS
    vector<Correction> jourMeme;
    vector<Correction> ensuite;

    for (const Correction& correction : corrections) {
        if (correction.cout <= 5) {
            jourMeme.push_back(correction);
        }
        else {
            ensuite.push_back(correction);
        }
    }

    // TRI DES CORRECTIONS A FAIRE ENSUITE
    sort(ensuite.begin(), ensuite.end(),
        [](const Correction& a, const Correction& b) {
            if (a.valeur != b.valeur) {
                return a.valeur > b.valeur;
            }

            if (a.cout != b.cout) {
                return a.cout < b.cout;
            }

            return a.position < b.position;
        }
    );

    // AFFICHAGE DES COMPTEURS
    cout << "NOTES " << notes << '\n';
    cout << "HESITATIONS " << hesitations << '\n';
    cout << "QUESTIONS " << questions << '\n';
    cout << "CONTOURNEMENTS " << contournements << '\n';
    cout << "NON_ESSAYES " << nonEssayes << '\n';
    cout << "ABANDONS " << abandonsTotal << '\n';
    cout << "ANNULATIONS " << annulations << '\n';

    cout << "PREMIERE_ANNULATION "
         << premiereAnnulation << '\n';

    // AFFICHAGE DES ABANDONS
    cout << "LE_PLUS_GRAVE";

    if (abandons.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& abandon : abandons) {
            cout << " " << abandon;
        }
    }

    cout << '\n';

    // AFFICHAGE DES CORRECTIONS DU JOUR
    cout << "JOUR_MEME";

    if (jourMeme.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const Correction& correction : jourMeme) {
            cout << " " << correction.nom;
        }
    }

    cout << '\n';

    // AFFICHAGE DES AUTRES CORRECTIONS
    cout << "ENSUITE";

    if (ensuite.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const Correction& correction : ensuite) {
            cout << " " << correction.nom;
        }
    }

    cout << '\n';

    return 0;
}