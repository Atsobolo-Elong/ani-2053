#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

// STRUCTURE QUI CONTIENT LES FAUTES D'UN COMPOSANT
struct Fautes
{
    bool sansSalete = false;
    bool depuisModif = false;
    bool savedGardeTemps = false;
    bool savedGardeSalete = false;
    bool strict = false;
    bool zeroIgnore = false;
    bool negatifCompte = false;
    bool secoursEstDoc = false;
    bool secoursFixe = false;
    bool sansNomVide = false;
};

// STRUCTURE QUI REPRESENTE LE COMPOSANT
struct Composant
{
    int intervalle;
    int tempsEcoule = 0;
    bool change = false;

    Fautes fautes;
};

// SIGNALE UNE MODIFICATION
void Touch(Composant &c)
{
    c.change = true;

    if (c.fautes.depuisModif)
    {
        c.tempsEcoule = 0;
    }
}

// SIGNALE UNE SAUVEGARDE REUSSIE
void Saved(Composant &c)
{
    if (!c.fautes.savedGardeSalete)
    {
        c.change = false;
    }

    if (!c.fautes.savedGardeTemps)
    {
        c.tempsEcoule = 0;
    }
}

// VERIFIE SI UNE SAUVEGARDE DOIT ETRE EFFECTUEE
bool Tick(Composant &c, int d)
{
    // CETTE FAUTE IGNORE COMPLETEMENT LES TEMPS NULS OU NEGATIFS
    if (c.fautes.zeroIgnore && d <= 0)
    {
        return false;
    }

    // AJOUT DU TEMPS
    if (d > 0)
    {
        c.tempsEcoule += d;
    }
    else if (c.fautes.negatifCompte)
    {
        c.tempsEcoule += d;
    }

    // VERIFICATION DU DRAPEAU DE MODIFICATION
    if (!c.fautes.sansSalete && !c.change)
    {
        return false;
    }

    // VERIFICATION DE L'INTERVALLE
    if (c.fautes.strict)
    {
        return c.tempsEcoule > c.intervalle;
    }

    return c.tempsEcoule >= c.intervalle;
}

// DONNE LE NOM DU FICHIER DE SECOURS
string Secours(string doc, Fautes f)
{
    if (f.secoursFixe)
    {
        return "secours.nkref.auto";
    }

    if (f.secoursEstDoc)
    {
        return doc;
    }

    if (f.sansNomVide && doc.empty())
    {
        return "";
    }

    if (doc.empty())
    {
        return "planche-sans-nom.nkref.auto";
    }

    return doc + ".auto";
}

// VERIFIE SI UNE FAUTE EST PRESENTE
bool aUneFaute(Fautes f)
{
    return f.sansSalete ||
           f.depuisModif ||
           f.savedGardeTemps ||
           f.savedGardeSalete ||
           f.strict ||
           f.zeroIgnore ||
           f.negatifCompte ||
           f.secoursEstDoc ||
           f.secoursFixe ||
           f.sansNomVide;
}

