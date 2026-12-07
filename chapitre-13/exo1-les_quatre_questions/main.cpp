#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int c1, c2, c3, c4;

    cin >> ws;
    string mot;
    cin >> mot >> c1 >> c2 >> c3 >> c4;

    int n;
    cin >> n;

    int chezVous = 0;
    int enDessous = 0;
    int totalMinutes = 0;

    vector<string> plusUneHeure;

    for (int i = 0; i < n; i++)
    {
        string nom;
        string arrive, lu, ailleurs, temoin;

        // LIRE TOUTES LES REPONSES DU DEFAUT
        cin >> nom;
        cin >> mot >> arrive;
        cin >> mot >> lu;
        cin >> mot >> ailleurs;
        cin >> mot >> temoin;

        int questions = 1;
        int minutes = c1;
        string etage;

        // PREMIERE QUESTION : LA VALEUR ARRIVE-T-ELLE ?
        if (arrive == "NON")
        {
            etage = "CHEZ_VOUS";
        }
        else
        {
            // DEUXIEME QUESTION : QUELQU'UN LIT-IL LA VALEUR ?
            questions++;
            minutes += c2;

            if (lu == "NON")
            {
                etage = "EN_DESSOUS";
            }
            else
            {
                // TROISIEME QUESTION : EST-CE QUE CA MARCHE AILLEURS ?
                questions++;
                minutes += c3;

                if (ailleurs == "ECHOUE")
                {
                    etage = "EN_DESSOUS";
                }
                else
                {
                    // QUATRIEME QUESTION : LE TEMOIN REPRODUIT-IL LE DEFAUT ?
                    questions++;
                    minutes += c4;

                    if (temoin == "REPRODUIT")
                    {
                        etage = "EN_DESSOUS";
                    }
                    else
                    {
                        etage = "CHEZ_VOUS";
                    }
                }
            }
        }

        // COMPTER LES DEFAUTS SELON LEUR ETAGE
        if (etage == "CHEZ_VOUS")
        {
            chezVous++;
        }
        else
        {
            enDessous++;
        }

        // AJOUTER LES MINUTES AU TOTAL
        totalMinutes += minutes;

        // GARDER LES DEFAUTS QUI DEPASSE 60 MINUTES
        if (minutes > 60)
        {
            plusUneHeure.push_back(nom);
        }

        // AFFICHER LE RESULTAT DU DEFAUT
        cout << nom << " " << etage << " "
             << questions << " " << minutes << "\n";
    }

    // AFFICHER LES RESULTATS FINAUX
    cout << "CHEZ_VOUS " << chezVous << "\n";
    cout << "EN_DESSOUS " << enDessous << "\n";
    cout << "MINUTES " << totalMinutes << "\n";

    cout << "PLUS_D_UNE_HEURE";

    if (plusUneHeure.empty())
    {
        cout << " AUCUN";
    }
    else
    {
        for (const string& nom : plusUneHeure)
        {
            cout << " " << nom;
        }
    }

    cout << "\n";

    return 0;
}