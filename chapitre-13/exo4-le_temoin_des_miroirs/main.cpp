#include <iostream>
#include <string>

using namespace std;

int main()
{
    string moteur;
    cin >> moteur >> moteur;

    int n;
    cin >> n;

    int echecs = 0;
    int aveugles = 0;

    for (int i = 0; i < n; i++)
    {
        string nom;
        long long x, y, w, h;
        int fx, fy;

        cin >> nom >> x >> y >> w >> h >> fx >> fy;

        // COORDONNEES SANS RETOURNEMENT
        long long u0 = x;
        long long v0 = y;
        long long u1 = x + w;
        long long v1 = y + h;

        // COORDONNEES ATTENDUES PAR LE TEMOIN
        long long attenduU0 = u0;
        long long attenduV0 = v0;
        long long attenduU1 = u1;
        long long attenduV1 = v1;

        // APPLIQUER LE RETOURNEMENT SELON X
        if (fx == 1)
        {
            attenduU0 = u1;
            attenduU1 = u0;
        }

        // APPLIQUER LE RETOURNEMENT SELON Y
        if (fy == 1)
        {
            attenduV0 = v1;
            attenduV1 = v0;
        }

        // COORDONNEES DONNEES PAR LE MOTEUR
        long long moteurU0 = u0;
        long long moteurV0 = v0;
        long long moteurU1 = u1;
        long long moteurV1 = v1;

        // LE MOTEUR CORRIGE APPLIQUE LES RETOURNEMENTS
        if (moteur == "AVEC_CORRECTION")
        {
            moteurU0 = attenduU0;
            moteurV0 = attenduV0;
            moteurU1 = attenduU1;
            moteurV1 = attenduV1;
        }

        string verdict;

        // VERIFIER SI LE SPRITE DEMANDE UN RETOURNEMENT
        if (fx == 0 && fy == 0)
        {
            verdict = "AVEUGLE";
            aveugles++;
        }
        else
        {
            // COMPARER LE RESULTAT DU MOTEUR ET CELUI DU TEMOIN
            if (moteurU0 == attenduU0 &&
                moteurV0 == attenduV0 &&
                moteurU1 == attenduU1 &&
                moteurV1 == attenduV1)
            {
                verdict = "OK";
            }
            else
            {
                verdict = "ECHEC";
                echecs++;
            }
        }

        // AFFICHER LES COORDONNEES DONNEES PAR LE MOTEUR
        cout << nom << " "
             << moteurU0 << " "
             << moteurV0 << " "
             << moteurU1 << " "
             << moteurV1 << " "
             << verdict << "\n";
    }

    // AFFICHER LES RESULTATS FINAUX
    cout << "ECHECS " << echecs << "\n";
    cout << "AVEUGLES " << aveugles << "\n";

    if (echecs > 0)
    {
        cout << "DEFAUT_PROUVE OUI\n";
    }
    else
    {
        cout << "DEFAUT_PROUVE NON\n";
    }

    return 0;
}