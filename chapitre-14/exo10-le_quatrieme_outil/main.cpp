#include <iostream>
#include <string>
#include <vector>

struct Entree {
    long long minute;
    std::string action;
};

int main() {
    std::vector<Entree> entrees;

    long long minute;
    std::string action;

    while (std::cin >> minute >> action) {
        entrees.push_back({minute, action});

        if (action == "FIN") {
            break;
        }
    }

    long long duree_mesure = 0;
    long long duree_carte = 0;
    long long duree_liste = 0;
    long long duree_proposition = 0;
    long long duree_source = 0;

    long long source_avant_carte = 0;

    long long premiere_carte = -1;

    long long premieres_apparitions[4] = {-1, -1, -1, -1};

    int livrables = 0;

    for (const Entree& entree : entrees) {
        if (entree.action == "CARTE" && premiere_carte == -1) {
            premiere_carte = entree.minute;
        }

        int indice = -1;

        if (entree.action == "MESURE") {
            indice = 0;
        } else if (entree.action == "CARTE") {
            indice = 1;
        } else if (entree.action == "LISTE") {
            indice = 2;
        } else if (entree.action == "PROPOSITION") {
            indice = 3;
        }

        if (indice != -1 && premieres_apparitions[indice] == -1) {
            premieres_apparitions[indice] = entree.minute;
            ++livrables;
        }
    }

    for (std::size_t i = 0; i + 1 < entrees.size(); ++i) {
        long long duree = entrees[i + 1].minute - entrees[i].minute;

        if (entrees[i].action == "MESURE") {
            duree_mesure += duree;
        } else if (entrees[i].action == "CARTE") {
            duree_carte += duree;
        } else if (entrees[i].action == "LISTE") {
            duree_liste += duree;
        } else if (entrees[i].action == "PROPOSITION") {
            duree_proposition += duree;
        } else if (entrees[i].action == "SOURCE") {
            duree_source += duree;

            if (premiere_carte == -1 ||
                entrees[i].minute < premiere_carte) {
                source_avant_carte += duree;
            }
        }
    }

    long long temps = 0;

    if (!entrees.empty()) {
        temps = entrees.back().minute - entrees.front().minute;
    }

    bool ordre_correct =
        premieres_apparitions[0] < premieres_apparitions[1] &&
        premieres_apparitions[1] < premieres_apparitions[2] &&
        premieres_apparitions[2] < premieres_apparitions[3];

    std::string verdict;

    if (livrables < 4) {
        verdict = "INCOMPLET";
    } else if (!ordre_correct) {
        verdict = "DESORDRE";
    } else if (source_avant_carte > 0) {
        verdict = "SOURCE_TROP_TOT";
    } else if (temps > 120) {
        verdict = "HORS_TEMPS";
    } else {
        verdict = "METHODE_TENUE";
    }

    std::cout << "MESURE " << duree_mesure << '\n';
    std::cout << "CARTE " << duree_carte << '\n';
    std::cout << "LISTE " << duree_liste << '\n';
    std::cout << "PROPOSITION " << duree_proposition << '\n';
    std::cout << "SOURCE " << duree_source << '\n';

    std::cout << "SOURCE_AVANT_CARTE "
              << source_avant_carte << '\n';

    std::cout << "LIVRABLES " << livrables << '\n';
    std::cout << "TEMPS " << temps << '\n';
    std::cout << "VERDICT " << verdict << '\n';

    return 0;
}