// EXECUTE LES NEUF TESTS SUR UN COMPOSANT
vector<int> executerTests(Fautes f)
{
    vector<int> echecs;

    // TEST 1 : SANS MODIFICATION, AUCUNE SAUVEGARDE
    {
        Composant c;
        c.intervalle = 60;
        c.fautes = f;

        bool resultat = false;

        for (int i = 0; i < 3600; i++)
        {
            if (Tick(c, 1))
            {
                resultat = true;
            }
        }

        if (resultat)
        {
            echecs.push_back(1);
        }
    }

    // TESTS 2 ET 3 : MEME COMPOSANT
    {
        Composant c;
        c.intervalle = 60;
        c.fautes = f;

        Touch(c);

        bool resultat = false;

        // TEST 2 : 59 SECONDES NE DOIVENT PAS SUFFIRE
        for (int i = 0; i < 59; i++)
        {
            if (Tick(c, 1))
            {
                resultat = true;
            }
        }

        if (resultat)
        {
            echecs.push_back(2);
        }

        // TEST 3 : LA 60E SECONDE DOIT DECLENCHER LA SAUVEGARDE
        bool suivant = Tick(c, 1);

        if (!suivant)
        {
            echecs.push_back(3);
        }
    }

    // TESTS 4 ET 5 : MEME COMPOSANT
    {
        Composant c;
        c.intervalle = 60;
        c.fautes = f;

        Touch(c);

        // PREMIERE PERIODE DE 60 SECONDES
        for (int i = 0; i < 60; i++)
        {
            Tick(c, 1);
        }

        // ON SIGNALE UNE SAUVEGARDE REUSSIE
        Saved(c);

        // TEST 4 : AUCUNE NOUVELLE MODIFICATION
        bool resultat = false;

        for (int i = 0; i < 120; i++)
        {
            if (Tick(c, 1))
            {
                resultat = true;
            }
        }

        if (resultat)
        {
            echecs.push_back(4);
        }

        // TEST 5 : UNE NOUVELLE MODIFICATION DOIT ETRE PRISE EN COMPTE
        Touch(c);

        bool suivant = Tick(c, 0);

        if (!suivant)
        {
            echecs.push_back(5);
        }
    }

    // TEST 6 : SAVED DOIT REMETTRE LE DRAPEAU A FAUX
    {
        Composant c;
        c.intervalle = 10;
        c.fautes = f;

        Touch(c);
        Saved(c);

        bool resultat = false;

        for (int i = 0; i < 100; i++)
        {
            if (Tick(c, 1))
            {
                resultat = true;
            }
        }

        if (resultat)
        {
            echecs.push_back(6);
        }
    }

    // TEST 7 : LE SECOURS NE DOIT PAS ETRE LE DOCUMENT
    {
        string doc = "D:/planches/personnages.nkref";
        string nom = Secours(doc, f);

        if (nom == doc)
        {
            echecs.push_back(7);
        }
    }

    // TEST 8 : LE SECOURS DOIT COMMENCER PAR LE CHEMIN DU DOCUMENT
    {
        string doc = "D:/planches/personnages.nkref";
        string nom = Secours(doc, f);

        if (nom.size() < doc.size() ||
            nom.compare(0, doc.size(), doc) != 0)
        {
            echecs.push_back(8);
        }
    }

    // TEST 9 : UN DOCUMENT SANS NOM DOIT AVOIR UN NOM DE SECOURS
    {
        string nom = Secours("", f);

        if (nom.empty())
        {
            echecs.push_back(9);
        }
    }

    return echecs;
}

int main()
{
    string ligne;

    int detectes = 0;
    int nonDetectes = 0;

    vector<string> angleMort;

    // LECTURE DES VARIANTES JUSQU'A LA FIN DE L'ENTREE
    while (getline(cin, ligne))
    {
        if (ligne.empty())
        {
            continue;
        }

        istringstream lecture(ligne);

        string nom;
        lecture >> nom;

        Fautes f;

        string faute;

        // LECTURE DES FAUTES DE LA VARIANTE
        while (lecture >> faute)
        {
            if (faute == "AUCUN")
            {
                break;
            }
            else if (faute == "SANS_SALETE")
            {
                f.sansSalete = true;
            }
            else if (faute == "DEPUIS_MODIF")
            {
                f.depuisModif = true;
            }
            else if (faute == "SAVED_GARDE_TEMPS")
            {
                f.savedGardeTemps = true;
            }
            else if (faute == "SAVED_GARDE_SALETE")
            {
                f.savedGardeSalete = true;
            }
            else if (faute == "STRICT")
            {
                f.strict = true;
            }
            else if (faute == "ZERO_IGNORE")
            {
                f.zeroIgnore = true;
            }
            else if (faute == "NEGATIF_COMPTE")
            {
                f.negatifCompte = true;
            }
            else if (faute == "SECOURS_EST_DOC")
            {
                f.secoursEstDoc = true;
            }
            else if (faute == "SECOURS_FIXE")
            {
                f.secoursFixe = true;
            }
            else if (faute == "SANS_NOM_VIDE")
            {
                f.sansNomVide = true;
            }
        }

        // VERIFICATION DES NEUF TESTS
        vector<int> resultats = executerTests(f);

        // VERIFICATION SI LA VARIANTE EST FAUTIVE
        bool fautive = aUneFaute(f);

        if (resultats.empty())
        {
            cout << nom << " PASSE\n";

            if (fautive)
            {
                nonDetectes++;
                angleMort.push_back(nom);
            }
        }
        else
        {
            cout << nom << " ECHOUE";

            for (int numero : resultats)
            {
                cout << " " << numero;
            }

            cout << "\n";

            if (fautive)
            {
                detectes++;
            }
        }
    }

    // AFFICHAGE DU NOMBRE DE VARIANTES DETECTEES
    cout << "DETECTES " << detectes << "\n";

    // AFFICHAGE DU NOMBRE DE VARIANTES NON DETECTEES
    cout << "NON_DETECTES " << nonDetectes << "\n";

    // AFFICHAGE DES VARIANTES QUI PASSENT TOUS LES TESTS
    cout << "ANGLE_MORT";

    if (angleMort.empty())
    {
        cout << " AUCUN";
    }
    else
    {
        for (string nom : angleMort)
        {
            cout << " " << nom;
        }
    }

    cout << "\n";

    return 0;
}