#include <iostream>
#include <string>
#include <set>

using namespace std;

int main() {
    long long elements;
    long long taille;

    cin >> elements >> taille;

    int m;
    cin >> m;

    long long totalInverse = 0;
    long long totalInstantane = 0;
    int inversesAEcrire = 0;
    int plusCheres = 0;

    set<string> genres;

    for (int i = 0; i < m; ++i) {
        string operation;
        cin >> operation;

        long long k = 0;

        if (operation != "REORDONNER") {
            cin >> k;
        }

        long long inverse = 0;
        long long instantane = elements * taille;

        if (operation == "DEPLACER") {
            inverse = 8 + 4 * k;
        } else if (operation == "TOURNER") {
            inverse = 4 + 4 * k;
        } else if (operation == "REORDONNER") {
            inverse = 8;
        } else if (operation == "SUPPRIMER") {
            inverse = k * (taille + 4);
        } else if (operation == "RANGER") {
            inverse = 12 * k;
        } else if (operation == "AJOUTER") {
            inverse = 4 * k;
        }

        cout << operation
             << " INVERSE " << inverse
             << " INSTANTANE " << instantane
             << " RETENU ";

        if (inverse < instantane) {
            cout << "INVERSE\n";
        } else {
            cout << "INSTANTANE\n";
            ++plusCheres;
        }

        totalInverse += inverse;
        totalInstantane += instantane;

        genres.insert(operation);

        if (operation == "SUPPRIMER") {
            elements -= k;
        } else if (operation == "AJOUTER") {
            elements += k;
        }
    }

    inversesAEcrire = static_cast<int>(genres.size());

    cout << "TOTAL_INVERSE " << totalInverse << '\n';
    cout << "TOTAL_INSTANTANE " << totalInstantane << '\n';
    cout << "INVERSES_A_ECRIRE " << inversesAEcrire << '\n';
    cout << "PLUS_CHERES " << plusCheres << '\n';
    cout << "ELEMENTS " << elements << '\n';

    return 0;
}