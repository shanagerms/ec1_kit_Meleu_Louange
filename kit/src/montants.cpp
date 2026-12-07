// montants.cpp -- EXERCICE 1 : A COMPLETER (lire montants.hpp, qui contient les specifications)
#include "montants.hpp"

#include <limits>   // std::numeric_limits<std::int64_t>::max() donne le plus grand int64_t

bool montantLigne(std::int64_t quantite, std::int64_t personnes, Montant prixUnitaire,
                  Montant& resultat, std::string& erreur)
{
    if (quantite <= 0) {
        erreur = "quantite invalide";
        return false;
    }
    if (personnes <= 0) {
        erreur = "nombre de personnes invalide";
        return false;
    }
    if (prixUnitaire <= 0) {
        erreur = "prix unitaire invalide";
        return false;
    }

    const std::int64_t maximum = std::numeric_limits<std::int64_t>::max();
    if (quantite > maximum / personnes) {
        erreur = "depassement de capacite";
        return false;
    }
    const std::int64_t quantiteTotale = quantite * personnes;
    if (quantiteTotale > maximum / prixUnitaire) {
        erreur = "depassement de capacite";
        return false;
    }

    resultat = quantiteTotale * prixUnitaire;
    erreur.clear();
    return true;
}

Montant appliquerTaux(Montant base, std::int64_t tauxCentiemes)
{
    const Montant milliers = base / 10000;
    const Montant reste = base % 10000;
    return milliers * tauxCentiemes + (reste * tauxCentiemes + 5000) / 10000;
}

Montant montantRemise(Montant htBrut, std::int64_t remiseCentiemes)
{
    return appliquerTaux(htBrut, remiseCentiemes);
}

Montant montantTVA(Montant htNet, bool exonere)
{
    return exonere ? 0 : appliquerTaux(htNet, TAUX_TVA_CENTIEMES);
}
