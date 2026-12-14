#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>

struct Piege
{
    std::string etiquette;
    std::set<std::string> applications;
    int commentaires = 0;
};

struct Correction
{
    std::string endroit;
    long long appelants = 0;
};

int main()
{
    int n;
    std::cin >> n;

    std::vector<Piege> pieges;
    std::map<std::string, int> indices;

    // LIRE LES COMMENTAIRES D'AVERTISSEMENT
    for (int i = 0; i < n; ++i)
    {
        std::string application;
        std::string lieu;
        std::string etiquette;

        std::cin >> application >> lieu >> etiquette;

        // RECHERCHER SI LE PIEGE EXISTE DEJA
        if (indices.find(etiquette) == indices.end())
        {
            indices[etiquette] = static_cast<int>(pieges.size());

            Piege nouveau;
            nouveau.etiquette = etiquette;

            pieges.push_back(nouveau);
        }

        Piege& piege = pieges[indices[etiquette]];

        piege.applications.insert(application);
        ++piege.commentaires;
    }

    int m;
    std::cin >> m;

    std::map<std::string, Correction> corrections;

    // LIRE LES CORRECTIONS POSSIBLES
    for (int i = 0; i < m; ++i)
    {
        std::string etiquette;
        std::string endroit;
        long long appelants;

        std::cin >> etiquette >> endroit >> appelants;

        // CONSERVER LA CORRECTION QUI CASSE LE MOINS D'APPELANTS
        auto it = corrections.find(etiquette);

        if (it == corrections.end())
        {
            corrections[etiquette] = {endroit, appelants};
        }
        else if (appelants < it->second.appelants)
        {
            it->second = {endroit, appelants};
        }
    }

    int bibliotheque = 0;
    int locaux = 0;

    long long commentairesEvites = 0;
    long long casseTotal = 0;

    // TRAITER CHAQUE PIEGE DANS SON ORDRE D'APPARITION
    for (const Piege& piege : pieges)
    {
        int nombreApplications =
            static_cast<int>(piege.applications.size());

        if (nombreApplications >= 2)
        {
            ++bibliotheque;
            commentairesEvites += piege.commentaires;

            std::cout << piege.etiquette
                      << " BIBLIOTHEQUE "
                      << nombreApplications;

            auto it = corrections.find(piege.etiquette);

            if (it == corrections.end())
            {
                std::cout << " CORRIGER AUCUN\n";
            }
            else
            {
                std::cout << " CORRIGER "
                          << it->second.endroit
                          << " CASSE "
                          << it->second.appelants
                          << '\n';

                casseTotal += it->second.appelants;
            }
        }
        else
        {
            ++locaux;

            std::cout << piege.etiquette
                      << " LOCAL "
                      << nombreApplications
                      << '\n';
        }
    }

    // AFFICHER LES TOTAUX
    std::cout << "BIBLIOTHEQUE "
              << bibliotheque << '\n';

    std::cout << "LOCAUX "
              << locaux << '\n';

    std::cout << "COMMENTAIRES_EVITES "
              << commentairesEvites << '\n';

    std::cout << "CASSE_TOTAL "
              << casseTotal << '\n';

    return 0;
}