#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int largeur, hauteur;
    string mot;

    // LIRE LES DIMENSIONS DE LA TEXTURE
    cin >> mot >> largeur >> hauteur;

    // STOCKER LA TEXTURE ORIGINALE
    vector<vector<int>> texture(hauteur, vector<int>(largeur));

    for (int y = 0; y < hauteur; y++)
    {
        for (int x = 0; x < largeur; x++)
        {
            cin >> texture[y][x];
        }
    }

    int k;
    cin >> k;

    int aveugles = 0;
    int echecs = 0;

    // TRAITER CHAQUE TEST
    for (int i = 0; i < k; i++)
    {
        string nom;
        string flip;

        cin >> nom >> flip;

        // STOCKER L IMAGE REELLEMENT PRODUITE
        vector<vector<int>> obtenue(hauteur, vector<int>(largeur));

        for (int y = 0; y < hauteur; y++)
        {
            for (int x = 0; x < largeur; x++)
            {
                cin >> obtenue[y][x];
            }
        }

        bool retournerX = (flip == "X" || flip == "XY");
        bool retournerY = (flip == "Y" || flip == "XY");

        bool pixelTrouve = false;
        int pixelX = 0;
        int pixelY = 0;
        int valeurAttendue = 0;

        // RECHERCHER LE PREMIER PIXEL QUI DISTINGUE
        for (int y = 0; y < hauteur && !pixelTrouve; y++)
        {
            for (int x = 0; x < largeur && !pixelTrouve; x++)
            {
                int sourceX = x;
                int sourceY = y;

                // CALCULER LES COORDONNEES DE LA TEXTURE
                if (retournerX)
                {
                    sourceX = largeur - 1 - x;
                }

                if (retournerY)
                {
                    sourceY = hauteur - 1 - y;
                }

                int attendu = texture[sourceY][sourceX];

                // COMPARER AVEC LA TEXTURE ORIGINALE
                if (attendu != texture[y][x])
                {
                    pixelTrouve = true;
                    pixelX = x;
                    pixelY = y;
                    valeurAttendue = attendu;
                }
            }
        }

        // UN TEST SANS PIXEL DISTINCTIF EST AVEUGLE
        if (!pixelTrouve)
        {
            cout << nom << " AVEUGLE\n";
            aveugles++;
        }
        else
        {
            int differences = 0;

            // COMPARER TOUS LES PIXELS AVEC L IMAGE ATTENDUE
            for (int y = 0; y < hauteur; y++)
            {
                for (int x = 0; x < largeur; x++)
                {
                    int sourceX = x;
                    int sourceY = y;

                    if (retournerX)
                    {
                        sourceX = largeur - 1 - x;
                    }

                    if (retournerY)
                    {
                        sourceY = hauteur - 1 - y;
                    }

                    int attendu = texture[sourceY][sourceX];

                    if (obtenue[y][x] != attendu)
                    {
                        differences++;
                    }
                }
            }

            // AFFICHER LE RESULTAT DU TEST
            if (differences == 0)
            {
                cout << nom << " PIXEL "
                     << pixelX << " " << pixelY
                     << " ATTENDU " << valeurAttendue
                     << " OK\n";
            }
            else
            {
                cout << nom << " PIXEL "
                     << pixelX << " " << pixelY
                     << " ATTENDU " << valeurAttendue
                     << " ECHEC " << differences << "\n";

                echecs++;
            }
        }
    }

    // AFFICHER LES RESULTATS FINAUX
    cout << "AVEUGLES " << aveugles << "\n";
    cout << "ECHECS " << echecs << "\n";

    return 0;
}