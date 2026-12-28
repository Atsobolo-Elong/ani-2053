#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>

using namespace std;

struct Prise {
    string type;
};

struct Noeud {
    string nom;
    unordered_map<string, Prise> entrees;
    unordered_map<string, Prise> sorties;
};

struct Lien {
    int source;
    string sortie;
    int destination;
    string entree;
    bool fautif;
};

struct Demande {
    string a;
    string sortie;
    string b;
    string entree;
    string resultat;
};

bool existeChemin(
    int depart,
    int arrivee,
    const vector<Noeud>& noeuds,
    const unordered_map<string, int>& indices,
    const unordered_map<string, Lien>& liens
) {
    vector<bool> visite(noeuds.size(), false);
    vector<int> pile;

    pile.push_back(depart);

    while (!pile.empty()) {
        int actuel = pile.back();
        pile.pop_back();

        if (actuel == arrivee) {
            return true;
        }

        if (visite[actuel]) {
            continue;
        }

        visite[actuel] = true;

        for (const auto& element : liens) {
            const Lien& lien = element.second;

            if (lien.source == actuel &&
                !visite[lien.destination]) {
                pile.push_back(lien.destination);
            }
        }
    }

    return false;
}

int main() {
    string politique;
    cin >> politique;

    vector<Noeud> noeuds;
    unordered_map<string, int> indices;

    unordered_set<string> conversions;

    unordered_map<string, Lien> liens;

    vector<Demande> demandes;

    string commande;

    // LECTURE DES DECLARATIONS ET DES LIAISONS
    while (cin >> commande) {
        if (commande == "NOEUD") {
            string nom;
            cin >> nom;

            int indice = static_cast<int>(noeuds.size());

            indices[nom] = indice;

            Noeud nouveau;
            nouveau.nom = nom;

            noeuds.push_back(nouveau);
        }
        else if (commande == "ENTREE") {
            string nom, prise, type;
            cin >> nom >> prise >> type;

            auto it = indices.find(nom);

            if (it != indices.end()) {
                noeuds[it->second].entrees[prise] = {type};
            }
        }
        else if (commande == "SORTIE") {
            string nom, prise, type;
            cin >> nom >> prise >> type;

            auto it = indices.find(nom);

            if (it != indices.end()) {
                noeuds[it->second].sorties[prise] = {type};
            }
        }
        else if (commande == "CONVERSION") {
            string de, vers;
            cin >> de >> vers;

            conversions.insert(de + "|" + vers);
        }
        else if (commande == "LIER") {
            Demande demande;

            cin >> demande.a
                >> demande.sortie
                >> demande.b
                >> demande.entree;

            demandes.push_back(demande);
        }
    }

    // TRAITEMENT DES DEMANDES
    int fautifs = 0;
    int signales = 0;

    for (Demande& demande : demandes) {
        string resultat;
        bool remplacement = false;

        auto itA = indices.find(demande.a);
        auto itB = indices.find(demande.b);

        if (itA == indices.end() || itB == indices.end()) {
            resultat = "REFUSE NOEUD_INCONNU";
        }
        else if (itA->second == itB->second) {
            resultat = "REFUSE MEME_NOEUD";
        }
        else {
            Noeud& a = noeuds[itA->second];
            Noeud& b = noeuds[itB->second];

            auto sortie = a.sorties.find(demande.sortie);
            auto entree = b.entrees.find(demande.entree);

            bool mauvaiseSortie =
                a.entrees.find(demande.sortie) != a.entrees.end();

            bool mauvaiseEntree =
                b.sorties.find(demande.entree) != b.sorties.end();

            if (mauvaiseSortie || mauvaiseEntree) {
                resultat = "REFUSE SENS";
            }
            else if (sortie == a.sorties.end() ||
                     entree == b.entrees.end()) {
                resultat = "REFUSE PRISE_INCONNUE";
            }
            else {
                string typeSortie = sortie->second.type;
                string typeEntree = entree->second.type;

                bool compatible =
                    typeSortie == typeEntree ||
                    conversions.find(
                        typeSortie + "|" + typeEntree
                    ) != conversions.end();

                bool fauteType = !compatible;

                if (fauteType && politique == "EMPECHER") {
                    resultat = "REFUSE TYPE";
                }
                else if (existeChemin(
                    itB->second,
                    itA->second,
                    noeuds,
                    indices,
                    liens
                )) {
                    resultat = "REFUSE BOUCLE";
                }
                else {
                    string cle = demande.b + "|" + demande.entree;

                    auto ancienLien = liens.find(cle);

                    if (ancienLien != liens.end()) {
                        liens.erase(ancienLien);
                        remplacement = true;
                    }

                    Lien nouveauLien;

                    nouveauLien.source = itA->second;
                    nouveauLien.sortie = demande.sortie;
                    nouveauLien.destination = itB->second;
                    nouveauLien.entree = demande.entree;
                    nouveauLien.fautif = fauteType;

                    liens[cle] = nouveauLien;

                    if (fauteType) {
                        fautifs++;

                        if (politique == "SIGNALER") {
                            signales++;
                            resultat = "ROUGE";
                        }
                        else {
                            resultat = "ACCEPTE";
                        }
                    }
                    else {
                        resultat = "ACCEPTE";
                    }

                    if (remplacement) {
                        resultat += " REMPLACE";
                    }
                }
            }
        }

        demande.resultat = resultat;
    }

    // AFFICHAGE DES RESULTATS DES LIAISONS
    for (const Demande& demande : demandes) {
        cout << "LIER "
             << demande.a << " "
             << demande.sortie << " "
             << demande.b << " "
             << demande.entree << " "
             << demande.resultat << '\n';
    }

    // RECALCUL DES FAUTES RESTANTES
    fautifs = 0;
    signales = 0;

    for (const auto& element : liens) {
        if (element.second.fautif) {
            fautifs++;

            if (politique == "SIGNALER") {
                signales++;
            }
        }
    }

    cout << "LIENS " << liens.size() << '\n';
    cout << "FAUTIFS " << fautifs << '\n';
    cout << "SIGNALES " << signales << '\n';

    // CALCUL DE L'ORDRE D'EVALUATION
    vector<bool> ecrits(noeuds.size(), false);
    vector<int> ordre;

    int nombreEcrits = 0;

    while (nombreEcrits < static_cast<int>(noeuds.size())) {
        bool progression = false;

        for (int i = 0; i < static_cast<int>(noeuds.size()); i++) {
            if (ecrits[i]) {
                continue;
            }

            bool pret = true;

            for (const auto& element : liens) {
                const Lien& lien = element.second;

                if (lien.destination == i &&
                    !ecrits[lien.source]) {
                    pret = false;
                    break;
                }
            }

            if (pret) {
                ecrits[i] = true;
                ordre.push_back(i);

                nombreEcrits++;
                progression = true;
            }
        }

        if (!progression) {
            break;
        }
    }

    // AFFICHAGE DE L'ORDRE
    cout << "ORDRE";

    if (ordre.empty()) {
        cout << " AUCUN";
    }
    else {
        for (int indice : ordre) {
            cout << " " << noeuds[indice].nom;
        }
    }

    cout << '\n';

    // RESULTAT DE L'EXECUTION
    cout << "EXECUTION ";

    if (fautifs > 0 || nombreEcrits < static_cast<int>(noeuds.size())) {
        cout << "ECHEC\n";
    }
    else {
        cout << "OK\n";
    }

    return 0;
}