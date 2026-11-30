#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main()
{
    // LECTURE DES PARTIES INTOUCHABLES
    int k;
    string mot;

    cin >> mot >> k;

    vector<string> intouchables;

    for (int i = 0; i < k; i++)
    {
        string partie;
        cin >> partie;

        intouchables.push_back(partie);
    }

    // LECTURE DU NOMBRE DE COMPOSANTS
    int n;
    cin >> n;

    // VARIABLES POUR LES RESULTATS
    int purs = 0;
    int aRevoir = 0;
    int filetsAPoser = 0;

    vector<string> prets;

    // TRAITEMENT DE CHAQUE COMPOSANT
    for (int i = 0; i < n; i++)
    {
        string nom;
        int b;

        cin >> nom >> b;

        // LECTURE DES BESOINS DU COMPOSANT
        vector<string> besoins;

        for (int j = 0; j < b; j++)
        {
            string besoin;
            cin >> besoin;

            besoins.push_back(besoin);
        }

        // LECTURE DES PARTIES MODIFIEES
        int t;
        cin >> t;

        vector<string> modifications;

        for (int j = 0; j < t; j++)
        {
            string partie;
            cin >> partie;

            modifications.push_back(partie);
        }

        // LECTURE DU NOMBRE DE TESTS EXISTANTS
        int e;
        cin >> e;

        // DETERMINATION DU LIEU
        bool besoinGlue = false;
        bool besoinDecoupage = false;

        for (string besoin : besoins)
        {
            if (besoin == "FENETRE" ||
                besoin == "SOURIS" ||
                besoin == "CLAVIER" ||
                besoin == "GPU")
            {
                besoinGlue = true;
            }

            if (besoin == "DISQUE" ||
                besoin == "HORLOGE" ||
                besoin == "RESEAU")
            {
                besoinDecoupage = true;
            }
        }

        string lieu;

        if (besoinGlue)
        {
            lieu = "GLUE";
        }
        else if (besoinDecoupage)
        {
            lieu = "DECOUPER";
        }
        else
        {
            lieu = "FICHIER_PUR";
        }

        // VERIFICATION DES PARTIES INTOUCHABLES
        string touche = "INTACT";
        string partieTrouvee = "";

        for (string modification : modifications)
        {
            for (string partie : intouchables)
            {
                if (modification == partie && partieTrouvee == "")
                {
                    partieTrouvee = modification;
                }
            }
        }

        if (partieTrouvee != "")
        {
            touche = "REVOIR";
        }

        // DETERMINATION DU FILET DE SECURITE
        string filet;

        if (e == 0)
        {
            filet = "FILET_D_ABORD";
            filetsAPoser++;
        }
        else
        {
            filet = "FILET_EXISTANT";
        }

        // MISE A JOUR DES COMPTEURS
        if (lieu == "FICHIER_PUR")
        {
            purs++;
        }

        if (touche == "REVOIR")
        {
            aRevoir++;
        }

        // VERIFICATION SI LE COMPOSANT EST PRET
        if (touche == "INTACT" && filet == "FILET_EXISTANT")
        {
            prets.push_back(nom);
        }

        // AFFICHAGE DU RESULTAT DU COMPOSANT
        cout << nom << " " << lieu << " ";

        if (touche == "REVOIR")
        {
            cout << "REVOIR " << partieTrouvee;
        }
        else
        {
            cout << "INTACT";
        }

        cout << " " << filet << "\n";
    }

    // AFFICHAGE DES RESULTATS FINAUX
    cout << "PURS " << purs << "\n";
    cout << "A_REVOIR " << aRevoir << "\n";
    cout << "FILETS_A_POSER " << filetsAPoser << "\n";

    // AFFICHAGE DES COMPOSANTS PRETS
    cout << "PRETS";

    if (prets.empty())
    {
        cout << " AUCUN";
    }
    else
    {
        for (string nom : prets)
        {
            cout << " " << nom;
        }
    }

    cout << "\n";

    return 0;
}