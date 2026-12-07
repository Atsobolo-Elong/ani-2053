#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Ligne
{
    string auteur;
    string texte;
    vector<int> dependances;
    bool gardee = true;
};

int main()
{
    string mot;
    int r;

    cin >> mot >> r;

    vector<int> defaut(r);

    for (int i = 0; i < r; i++)
    {
        cin >> defaut[i];
    }

    int n;
    cin >> n;

    string reste;
    getline(cin, reste);

    vector<Ligne> lignes(n + 1);

    // LIRE LES LIGNES DU PROGRAMME
    for (int i = 0; i < n; i++)
    {
        getline(cin, reste);

        istringstream flux(reste);

        int numero;
        int d;
        string auteur;

        flux >> numero >> auteur >> d;

        lignes[numero].auteur = auteur;

        // LIRE LES DEPENDANCES
        for (int j = 0; j < d; j++)
        {
            int dependance;
            flux >> dependance;
            lignes[numero].dependances.push_back(dependance);
        }

        // CONSERVER LE TEXTE COMPLET DE LA LIGNE
        getline(flux, lignes[numero].texte);

        // RETIRER L'ESPACE SEPARATEUR AVANT LE TEXTE
        if (!lignes[numero].texte.empty() &&
            lignes[numero].texte[0] == ' ')
        {
            lignes[numero].texte.erase(0, 1);
        }
    }

    int essais = 0;
    int refus = 0;

    vector<int> decisives;

    // ESSAYER DE RETIRER LES LIGNES DE LA DERNIERE A LA PREMIERE
    for (int k = n; k >= 1; k--)
    {
        essais++;

        // RETIRER TEMPORAIREMENT LA LIGNE
        lignes[k].gardee = false;

        bool compilationImpossible = false;

        // VERIFIER LES DEPENDANCES DES LIGNES ENCORE GARDEES
        for (int i = 1; i <= n; i++)
        {
            if (!lignes[i].gardee)
            {
                continue;
            }

            for (int dep : lignes[i].dependances)
            {
                if (!lignes[dep].gardee)
                {
                    compilationImpossible = true;
                    break;
                }
            }

            if (compilationImpossible)
            {
                break;
            }
        }

        // SI LA COMPILATION EST IMPOSSIBLE, REMETTRE LA LIGNE
        if (compilationImpossible)
        {
            lignes[k].gardee = true;
            refus++;
            continue;
        }

        // VERIFIER SI LE DEFAUT EST TOUJOURS PRESENT
        bool defautPresent = true;

        for (int numero : defaut)
        {
            if (!lignes[numero].gardee)
            {
                defautPresent = false;
                break;
            }
        }

        // SI LE DEFAUT DISPARAIT, LA LIGNE EST DECISIVE
        if (!defautPresent)
        {
            lignes[k].gardee = true;
            decisives.push_back(k);
        }
    }

    // AFFICHER LES LIGNES GARDEES DANS L'ORDRE
    int nombreGardees = 0;

    for (int i = 1; i <= n; i++)
    {
        if (lignes[i].gardee)
        {
            cout << i << " " << lignes[i].texte << '\n';
            nombreGardees++;
        }
    }

    cout << "LIGNES " << nombreGardees << '\n';
    cout << "ESSAIS " << essais << '\n';
    cout << "REFUS " << refus << '\n';

    // TRIER LES LIGNES DECISIVES
    sort(decisives.begin(), decisives.end());

    cout << "DECISIVES";

    for (int numero : decisives)
    {
        cout << " " << numero;
    }

    cout << '\n';

    // RECHERCHER LA PLUS PETITE LIGNE DECISIVE DE L'APPLICATION
    int premiereLigneApp = -1;

    for (int numero : decisives)
    {
        if (lignes[numero].auteur == "APP")
        {
            if (premiereLigneApp == -1 || numero < premiereLigneApp)
            {
                premiereLigneApp = numero;
            }
        }
    }

    // AFFICHER LE VERDICT
    if (premiereLigneApp != -1)
    {
        cout << "VERDICT REGARDEZ_LIGNE "
             << premiereLigneApp << '\n';
    }
    else
    {
        cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}