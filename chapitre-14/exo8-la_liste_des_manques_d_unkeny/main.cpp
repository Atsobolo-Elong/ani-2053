#include <iostream>
#include <string>
#include <vector>

int main() {
    int n;
    std::cin >> n;

    std::vector<std::string> maintenant;
    std::vector<std::string> decouper;
    std::vector<std::string> en_passant;
    std::vector<std::string> jamais;

    int offerts = 0;
    int manques = 0;
    int dettes = 0;
    int ecartes = 0;

    for (int i = 0; i < n; ++i) {
        std::string type;
        std::cin >> type;

        if (type == "QUESTION") {
            std::string nom;
            std::string reponse;
            std::string valeur;
            std::string cout;

            std::cin >> nom >> reponse >> valeur >> cout;

            if (reponse == "OUI") {
                ++offerts;
            } else {
                ++manques;

                if (valeur == "FORTE" && cout == "FAIBLE") {
                    maintenant.push_back(nom);
                } else if (valeur == "FORTE" && cout == "ELEVE") {
                    decouper.push_back(nom);
                } else if (valeur == "FAIBLE" && cout == "FAIBLE") {
                    en_passant.push_back(nom);
                } else {
                    jamais.push_back(nom);
                }
            }
        } else {
            std::string nom;
            std::cin >> nom;

            if (type == "DETTE") {
                ++dettes;
            } else {
                ++ecartes;
            }
        }
    }

    for (const std::string& nom : maintenant) {
        std::cout << nom << " MAINTENANT\n";
    }

    for (const std::string& nom : decouper) {
        std::cout << nom << " DECOUPER\n";
    }

    for (const std::string& nom : en_passant) {
        std::cout << nom << " EN_PASSANT\n";
    }

    for (const std::string& nom : jamais) {
        std::cout << nom << " JAMAIS\n";
    }

    std::cout << "OFFERTS " << offerts << '\n';
    std::cout << "MANQUES " << manques << '\n';
    std::cout << "DETTES " << dettes << '\n';
    std::cout << "ECARTES " << ecartes << '\n';

    std::string liste;

    if (manques == 0) {
        liste = "VIDE";
    } else if (manques >= 3 && jamais.empty()) {
        liste = "SANS_REFUS";
    } else {
        liste = "DECIDEE";
    }

    std::cout << "LISTE " << liste << '\n';

    return 0;
}