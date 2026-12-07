// affichage.cpp -- EXERCICE 5 : A COMPLETER (lire affichage.hpp, qui contient les specifications)
#include "affichage.hpp"

#include <algorithm>
#include <cctype>
#include <limits>

#include "devis.hpp"   // validerLigne (exercice 4) sera utile a lireDevis

bool lireEntier(const std::string& texte, std::int64_t& v)
{
    if (texte.empty()) return false;

    std::size_t position = 0;
    const bool negatif = texte[0] == '-';
    if (negatif) position = 1;
    if (position == texte.size()) return false;

    const std::uint64_t limite = negatif
        ? static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()) + 1
        : static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max());
    std::uint64_t valeur = 0;
    for (; position < texte.size(); ++position) {
        const char c = texte[position];
        if (c < '0' || c > '9') return false;
        const std::uint64_t chiffre = static_cast<std::uint64_t>(c - '0');
        if (valeur > (limite - chiffre) / 10) return false;
        valeur = valeur * 10 + chiffre;
    }

    std::int64_t resultat;
    if (negatif && valeur == limite) {
        resultat = std::numeric_limits<std::int64_t>::min();
    } else {
        resultat = static_cast<std::int64_t>(valeur);
        if (negatif) resultat = -resultat;
    }
    v = resultat;
    return true;
}

std::string formaterMontant(Montant m)
{
    const std::string chiffres = std::to_string(m);
    const std::size_t debutChiffres = chiffres[0] == '-' ? 1 : 0;
    std::string resultat;
    std::size_t nombreChiffres = 0;
    for (std::size_t i = chiffres.size(); i > debutChiffres; --i) {
        resultat.push_back(chiffres[i - 1]);
        ++nombreChiffres;
        if (nombreChiffres % 3 == 0 && i - 1 > debutChiffres) resultat.push_back(' ');
    }
    if (debutChiffres != 0) resultat.push_back('-');
    std::reverse(resultat.begin(), resultat.end());
    return resultat;
}

std::string aDroite(const std::string& s, std::size_t largeur)
{
    if (s.size() >= largeur) return s;
    return std::string(largeur - s.size(), ' ') + s;
}

std::string aGauche(const std::string& s, std::size_t largeur)
{
    if (s.size() >= largeur) return s;
    return s + std::string(largeur - s.size(), ' ');
}

std::string afficherTotaux(const Totaux& t, bool exonere)
{
    std::string resultat;
    resultat += aGauche("Total HT brut", 22) + aDroite(formaterMontant(t.htBrut), 12) + "\n";
    resultat += aGauche("Remise", 22) + aDroite(formaterMontant(-t.remise), 12) + "\n";
    resultat += aGauche("Net HT", 22) + aDroite(formaterMontant(t.htNet), 12) + "\n";
    resultat += aGauche(exonere ? "TVA (exonere)" : "TVA 19,25 %", 22)
              + aDroite(formaterMontant(t.tva), 12) + "\n";
    resultat += aGauche("Total TTC", 22) + aDroite(formaterMontant(t.ttc), 12) + "\n";
    return resultat;
}

bool lireDevis(std::istream& in, Devis& d, std::vector<std::string>& erreurs)
{
    d = Devis();
    erreurs.clear();

    std::string texte;
    std::size_t numeroLigne = 0;
    bool clientDefini = false;
    while (std::getline(in, texte)) {
        ++numeroLigne;
        if (!texte.empty() && texte.back() == '\r') texte.pop_back();

        const std::size_t premier = texte.find_first_not_of(" \t");
        if (premier == std::string::npos || texte[premier] == '#') continue;

        const std::vector<std::string> champs = decouper(texte, ';');
        const std::string& motCle = champs[0];
        const auto ajouterErreur = [&erreurs, numeroLigne](const std::string& motif) {
            erreurs.push_back("ligne " + std::to_string(numeroLigne) + " : " + motif);
        };
        const auto verifierNombreChamps = [&champs, &ajouterErreur](std::size_t attendu) {
            if (champs.size() == attendu) return true;
            ajouterErreur("nombre de champs incorrect (attendu " + std::to_string(attendu) + ")");
            return false;
        };
        const auto lireChampEntier = [&champs, &ajouterErreur](std::size_t index, std::int64_t& valeur) {
            if (lireEntier(champs[index], valeur)) return true;
            ajouterErreur("entier invalide : '" + champs[index] + "'");
            return false;
        };

        if (motCle == "CLIENT") {
            const std::size_t separateur = texte.find(';');
            const std::string nom = separateur == std::string::npos
                ? "" : texte.substr(separateur + 1);
            const bool nomVide = std::all_of(nom.begin(), nom.end(),
                [](unsigned char c) { return std::isspace(c) != 0; });
            if (nomVide) {
                ajouterErreur("nom de client vide");
                continue;
            }
            if (clientDefini) {
                ajouterErreur("client deja defini");
                continue;
            }
            d.client = nom;
            clientDefini = true;
        } else if (motCle == "SECTION") {
            const std::size_t separateur = texte.find(';');
            const std::string titre = separateur == std::string::npos
                ? "" : texte.substr(separateur + 1);
            const bool titreVide = std::all_of(titre.begin(), titre.end(),
                [](unsigned char c) { return std::isspace(c) != 0; });
            if (titreVide) {
                ajouterErreur("titre de section vide");
                continue;
            }
            Section section;
            section.titre = titre;
            d.sections.push_back(section);
        } else if (motCle == "FOURNITURE" || motCle == "MAINOEUVRE") {
            if (!verifierNombreChamps(5)) continue;
            if (d.sections.empty()) {
                ajouterErreur("ligne hors section");
                continue;
            }

            Ligne ligne;
            ligne.genre = motCle == "FOURNITURE" ? Genre::Fourniture : Genre::MainOeuvre;
            ligne.designation = champs[1];
            std::size_t premierEntier = 3;
            if (ligne.genre == Genre::Fourniture) {
                ligne.unite = champs[2];
            } else {
                ligne.unite = "j";
                premierEntier = 2;
            }

            std::int64_t quantite = 0;
            std::int64_t personnes = 1;
            std::int64_t prixUnitaire = 0;
            if (!lireChampEntier(premierEntier, quantite)) continue;
            if (ligne.genre == Genre::MainOeuvre &&
                !lireChampEntier(premierEntier + 1, personnes)) continue;
            if (!lireChampEntier(4, prixUnitaire)) continue;
            ligne.quantite = quantite;
            ligne.personnes = personnes;
            ligne.prixUnitaire = prixUnitaire;

            std::string motif;
            if (!validerLigne(ligne, motif)) {
                ajouterErreur(motif);
                continue;
            }
            d.sections.back().lignes.push_back(ligne);
        } else if (motCle == "REMISE") {
            if (!verifierNombreChamps(2)) continue;
            std::int64_t remise = 0;
            if (!lireChampEntier(1, remise)) continue;
            if (remise < 0 || remise > TAUX_MAX_CENTIEMES) {
                ajouterErreur("remise invalide");
                continue;
            }
            d.remiseCentiemes = remise;
        } else if (motCle == "TVA") {
            if (!verifierNombreChamps(2)) continue;
            if (champs[1] != "OUI" && champs[1] != "NON") {
                ajouterErreur("valeur TVA invalide (OUI ou NON)");
                continue;
            }
            d.exonere = champs[1] == "NON";
        } else {
            ajouterErreur("mot-cle inconnu : " + motCle);
        }
    }

    if (!clientDefini) erreurs.push_back("client manquant");
    return erreurs.empty();
}
