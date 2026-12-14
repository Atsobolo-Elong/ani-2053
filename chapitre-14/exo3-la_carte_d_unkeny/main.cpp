#include <iostream>
#include <string>
#include <map>

int main()
{
    std::map<std::string, int> dossiers;

    int racine = 0;
    int fichiers = 0;

    std::string chemin;

    // LIRE LES CHEMINS JUSQU'A LA FIN DE L'ENTREE
    while (std::getline(std::cin, chemin))
    {
        if (chemin.empty())
            continue;

        ++fichiers;

        // RECHERCHER LE PREMIER SEPARATEUR
        std::size_t position = chemin.find('/');

        // FICHIER PLACE A LA RACINE
        if (position == std::string::npos)
        {
            ++racine;
        }
        else
        {
            // EXTRAIRE LE PREMIER DOSSIER
            std::string dossier = chemin.substr(0, position);

            ++dossiers[dossier];
        }
    }

    // AFFICHER LES DOSSIERS DANS L'ORDRE ALPHABETIQUE
    for (const auto& dossier : dossiers)
    {
        std::cout << dossier.first << " "
                  << dossier.second << '\n';
    }

    // RECHERCHER LE DOSSIER LE PLUS GROS
    std::string deborde = "AUCUN";
    int maximum = 0;
    int nombreMaximum = 0;

    for (const auto& dossier : dossiers)
    {
        if (dossier.second > maximum)
        {
            maximum = dossier.second;
            deborde = dossier.first;
            nombreMaximum = 1;
        }
        else if (dossier.second == maximum)
        {
            ++nombreMaximum;
        }
    }

    // VERIFIER LES CONDITIONS DE DEBORDEMENT
    bool aDeborde = false;

    if (dossiers.size() >= 2 && maximum >= 6 && nombreMaximum == 1)
    {
        aDeborde = true;

        for (const auto& dossier : dossiers)
        {
            if (dossier.first != deborde)
            {
                if (dossier.second > maximum / 3)
                {
                    aDeborde = false;
                    break;
                }
            }
        }
    }

    if (!aDeborde)
        deborde = "AUCUN";

    // AFFICHER LE BILAN
    std::cout << "RACINE " << racine << '\n';
    std::cout << "DOSSIERS " << dossiers.size() << '\n';
    std::cout << "FICHIERS " << fichiers << '\n';
    std::cout << "DEBORDE " << deborde << '\n';

    return 0;
}