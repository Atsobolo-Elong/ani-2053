#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;

    int format = 0;
    int exportateur = 0;
    int chargeur = 0;
    int inexpliques = 0;
    int aVerifier = 0;
    int questionsTotal = 0;
    int chargeurHorsCause = 0;

    for (int i = 0; i < n; i++) {
        string propriete;
        string r1, r2, r3;

        cin >> propriete >> r1 >> r2 >> r3;

        string cause;
        string action;
        int questions = 0;

        questions = 1;

        if (r1 == "NON") {
            cause = "FORMAT";
            action = "CHANGER_DE_FORMAT";
            format++;
            chargeurHorsCause++;
        }
        else if (r1 == "?") {
            cause = "A_VERIFIER";
            action = "LIRE_LA_NORME";
            aVerifier++;
        }
        else {
            questions = 2;

            if (r2 == "NON") {
                cause = "EXPORTATEUR";
                action = "PARLER_A_L_ARTISTE";
                exportateur++;
                chargeurHorsCause++;
            }
            else if (r2 == "?") {
                cause = "A_VERIFIER";
                action = "OUVRIR_LES_OCTETS";
                aVerifier++;
            }
            else {
                questions = 3;

                if (r3 == "NON") {
                    cause = "CHARGEUR";
                    action = "CORRIGER_LE_CHARGEUR";
                    chargeur++;
                }
                else if (r3 == "?") {
                    cause = "A_VERIFIER";
                    action = "LIRE_LE_CHARGEUR";
                    aVerifier++;
                }
                else {
                    cause = "INEXPLIQUE";
                    action = "CHERCHER_AILLEURS";
                    inexpliques++;
                }
            }
        }

        questionsTotal += questions;

        cout << propriete << " " << cause << " "
             << action << " " << questions << "\n";
    }

    cout << "FORMAT " << format << "\n";
    cout << "EXPORTATEUR " << exportateur << "\n";
    cout << "CHARGEUR " << chargeur << "\n";
    cout << "INEXPLIQUE " << inexpliques << "\n";
    cout << "A_VERIFIER " << aVerifier << "\n";
    cout << "QUESTIONS " << questionsTotal << "\n";
    cout << "CHARGEUR_HORS_DE_CAUSE " << chargeurHorsCause << "\n";

    return 0;
}