// numeros.cpp -- EXERCICE 2 : A COMPLETER (lire numeros.hpp, qui contient les specifications)
#include "numeros.hpp"

#include <iomanip>
#include <sstream>

namespace {

bool typeValide(const std::string& type)
{
    return type == "DEV" || type == "FAC" || type == "AV";
}

bool chiffres(const std::string& texte)
{
    if (texte.empty()) return false;
    for (char c : texte) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

int valeurNumerique(const std::string& texte)
{
    int valeur = 0;
    for (char c : texte) valeur = valeur * 10 + (c - '0');
    return valeur;
}

}  // namespace

std::string genererNumero(const std::string& type, int annee, int sequence)
{
    if (!typeValide(type) || annee < 2000 || annee > 2999 ||
        sequence < 1 || sequence > 999999) {
        return "";
    }

    std::ostringstream resultat;
    resultat << type << '-' << annee << '-' << std::setw(4) << std::setfill('0') << sequence;
    return resultat.str();
}

bool analyserNumero(const std::string& texte, std::string& type, int& annee, int& sequence,
                    std::string& erreur)
{
    const std::size_t premierTiret = texte.find('-');
    const std::size_t secondTiret = premierTiret == std::string::npos
        ? std::string::npos : texte.find('-', premierTiret + 1);
    if (premierTiret == std::string::npos || secondTiret == std::string::npos ||
        texte.find('-', secondTiret + 1) != std::string::npos) {
        erreur = "format invalide";
        return false;
    }

    const std::string nouveauType = texte.substr(0, premierTiret);
    const std::string texteAnnee = texte.substr(premierTiret + 1, secondTiret - premierTiret - 1);
    const std::string texteSequence = texte.substr(secondTiret + 1);

    if (!typeValide(nouveauType)) {
        erreur = "type inconnu";
        return false;
    }
    if (texteAnnee.size() != 4 || !chiffres(texteAnnee)) {
        erreur = "annee invalide";
        return false;
    }
    const int nouvelleAnnee = valeurNumerique(texteAnnee);
    if (nouvelleAnnee < 2000 || nouvelleAnnee > 2999) {
        erreur = "annee invalide";
        return false;
    }
    if (texteSequence.size() < 4 || texteSequence.size() > 9 || !chiffres(texteSequence)) {
        erreur = "sequence invalide";
        return false;
    }
    const int nouvelleSequence = valeurNumerique(texteSequence);
    if (nouvelleSequence == 0) {
        erreur = "sequence invalide";
        return false;
    }

    type = nouveauType;
    annee = nouvelleAnnee;
    sequence = nouvelleSequence;
    erreur.clear();
    return true;
}

bool sansTrou(const std::vector<std::string>& numeros, std::string& erreur)
{
    std::string typeAttendu;
    int anneeAttendue = 0;
    int sequenceAttendue = 1;

    for (std::size_t i = 0; i < numeros.size(); ++i) {
        std::string type;
        int annee = 0;
        int sequence = 0;
        std::string motif;
        if (!analyserNumero(numeros[i], type, annee, sequence, motif)) {
            erreur = "numero invalide : " + numeros[i] + " (" + motif + ")";
            return false;
        }
        if (i == 0) {
            typeAttendu = type;
            anneeAttendue = annee;
        } else if (type != typeAttendu || annee != anneeAttendue) {
            erreur = "type ou annee different : " + numeros[i];
            return false;
        }
        if (sequence > sequenceAttendue) {
            erreur = "trou avant : " + numeros[i];
            return false;
        }
        if (sequence < sequenceAttendue) {
            erreur = "doublon ou desordre : " + numeros[i];
            return false;
        }
        ++sequenceAttendue;
    }

    erreur.clear();
    return true;
}
