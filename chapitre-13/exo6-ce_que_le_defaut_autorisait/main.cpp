#include <iostream>
#include <string>

using namespace std;

// APPLIQUER LA PROJECTION DE LA CAMERA
void projeter(long long x, long long y,
              long long cx, long long cy,
              long long zoom, long long largeur,
              long long hauteur,
              long long& px, long long& py)
{
    px = (x - cx) * zoom + largeur / 2;
    py = (y - cy) * zoom + hauteur / 2;
}

int main()
{
    string mot;

    long long largeur, hauteur;
    long long cx, cy, zoom;

    // LIRE LA TAILLE DE LA FENETRE
    cin >> mot >> largeur >> hauteur;

    // LIRE LES PARAMETRES DE LA CAMERA
    cin >> mot >> cx >> cy >> mot >> zoom;

    int n;
    cin >> n;

    int repares = 0;
    int casses = 0;
    int intacts = 0;

    // TRAITER CHAQUE OBJET
    for (int i = 0; i < n; i++)
    {
        string nom, genre;
        long long x, y;

        cin >> nom >> genre >> x >> y;

        long long avantX, avantY;
        long long apresX, apresY;
        long long vouluX, vouluY;

        long long projX, projY;

        // CALCULER LA PREMIERE PROJECTION
        projeter(x, y, cx, cy, zoom,
                 largeur, hauteur, projX, projY);

        if (genre == "MONDE")
        {
            // L OBJET DONNE DIRECTEMENT UNE POSITION MONDE
            avantX = x;
            avantY = y;

            apresX = projX;
            apresY = projY;

            vouluX = projX;
            vouluY = projY;
        }
        else if (genre == "MAIN")
        {
            // L APPELANT A DEJA FAIT LA PROJECTION
            avantX = projX;
            avantY = projY;

            // LE MOTEUR PROJETTE UNE DEUXIEME FOIS
            projeter(avantX, avantY, cx, cy, zoom,
                     largeur, hauteur, apresX, apresY);

            vouluX = projX;
            vouluY = projY;
        }
        else
        {
            // L OBJET DONNE UNE POSITION FIXE SUR L ECRAN
            avantX = x;
            avantY = y;

            apresX = projX;
            apresY = projY;

            vouluX = x;
            vouluY = y;
        }

        // VERIFIER SI L OBJET EST JUSTE AVANT
        bool justeAvant = (avantX == vouluX &&
                           avantY == vouluY);

        // VERIFIER SI L OBJET EST JUSTE APRES
        bool justeApres = (apresX == vouluX &&
                           apresY == vouluY);

        string statut;

        // DETERMINER LE STATUT DE L OBJET
        if (justeAvant && justeApres)
        {
            statut = "INTACT";
            intacts++;
        }
        else if (!justeAvant && justeApres)
        {
            statut = "REPARE";
            repares++;
        }
        else
        {
            statut = "CASSE";
            casses++;
        }

        // AFFICHER LES COORDONNEES ET LE STATUT
        cout << nom
             << " AVANT " << avantX << " " << avantY
             << " APRES " << apresX << " " << apresY
             << " " << statut << "\n";
    }

    // AFFICHER LES RESULTATS FINAUX
    cout << "REPARES " << repares << "\n";
    cout << "CASSES " << casses << "\n";
    cout << "INTACTS " << intacts << "\n";

    return 0;
}