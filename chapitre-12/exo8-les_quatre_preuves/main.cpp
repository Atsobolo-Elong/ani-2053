#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    // DECLARATION DES VARIABLES
    int avertissementsAvant;
    int avertissementsApres;

    int totalTests;
    int echecsTests;

    int hauteur;
    int largeur;

    string usage;

    // LECTURE DES AVERTISSEMENTS
    string mot;

    cin >> mot >> avertissementsAvant >> avertissementsApres;

    // LECTURE DES RESULTATS DES TESTS
    cin >> mot >> totalTests >> echecsTests;

    // LECTURE DES DIMENSIONS DES CAPTURES
    cin >> mot >> hauteur >> largeur;

    // STOCKAGE DE LA PREMIERE CAPTURE
    vector<string> captureAvant(hauteur);

    for (int i = 0; i < hauteur; i++)
    {
        cin >> captureAvant[i];
    }

    // STOCKAGE DE LA DEUXIEME CAPTURE
    vector<string> captureApres(hauteur);

    for (int i = 0; i < hauteur; i++)
    {
        cin >> captureApres[i];
    }

    // LECTURE DU COMPTE RENDU D'USAGE
    cin >> mot >> usage;

    // INITIALISATION DU COUT ET DU VERDICT
    int coutTotal = 0;
    int preuveTombee = 0;

    // PREUVE 1 : COMPILATION
    coutTotal += 30;

    if (avertissementsApres <= avertissementsAvant)
    {
        cout << "1 COMPILATION OK\n";
    }
    else
    {
        int difference = avertissementsApres - avertissementsAvant;

        cout << "1 COMPILATION ECHEC +" << difference << "\n";

        preuveTombee = 1;
    }

    // PREUVE 2 : TESTS
    if (preuveTombee == 0)
    {
        coutTotal += 60;

        if (totalTests == 0)
        {
            cout << "2 TESTS ECHEC AUCUN_TEST\n";

            preuveTombee = 2;
        }
        else if (echecsTests > 0)
        {
            cout << "2 TESTS ECHEC " << echecsTests << "\n";

            preuveTombee = 2;
        }
        else
        {
            cout << "2 TESTS OK " << totalTests << "\n";
        }
    }
    else
    {
        cout << "2 TESTS NON_JOUEE\n";
    }

    // PREUVE 3 : COMPARAISON DES CAPTURES
    if (preuveTombee == 0)
    {
        coutTotal += 180;

        int differences = 0;

        int premiereLigne = 0;
        int premiereColonne = 0;

        // COMPARAISON DE CHAQUE PIXEL
        for (int i = 0; i < hauteur; i++)
        {
            for (int j = 0; j < largeur; j++)
            {
                if (captureAvant[i][j] != captureApres[i][j])
                {
                    differences++;

                    // MEMORISER LE PREMIER PIXEL DIFFERENT
                    if (premiereLigne == 0)
                    {
                        premiereLigne = i + 1;
                        premiereColonne = j + 1;
                    }
                }
            }
        }

        // VERIFICATION DU RESULTAT DE LA COMPARAISON
        if (differences == 0)
        {
            cout << "3 CAPTURES OK\n";
        }
        else
        {
            cout << "3 CAPTURES ECHEC "
                 << differences << " "
                 << premiereLigne << " "
                 << premiereColonne << "\n";

            preuveTombee = 3;
        }
    }
    else
    {
        cout << "3 CAPTURES NON_JOUEE\n";
    }

    // PREUVE 4 : UTILISATION PAR UNE AUTRE PERSONNE
    if (preuveTombee == 0)
    {
        coutTotal += 600;

        if (usage == "RAS")
        {
            cout << "4 USAGE OK\n";
        }
        else
        {
            cout << "4 USAGE ECHEC\n";

            preuveTombee = 4;
        }
    }
    else
    {
        cout << "4 USAGE NON_JOUEE\n";
    }

    // AFFICHAGE DU COUT TOTAL
    cout << "COUT " << coutTotal << "\n";

    // AFFICHAGE DU VERDICT FINAL
    if (preuveTombee == 0)
    {
        cout << "VERDICT RIEN_CASSE\n";
    }
    else
    {
        cout << "VERDICT CASSE " << preuveTombee << "\n";
    }

    return 0;
}