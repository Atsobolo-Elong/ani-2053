#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

struct Calcul {
    std::string nom;
    int occurrences = 0;
};

int main() {
    std::set<std::string> offres;
    std::vector<Calcul> calculs;
    std::map<std::string, int> indices;

    int appels = 0;

    std::string premier;
    int maximum = 0;

    std::string premier_manque;
    int manques = 0;
    int doublons = 0;

    std::string premier_mot;

    while (std::cin >> premier_mot) {
        if (premier_mot == "OFFRE") {
            std::string nom;
            std::cin >> nom;

            offres.insert(nom);
        } else {
            std::string action;
            std::string nom;

            std::cin >> action >> nom;

            if (action == "APPELLE") {
                ++appels;
            } else if (action == "CALCULE") {
                auto it = indices.find(nom);

                if (it == indices.end()) {
                    int index = static_cast<int>(calculs.size());

                    indices[nom] = index;

                    Calcul nouveau;
                    nouveau.nom = nom;
                    nouveau.occurrences = 1;

                    calculs.push_back(nouveau);
                } else {
                    ++calculs[it->second].occurrences;
                }
            }
        }
    }

    for (const Calcul& calcul : calculs) {
        if (offres.find(calcul.nom) != offres.end()) {
            std::cout << calcul.nom << " DOUBLON "
                      << calcul.occurrences << '\n';

            ++doublons;
        } else {
            std::cout << calcul.nom << " MANQUE "
                      << calcul.occurrences << '\n';

            ++manques;

            if (calcul.occurrences > maximum) {
                maximum = calcul.occurrences;
                premier_manque = calcul.nom;
            }
        }
    }

    std::cout << "APPELS " << appels << '\n';
    std::cout << "MANQUES " << manques << '\n';
    std::cout << "DOUBLONS " << doublons << '\n';

    if (manques == 0) {
        std::cout << "PREMIER_MANQUE AUCUN\n";
    } else {
        std::cout << "PREMIER_MANQUE " << premier_manque << '\n';
    }

    return 0;
}