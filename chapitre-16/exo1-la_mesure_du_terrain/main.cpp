#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

struct Fichier {
    string nom;
    string lieu;
    long long lignes;
    vector<int> inclusions;
    int indegree = 0;
};

long long mesurerTerrain(
    int depart,
    const vector<Fichier>& fichiers
) {
    vector<bool> visite(fichiers.size(), false);
    vector<int> pile;

    long long total = 0;

    pile.push_back(depart);

    while (!pile.empty()) {
        int actuel = pile.back();
        pile.pop_back();

        if (visite[actuel]) {
            continue;
        }

        visite[actuel] = true;
        total += fichiers[actuel].lignes;

        for (int voisin : fichiers[actuel].inclusions) {
            if (!visite[voisin]) {
                pile.push_back(voisin);
            }
        }
    }

    return total;
}

int main() {
    int n;
    cin >> n;

    vector<Fichier> fichiers(n);
    unordered_map<string, int> indices;

    vector<string> lieux;
    vector<long long> totalLieux;

    long long totalGeneral = 0;

    // LECTURE DES FICHIERS
    for (int i = 0; i < n; i++) {
        cin >> fichiers[i].nom
            >> fichiers[i].lieu
            >> fichiers[i].lignes;

        indices[fichiers[i].nom] = i;

        totalGeneral += fichiers[i].lignes;

        bool existe = false;

        for (const string& lieu : lieux) {
            if (lieu == fichiers[i].lieu) {
                existe = true;
                break;
            }
        }

        if (!existe) {
            lieux.push_back(fichiers[i].lieu);
            totalLieux.push_back(0);
        }

        for (int j = 0; j < (int)lieux.size(); j++) {
            if (lieux[j] == fichiers[i].lieu) {
                totalLieux[j] += fichiers[i].lignes;
                break;
            }
        }
    }

    // LECTURE DES INCLUSIONS
    int m;
    cin >> m;

    for (int i = 0; i < m; i++) {
        string a, b;
        cin >> a >> b;

        int indiceA = indices[a];
        int indiceB = indices[b];

        fichiers[indiceA].inclusions.push_back(indiceB);
        fichiers[indiceB].indegree++;
    }

    // RECHERCHE DES POINTS D'ENTREE
    vector<int> entrees;

    for (int i = 0; i < n; i++) {
        if (fichiers[i].indegree == 0) {
            entrees.push_back(i);
        }
    }

    long long totalEntrees = 0;
    long long meilleurAvec = -1;

    int meilleurEntree = -1;

    // MESURE DES POINTS D'ENTREE
    for (int indice : entrees) {
        long long seul = fichiers[indice].lignes;

        long long avec = mesurerTerrain(indice, fichiers);

        cout << fichiers[indice].nom
             << " SEUL " << seul
             << " AVEC " << avec << '\n';

        totalEntrees += seul;

        if (avec > meilleurAvec) {
            meilleurAvec = avec;
            meilleurEntree = indice;
        }
    }

    // AFFICHAGE DES LIEUX
    for (int i = 0; i < (int)lieux.size(); i++) {
        cout << "LIEU " << lieux[i]
             << " " << totalLieux[i] << '\n';
    }

    // CALCUL DES TOTAUX
    long long cachees = totalGeneral - totalEntrees;

    cout << "TOTAL " << totalGeneral << '\n';
    cout << "ENTREES " << totalEntrees << '\n';
    cout << "CACHEES " << cachees << '\n';

    // RECHERCHE DU MEILLEUR POINT DE DEPART
    if (meilleurEntree == -1) {
        cout << "COMMENCER_PAR AUCUN\n";
    } else {
        cout << "COMMENCER_PAR "
             << fichiers[meilleurEntree].nom << '\n';
    }

    // CALCUL DE LA PART
    long long part = 0;

    if (meilleurEntree != -1 && totalGeneral != 0) {
        part = (meilleurAvec * 100) / totalGeneral;
    }

    cout << "PART " << part << '\n';

    return 0;
}