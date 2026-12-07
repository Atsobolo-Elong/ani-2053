#include <iostream>
#include <string>

using namespace std;

int main()
{
    int n;
    cin >> n;

    int nombreDescendre = 0;
    int nombreContourner = 0;
    int nombreChercher = 0;
    int nombreHonnetes = 0;

    // TRAITER CHAQUE DEFAUT
    for (int i = 0; i < n; i++)
    {
        string nom;
        string mot;
        string droit;
        string temoin;
        string genre;
        string commentaire;
        string reversible;
        string retrait;

        int correction;
        int livraison;
        int fichiers;

        // LIRE LES INFORMATIONS DU DEFAUT
        cin >> nom;

        cin >> mot >> droit;
        cin >> mot >> temoin;
        cin >> mot >> genre;
        cin >> mot >> correction;
        cin >> mot >> livraison;
        cin >> mot >> fichiers;
        cin >> mot >> commentaire;
        cin >> mot >> reversible;
        cin >> mot >> retrait;

        string decision;
        string qualite = "";

        // APPLIQUER LES REGLES DE DECISION DANS L'ORDRE
        if (droit == "NON")
        {
            decision = "CONTOURNER";
        }
        else if (temoin == "NON")
        {
            decision = "CHERCHER";
        }
        else if (correction > livraison)
        {
            decision = "CONTOURNER_ET_TICKET";
        }
        else
        {
            decision = "DESCENDRE";
        }

        // EVALUER LA QUALITE UNIQUEMENT SI ON CONTOURNE
        if (decision == "CONTOURNER" ||
            decision == "CONTOURNER_ET_TICKET")
        {
            nombreContourner++;

            if (commentaire == "NON")
            {
                qualite = "SILENCIEUX";
            }
            else if (fichiers > 1 || reversible == "NON")
            {
                qualite = "DEUXIEME_COUCHE";
            }
            else if (retrait == "NON")
            {
                qualite = "SANS_RETRAIT";
            }
            else
            {
                qualite = "HONNETE";
                nombreHonnetes++;
            }
        }
        else if (decision == "DESCENDRE")
        {
            nombreDescendre++;
        }
        else
        {
            nombreChercher++;
        }

        // AFFICHER LE RESULTAT DU DEFAUT
        cout << nom << " " << decision;

        if (!qualite.empty())
        {
            cout << " " << qualite;
        }

        // SIGNALER LES DEFAUTS DE CONCEPTION SAUF SI ON CHERCHE
        if (genre == "CONCEPTION" && decision != "CHERCHER")
        {
            cout << " ANNONCER";
        }

        cout << '\n';
    }

    // AFFICHER LES COMPTEURS FINAUX
    cout << "DESCENDRE " << nombreDescendre << '\n';
    cout << "CONTOURNER " << nombreContourner << '\n';
    cout << "CHERCHER " << nombreChercher << '\n';
    cout << "HONNETES " << nombreHonnetes << '\n';

    return 0;
}