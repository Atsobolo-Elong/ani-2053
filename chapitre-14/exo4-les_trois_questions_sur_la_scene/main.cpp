#include <iostream>
#include <string>
#include <vector>
#include <set>

int main()
{
    std::vector<std::string> membres;
    std::set<std::string> membresConnus;

    std::vector<std::string> methodesPubliques;
    std::set<std::string> methodesConnues;

    std::set<std::string> appelants;
    std::set<std::string> applications;

    long long corpsEvites = 0;
    bool appelMoteur = false;

    std::string genre;

    // LIRE LES INFORMATIONS JUSQU'A LA FIN DE L'ENTREE
    while (std::cin >> genre)
    {
        if (genre == "MEMBRE")
        {
            std::string nom;
            std::cin >> nom;

            // CONSERVER CHAQUE MEMBRE UNE SEULE FOIS
            if (membresConnus.insert(nom).second)
            {
                membres.push_back(nom);
            }
        }
        else if (genre == "METHODE")
        {
            std::string nom;
            std::string acces;

            std::cin >> nom >> acces;

            // CONSERVER LES METHODES PUBLIQUES DISTINCTES
            if (acces == "PUBLIQUE")
            {
                if (methodesConnues.insert(nom).second)
                {
                    methodesPubliques.push_back(nom);
                }
            }
        }
        else if (genre == "CORPS")
        {
            std::string nom;
            long long lignes;

            std::cin >> nom >> lignes;

            // ADDITIONNER LES LIGNES DE TOUS LES CORPS
            corpsEvites += lignes;
        }
        else if (genre == "APPEL")
        {
            std::string chemin;
            std::cin >> chemin;

            // COMPTER CHAQUE FICHIER APPELANT UNE SEULE FOIS
            appelants.insert(chemin);

            // DETECTER UN APPEL PROVENANT DU MOTEUR
            if (chemin.rfind("Engine/", 0) == 0 ||
                chemin.rfind("Kernel/", 0) == 0)
            {
                appelMoteur = true;
            }
            else if (chemin.rfind("Applications/", 0) == 0)
            {
                // EXTRAIRE LE NOM DE L'APPLICATION
                std::size_t debut = 13;
                std::size_t fin = chemin.find('/', debut);

                if (fin != std::string::npos)
                {
                    applications.insert(
                        chemin.substr(debut, fin - debut)
                    );
                }
            }
        }
    }

    // AFFICHER LES MEMBRES
    std::cout << "POSSEDE " << membres.size();

    for (const std::string& nom : membres)
    {
        std::cout << " " << nom;
    }

    std::cout << '\n';

    // DETERMINER QUI APPELLE LA CLASSE
    std::cout << "APPELE_PAR ";

    if (appelants.empty())
    {
        std::cout << "PERSONNE";
    }
    else if (appelMoteur)
    {
        std::cout << "MOTEUR";
    }
    else if (applications.size() == 1)
    {
        std::cout << "UNE_APPLICATION "
                  << *applications.begin();
    }
    else
    {
        std::cout << "APPLICATIONS "
                  << applications.size();
    }

    std::cout << '\n';

    // AFFICHER LE NOMBRE DE FICHIERS APPELANTS
    std::cout << "APPELANTS "
              << appelants.size() << '\n';

    // AFFICHER LES METHODES PUBLIQUES
    std::cout << "PROMET " << methodesPubliques.size();

    for (const std::string& nom : methodesPubliques)
    {
        std::cout << " " << nom;
    }

    std::cout << '\n';

    // AFFICHER LE TOTAL DES CORPS EVITES
    std::cout << "CORPS_EVITES "
              << corpsEvites << '\n';

    // DETERMINER LE VERDICT
    std::cout << "VERDICT ";

    if (membres.size() <= 3)
    {
        std::cout << "SIMPLE";
    }
    else
    {
        std::cout << "RICHE";
    }

    std::cout << '\n';

    return 0;
}