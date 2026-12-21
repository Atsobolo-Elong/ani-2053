#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    long long taille;
    long long profondeur;
    long long budget;

    cin >> taille >> profondeur >> budget;

    long long parElement = taille * profondeur;
    long long nombrePlanches = 0;

    long long elements;

    while (cin >> elements) {
        long long coutTotal = parElement * elements;

        // ARRONDIR LES MIO AU CENTIEME, UNE MOITIE VERS LE HAUT
        long long mioCentiemes =
            (coutTotal * 100 + 524288) / 1048576;

        cout << elements
             << " COUT " << coutTotal
             << " MIO " << mioCentiemes / 100
             << "." << setw(2) << setfill('0')
             << mioCentiemes % 100
             << setfill(' ')
             << " VERDICT ";

        if (coutTotal <= budget) {
            cout << "INSTANTANE\n";
        } else {
            cout << "INVERSE\n";
        }

        ++nombrePlanches;
    }

    long long seuil = budget / parElement;

    cout << "PLANCHES " << nombrePlanches << '\n';
    cout << "PAR_ELEMENT " << parElement << '\n';
    cout << "SEUIL " << seuil << '\n';

    return 0;
}