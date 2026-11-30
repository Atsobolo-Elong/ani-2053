#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

// STRUCTURE POUR STOCKER LES RESULTATS D'UNE MODIFICATION
struct Modification
{
    string nom;
    int lignes = 0;
    int contacts = 0;
    int touchees = 0;
};

// FONCTION POUR AFFICHER LES RESULTATS D'UNE MODIFICATION
void afficherModification(const Modification& modification)
{
    int risque = modification.contacts + modification.touchees;

    cout << modification.nom
         << " LIGNES " << modification.lignes
         << " CONTACTS " << modification.contacts
         << " TOUCHEES " << modification.touchees
         << " RISQUE " << risque;

    if (modification.touchees == 0)
    {
        cout << " VERDICT AJOUT\n";
    }
    else
    {
        cout << " VERDICT MODIFICATION\n";
    }
}

int main()
{
    string ligne;

    // LISTE DES MODIFICATIONS
    vector<Modification> modifications;

    // ETAT DE LA MODIFICATION ACTUELLE
    Modification actuelle;

    bool modificationEnCours = false;
    bool fichierExistant = false;
    bool dansBloc = false;

    // LECTURE DE L'ENTREE LIGNE PAR LIGNE
    while (getline(cin, ligne))
    {
        // IGNORER LES LIGNES VIDES
        if (ligne.empty())
        {
            continue;
        }

        // EXTRACTION DU PREMIER MOT DE LA LIGNE
        string symbole;
        istringstream flux(ligne);
        flux >> symbole;

        // DEBUT D'UNE NOUVELLE MODIFICATION
        if (symbole == "PATCH")
        {
            // ENREGISTRER LA MODIFICATION PRECEDENTE
            if (modificationEnCours)
            {
                modifications.push_back(actuelle);
            }

            // INITIALISER LA NOUVELLE MODIFICATION
            flux >> actuelle.nom;

            actuelle.lignes = 0;
            actuelle.contacts = 0;
            actuelle.touchees = 0;

            modificationEnCours = true;
            fichierExistant = false;
            dansBloc = false;
        }

        // DEBUT D'UN NOUVEAU FICHIER
        else if (symbole == "FICHIER")
        {
            string nomFichier;
            string typeFichier;

            flux >> nomFichier >> typeFichier;

            // VERIFIER SI LE FICHIER EXISTAIT DEJA
            fichierExistant = (typeFichier == "EXISTANT");

            // UN NOUVEAU FICHIER COMMENCE UN NOUVEAU BLOC
            dansBloc = false;
        }

        // ANALYSE DES LIGNES DU FICHIER
        else if (symbole == "+" || symbole == "-" || symbole == "=")
        {
            // UNE LIGNE CONSERVEE TERMINE LE BLOC ACTUEL
            if (symbole == "=")
            {
                dansBloc = false;
            }

            // UNE LIGNE AJOUTEE OU SUPPRIMEE
            else
            {
                actuelle.lignes++;

                // LES CONTACTS CONCERNENT UNIQUEMENT LES FICHIERS EXISTANTS
                if (fichierExistant)
                {
                    // OUVRIR UN NOUVEAU CONTACT SI NECESSAIRE
                    if (!dansBloc)
                    {
                        actuelle.contacts++;
                        dansBloc = true;
                    }

                    // COMPTER LES LIGNES EXISTANTES SUPPRIMEES
                    if (symbole == "-")
                    {
                        actuelle.touchees++;
                    }
                }
            }
        }
    }

    // ENREGISTRER LA DERNIERE MODIFICATION
    if (modificationEnCours)
    {
        modifications.push_back(actuelle);
    }

    // VERIFIER SI AUCUNE MODIFICATION N'A ETE FOURNIE
    if (modifications.empty())
    {
        cout << "AUCUN\n";
        return 0;
    }

    // RECHERCHER LA MODIFICATION LA PLUS SURE ET LA PLUS COURTE
    int indicePlusSur = 0;
    int indicePlusCourt = 0;

    for (int i = 0; i < (int)modifications.size(); i++)
    {
        int risqueActuel = modifications[i].contacts
                         + modifications[i].touchees;

        int meilleurRisque = modifications[indicePlusSur].contacts
                           + modifications[indicePlusSur].touchees;

        // RECHERCHER LE PLUS PETIT RISQUE
        if (risqueActuel < meilleurRisque)
        {
            indicePlusSur = i;
        }

        // RECHERCHER LE PLUS PETIT NOMBRE DE LIGNES
        if (modifications[i].lignes < modifications[indicePlusCourt].lignes)
        {
            indicePlusCourt = i;
        }
    }

    // AFFICHER LES RESULTATS DE CHAQUE MODIFICATION
    for (int i = 0; i < (int)modifications.size(); i++)
    {
        afficherModification(modifications[i]);
    }

    // AFFICHER LA MODIFICATION LA PLUS SURE
    cout << "LE_PLUS_SUR "
         << modifications[indicePlusSur].nom << "\n";

    // AFFICHER LA MODIFICATION LA PLUS COURTE
    cout << "LE_PLUS_COURT "
         << modifications[indicePlusCourt].nom << "\n";

    return 0;
}