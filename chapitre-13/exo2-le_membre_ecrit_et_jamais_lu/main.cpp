#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct Membre
{
    string nom;
    bool ecrit = false;
    bool lu = false;
    string premierLieu;
};

int main()
{
    vector<Membre> membres;

    // CONSERVER LES MEMBRES DECLARES
    unordered_map<string, int> indices;

    // CONSERVER LES PREMIERES ECRITURES
    unordered_map<string, string> premieresEcritures;

    // CONSERVER LES MEMBRES LUS
    unordered_set<string> membresLus;

    // ASSOCIER LES GETTERS AUX MEMBRES
    unordered_map<string, vector<string>> getters;

    // CONSERVER LES GETTERS APPELES
    unordered_set<string> appels;

    string ligne;
    int ignores = 0;

    // LIRE TOUTES LES LIGNES
    while (getline(cin, ligne))
    {
        if (ligne.empty())
        {
            continue;
        }

        istringstream flux(ligne);

        string lieu;
        string genre;

        flux >> lieu >> genre;

        // IGNORER LES LIGNES COMMENTEES
        if (genre == "COMMENTE")
        {
            ignores++;
            continue;
        }

        if (genre == "DECL")
        {
            string nom;
            flux >> nom;

            // AJOUTER LE MEMBRE UNE SEULE FOIS
            if (indices.find(nom) == indices.end())
            {
                indices[nom] = static_cast<int>(membres.size());

                Membre membre;
                membre.nom = nom;

                membres.push_back(membre);
            }
        }
        else if (genre == "ECRIT")
        {
            string nom;
            flux >> nom;

            // GARDER LA PREMIERE ECRITURE DANS L ENTREE
            if (premieresEcritures.find(nom) == premieresEcritures.end())
            {
                premieresEcritures[nom] = lieu;
            }
        }
        else if (genre == "LU")
        {
            string nom;
            flux >> nom;

            membresLus.insert(nom);
        }
        else if (genre == "GETTER")
        {
            string getter;
            string nom;

            flux >> getter >> nom;

            getters[getter].push_back(nom);
        }
        else if (genre == "APPEL")
        {
            string getter;
            flux >> getter;

            appels.insert(getter);
        }
    }

    int morts = 0;

    // ANALYSER LES MEMBRES DECLARES
    for (const Membre& membre : membres)
    {
        bool ecrit = false;
        bool lu = membresLus.find(membre.nom) != membresLus.end();
        string lieuEcriture;

        // VERIFIER SI LE MEMBRE A ETE ECRIT
        auto ecriture = premieresEcritures.find(membre.nom);

        if (ecriture != premieresEcritures.end())
        {
            ecrit = true;
            lieuEcriture = ecriture->second;
        }

        // VERIFIER SI UN GETTER DU MEMBRE A ETE APPELE
        for (const auto& getter : getters)
        {
            if (appels.find(getter.first) != appels.end())
            {
                for (const string& nomMembre : getter.second)
                {
                    if (nomMembre == membre.nom)
                    {
                        lu = true;
                    }
                }
            }
        }

        // AFFICHER LE STATUT DU MEMBRE
        if (!ecrit)
        {
            cout << membre.nom << " JAMAIS_ECRIT\n";
        }
        else if (lu)
        {
            cout << membre.nom << " VIVANT\n";
        }
        else
        {
            cout << membre.nom << " MORT "
                 << lieuEcriture << "\n";

            morts++;
        }
    }

    // AFFICHER LES RESULTATS FINAUX
    cout << "MORTS " << morts << "\n";
    cout << "IGNORES " << ignores << "\n";

    return 0;
}