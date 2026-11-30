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

// VARIABLES PRINCIPALES DU PROGRAMME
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

    int tempsEcoule = 0;
    int changements = 0;
    int documentSauve = 0;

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

            // CAS OU LA PLANCHE EST MODIFIEE
            if (action == "CHANGE")
            {
                changements++;

                change = true;
                etoile = true;
            }

            // CAS D'UNE SAUVEGARDE MANUELLE
            else if (action == "CTRL_S")
            {
                cout << seconde << " MANUELLE "
                     << cheminCourant << " "
                     << changements << "\n";

                // MISE A JOUR DU DOCUMENT ORIGINAL
                if (cheminCourant == document)
                {
                    documentSauve = changements;
                }

                // LA SAUVEGARDE MANUELLE REUSSIT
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

            // ON ARRETE IMMEDIATEMENT SI L'OUTIL SE FERME
            if (termine)
            {
                break;
            }
        }

        // ON NE FAIT PAS DE TICK APRES FIN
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

                // EN MODE NAIF, LA GLUE UTILISE LA FONCTION D'ENREGISTREMENT
                if (mode == "NAIF")
                {
                    cheminCourant = cheminSecours;
                    etoile = false;
                }

                // LA SAUVEGARDE AUTOMATIQUE EST TERMINEE
                change = false;
                tempsEcoule = 0;
            }
        }

        seconde++;
    }

    // AFFICHAGE DES INFORMATIONS FINALES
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

    // CALCUL DES CHANGEMENTS NON ENREGISTRES DANS LE DOCUMENT ORIGINAL
    int horsDocument = changements - documentSauve;

    cout << "HORS_DOCUMENT "
         << horsDocument << "\n";

    return 0;
}