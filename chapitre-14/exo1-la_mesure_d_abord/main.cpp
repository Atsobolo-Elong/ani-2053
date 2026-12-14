#include <iostream>
#include <sstream>
#include <string>
#include <set>

int main()
{
    int n;
    std::cin >> n;

    int fichiers = 0;
    long long regles = 0;
    long long glue = 0;

    std::set<std::string> dossiers;

    for (int i = 0; i < n; ++i)
    {
        std::string chemin;
        std::string genre;
        long long lignes;

        std::cin >> chemin >> lignes >> genre;

        // IGNORER LES FICHIERS DE PROJET
        if (genre == "PROJET")
            continue;

        ++fichiers;

        // ADDITIONNER LES LIGNES SELON LE GENRE
        if (genre == "REGLES")
            regles += lignes;
        else if (genre == "GLUE")
            glue += lignes;

        // EXTRAIRE LE DOSSIER DU FICHIER
        std::size_t position = chemin.find_last_of('/');

        std::string dossier;

        if (position == std::string::npos)
            dossier = ".";
        else
            dossier = chemin.substr(0, position);

        dossiers.insert(dossier);
    }

    // CALCULER LE TOTAL DES LIGNES
    long long total = regles + glue;

    // CALCULER LE RAPPORT
    std::string rapport;

    if (regles == 0 && glue == 0)
    {
        rapport = "AUCUN";
    }
    else if (regles == 0)
    {
        rapport = "SANS_REGLES";
    }
    else if (glue == 0)
    {
        rapport = "SANS_GLUE";
    }
    else if (glue >= regles)
    {
        long long ratio = (glue + regles / 2) / regles;
        rapport = "1:" + std::to_string(ratio);
    }
    else
    {
        long long ratio = (regles + glue / 2) / glue;
        rapport = std::to_string(ratio) + ":1";
    }

    // DETERMINER LA METHODE DE LECTURE
    std::string lecture;

    if (fichiers == 0)
    {
        lecture = "AUCUNE";
    }
    else if (dossiers.size() >= 2)
    {
        lecture = "PAR_DOSSIERS";
    }
    else
    {
        lecture = "BOUT_EN_BOUT";
    }

    // AFFICHER LES SEPT RESULTATS
    std::cout << "FICHIERS " << fichiers << '\n';
    std::cout << "LIGNES " << total << '\n';
    std::cout << "REGLES " << regles << '\n';
    std::cout << "GLUE " << glue << '\n';
    std::cout << "RAPPORT " << rapport << '\n';
    std::cout << "DOSSIERS " << dossiers.size() << '\n';
    std::cout << "LECTURE " << lecture << '\n';

    return 0;
}