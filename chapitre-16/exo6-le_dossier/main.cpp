#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>

using namespace std;

struct Fichier {
    string chemin;
    int lignes;
};

bool commencePar(const string& texte, const string& prefixe) {
    return texte.size() >= prefixe.size() &&
           texte.compare(0, prefixe.size(), prefixe) == 0;
}

bool estALaRacine(const string& chemin) {
    return chemin.find('/') == string::npos;
}

bool estSource(const string& chemin) {
    if (commencePar(chemin, "src/")) {
        return true;
    }

    size_t position = 0;

    while (position < chemin.size()) {
        size_t fin = chemin.find('/', position);

        if (fin == string::npos) {
            break;
        }

        string dossier = chemin.substr(position, fin - position);

        if (dossier == "src") {
            return true;
        }

        position = fin + 1;
    }

    size_t point = chemin.rfind('.');

    if (point == string::npos) {
        return false;
    }

    string extension = chemin.substr(point);

    return extension == ".cpp" ||
           extension == ".h" ||
           extension == ".hpp" ||
           extension == ".inl";
}

int main() {
    int n;
    cin >> n;

    vector<Fichier> fichiers(n);
    unordered_set<string> chemins;

    // LECTURE DES FICHIERS
    for (int i = 0; i < n; i++) {
        cin >> fichiers[i].chemin >> fichiers[i].lignes;
        chemins.insert(fichiers[i].chemin);
    }

    int m;
    cin >> m;

    vector<string> besoinsManquants;

    // VERIFICATION DES BESOINS
    for (int i = 0; i < m; i++) {
        string chemin;
        cin >> chemin;

        if (chemins.find(chemin) == chemins.end()) {
            besoinsManquants.push_back(chemin);
        }
    }

    // RECHERCHE DU PROGRAMME
    string programme;
    bool programmeTrouve = false;
    bool programmeOK = false;

    for (const Fichier& fichier : fichiers) {
        const string& chemin = fichier.chemin;

        if (estALaRacine(chemin) &&
            chemin.size() >= 4 &&
            chemin.substr(chemin.size() - 4) == ".exe") {

            programme = chemin;
            programmeTrouve = true;

            bool douteux =
                chemin == "a.exe" ||
                chemin.find("debug") != string::npos ||
                chemin.find("DEBUG") != string::npos ||
                chemin.find("Debug") != string::npos;

            programmeOK = !douteux;
            break;
        }
    }

    if (!programmeTrouve) {
        cout << "PROGRAMME MANQUE\n";
    }
    else if (programmeOK) {
        cout << "PROGRAMME OK " << programme << '\n';
    }
    else {
        cout << "PROGRAMME DOUTEUX " << programme << '\n';
    }

    // AFFICHAGE DES BESOINS
    if (besoinsManquants.empty()) {
        cout << "BESOINS OK\n";
    }
    else {
        cout << "BESOINS MANQUE";

        for (const string& chemin : besoinsManquants) {
            cout << " " << chemin;
        }

        cout << '\n';
    }

    // RECHERCHE DES QUATRE ELEMENTS OBLIGATOIRES
    bool exemple = false;
    bool modeEmploi = false;
    bool manques = false;
    bool contact = false;

    for (const Fichier& fichier : fichiers) {
        const string& chemin = fichier.chemin;

        if (commencePar(chemin, "exemples/") &&
            chemin.size() > 9) {
            exemple = true;
        }

        if (chemin == "LISEZMOI.txt") {
            modeEmploi = fichier.lignes > 0 &&
                         fichier.lignes <= 11;
        }

        if (chemin == "MANQUES.txt") {
            manques = fichier.lignes > 0;
        }

        if (chemin == "CONTACT.txt") {
            contact = fichier.lignes > 0;
        }
    }

    cout << "EXEMPLE "
         << (exemple ? "OK" : "MANQUE") << '\n';

    if (modeEmploi) {
        cout << "MODE_D_EMPLOI OK\n";
    }
    else {
        bool tropLong = false;

        for (const Fichier& fichier : fichiers) {
            if (fichier.chemin == "LISEZMOI.txt" &&
                fichier.lignes > 11) {
                tropLong = true;
                break;
            }
        }

        cout << "MODE_D_EMPLOI "
             << (tropLong ? "TROP_LONG" : "MANQUE") << '\n';
    }

    cout << "MANQUES "
         << (manques ? "OK" : "MANQUE") << '\n';

    cout << "CONTACT "
         << (contact ? "OK" : "MANQUE") << '\n';

    // RECHERCHE DES SOURCES
    vector<string> sources;

    for (const Fichier& fichier : fichiers) {
        if (estSource(fichier.chemin)) {
            sources.push_back(fichier.chemin);
        }
    }

    cout << "SOURCES " << sources.size() << '\n';

    cout << "A_RETIRER";

    if (sources.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& source : sources) {
            cout << " " << source;
        }
    }

    cout << '\n';

    // VERDICT FINAL
    bool livrable =
        programmeOK &&
        besoinsManquants.empty() &&
        exemple &&
        modeEmploi &&
        manques &&
        contact &&
        sources.empty();

    cout << "VERDICT "
         << (livrable ? "LIVRABLE" : "A_REPRENDRE")
         << '\n';

    return 0;
}