#include <iostream>
#include <string>

using namespace std;

int main()
{
    // LECTURE DES INFORMATIONS DU DOCUMENT
    string mot;
    int intervalle;
    string document;

    cin >> mot >> intervalle >> mot >> document;

    // INITIALISATION DES VARIABLES
    int tempsEcoule = 0;
    int instant = 0;

    bool change = false;
    bool disqueOK = true;

    int sauvegardes = 0;
    int echecs = 0;

    // DETERMINATION DU NOM DU FICHIER DE SECOURS
    string secours;

    if (document == "-")
    {
        secours = "planche-sans-nom.nkref.auto";
    }
    else
    {
        secours = document + ".auto";
    }

    // LECTURE DES COMMANDES JUSQU'A LA FIN DE L'ENTREE
    string commande;

    while (cin >> commande)
    {
        // CAS OU LA PLANCHE EST MODIFIEE
        if (commande == "TOUCH")
        {
            change = true;
        }

        // CAS OU LE TEMPS AVANCE
        else if (commande == "TICK")
        {
            int duree;
            cin >> duree;

            // LE TEMPS AVANCE UNIQUEMENT SI LA DUREE EST POSITIVE
            if (duree > 0)
            {
                instant += duree;
                tempsEcoule += duree;
            }

            // VERIFICATION DES CONDITIONS DE SAUVEGARDE
            if (change && tempsEcoule >= intervalle)
            {
                if (disqueOK)
                {
                    cout << instant << " SECOURS\n";

                    sauvegardes++;

                    // LA SAUVEGARDE A REUSSI
                    change = false;
                    tempsEcoule = 0;
                }
                else
                {
                    cout << instant << " ECHEC\n";

                    // UNE ECRITURE ECHOUEE NE REMET PAS LES COMPTEURS A ZERO
                    echecs++;
                }
            }
        }

        // CAS D'UNE SAUVEGARDE MANUELLE
        else if (commande == "CTRL_S")
        {
            if (disqueOK)
            {
                cout << instant << " MANUELLE\n";

                // LA SAUVEGARDE MANUELLE A REUSSI
                change = false;
                tempsEcoule = 0;
            }
            else
            {
                cout << instant << " MANUELLE_ECHEC\n";

                echecs++;
            }
        }

        // CAS OU LE DISQUE EST PLEIN
        else if (commande == "DISQUE")
        {
            string etat;
            cin >> etat;

            if (etat == "PLEIN")
            {
                disqueOK = false;
            }
            else if (etat == "OK")
            {
                disqueOK = true;
            }
        }
    }

    // AFFICHAGE DES RESULTATS FINAUX
    cout << "SAUVEGARDES " << sauvegardes << "\n";
    cout << "ECHECS " << echecs << "\n";

    // AFFICHAGE DE L'ETAT DES MODIFICATIONS
    cout << "EN_ATTENTE ";

    if (change)
    {
        cout << "OUI\n";
    }
    else
    {
        cout << "NON\n";
    }

    // AFFICHAGE DU NOM DU FICHIER DE SECOURS
    cout << "SECOURS_NOM " << secours << "\n";

    return 0;
}