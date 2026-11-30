#include <iostream>
#include <string>
#include <vector>

using namespace std;

// STRUCTURE POUR STOCKER UN EVENEMENT
struct Evenement
{
    int seconde;
    string action;
};

int main()
{
    string mot;
    string mode;
    int intervalle;
    string document;

    // LECTURE DES INFORMATIONS DE DEPART
    cin >> mot >> mode;
    cin >> mot >> intervalle;
    cin >> mot >> document;

    // INITIALISATION DE L'ETAT DU DOCUMENT
    string cheminCourant = document;

    int changements = 0;
    int documentSauve = 0;
    int tempsEcoule = 0;

    bool change = false;
    bool etoile = false;

    // LECTURE DE TOUS LES EVENEMENTS
    vector<Evenement> evenements;
    Evenement evenement;

    while (cin >> evenement.seconde >> evenement.action)
    {
        evenements.push_back(evenement);
    }

    // INITIALISATION DE LA SIMULATION
    int index = 0;
    int seconde = 0;
    int fin = 0;

    bool termine = false;

    // SIMULATION SECONDE PAR SECONDE
    while (!termine)
    {
        // TRAITEMENT DES EVENEMENTS DE LA SECONDE ACTUELLE
        while (index < (int)evenements.size() &&
               evenements[index].seconde == seconde)
        {
            string action = evenements[index].action;

            // CAS OU LE DOCUMENT EST MODIFIE
            if (action == "CHANGE")
            {
                changements++;
                change = true;
                etoile = true;
            }

            // CAS D'UNE SAUVEGARDE MANUELLE
            else if (action == "CTRL_S")
            {
                cout << seconde << " MANUEL "
                     << cheminCourant << " "
                     << changements << "\n";

                // MISE A JOUR DU DOCUMENT ORIGINAL
                if (cheminCourant == document)
                {
                    documentSauve = changements;
                }

                // REINITIALISATION APRES LA SAUVEGARDE
                etoile = false;
                change = false;
                tempsEcoule = 0;
            }

            // CAS DE LA FERMETURE DE L'OUTIL
            else if (action == "FIN")
            {
                fin = seconde;
                termine = true;
            }

            index++;

            // ARRET IMMEDIAT SI L'OUTIL SE FERME
            if (termine)
            {
                break;
            }
        }

        // AUCUN TICK NE DOIT ETRE EFFECTUE APRES FIN
        if (termine)
        {
            break;
        }

        // LE TEMPS AVANCE A PARTIR DE LA SECONDE 1
        if (seconde >= 1)
        {
            tempsEcoule++;

            // VERIFICATION DES CONDITIONS DE SAUVEGARDE
            if (change && tempsEcoule >= intervalle)
            {
                // CREATION DU CHEMIN DU FICHIER DE SECOURS
                string cheminSecours = cheminCourant + ".auto";

                // AFFICHAGE DE LA SAUVEGARDE AUTOMATIQUE
                cout << seconde << " AUTO "
                     << cheminSecours << " "
                     << changements << "\n";

                // EN MODE NAIF, LE CHEMIN COURANT EST MODIFIE
                if (mode == "NAIF")
                {
                    cheminCourant = cheminSecours;
                    etoile = false;
                }

                // REINITIALISATION APRES LE SECOURS
                change = false;
                tempsEcoule = 0;
            }
        }

        seconde++;
    }

    // AFFICHAGE DU BILAN FINAL
    cout << "FIN " << fin << "\n";

    cout << "CHEMIN_COURANT "
         << cheminCourant << "\n";

    cout << "ETOILE ";

    if (etoile)
    {
        cout << "OUI\n";
    }
    else
    {
        cout << "NON\n";
    }

    // AFFICHAGE DE L'ETAT DU DOCUMENT ORIGINAL
    cout << "DOCUMENT "
         << documentSauve << " SUR "
         << changements << "\n";

    // CALCUL DES MODIFICATIONS ABSENTES DU DOCUMENT ORIGINAL
    int horsDocument = changements - documentSauve;

    cout << "HORS_DOCUMENT "
         << horsDocument << "\n";

    return 0;
}