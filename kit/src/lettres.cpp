// lettres.cpp -- EXERCICE 3 : A COMPLETER (lire lettres.hpp, qui contient les specifications)
#include "lettres.hpp"

#include <string>

namespace {

// Tables fournies (inutile de les retaper).
const char* const UNITES[20] = {"zero", "un", "deux", "trois", "quatre", "cinq", "six", "sept",
                                "huit", "neuf", "dix", "onze", "douze", "treize", "quatorze",
                                "quinze", "seize", "dix-sept", "dix-huit", "dix-neuf"};
const char* const DIZAINES[7] = {"", "", "vingt", "trente", "quarante", "cinquante", "soixante"};

std::string sousCent(int n, bool final)
{
    if (n < 20) return UNITES[n];
    if (n < 70) {
        const int dizaine = n / 10;
        const int unite = n % 10;
        std::string resultat = DIZAINES[dizaine];
        if (unite == 1) return resultat + " et un";
        if (unite != 0) resultat += "-" + std::string(UNITES[unite]);
        return resultat;
    }
    if (n < 80) {
        if (n == 71) return "soixante et onze";
        if (n == 70) return "soixante-dix";
        return "soixante-" + sousCent(n - 60, true);
    }
    if (n == 80) return final ? "quatre-vingts" : "quatre-vingt";
    return "quatre-vingt-" + sousCent(n - 80, true);
}

std::string sousMille(int n, bool final)
{
    if (n < 100) return sousCent(n, final);

    const int centaines = n / 100;
    const int reste = n % 100;
    std::string resultat = centaines == 1
        ? "cent"
        : std::string(UNITES[centaines]) + " cent";
    if (reste == 0) {
        if (centaines > 1 && final) resultat += 's';
        return resultat;
    }
    return resultat + " " + sousCent(reste, final);
}

std::string sousMillion(int n)
{
    if (n < 1000) return sousMille(n, true);

    const int milliers = n / 1000;
    const int reste = n % 1000;
    std::string resultat = milliers == 1
        ? "mille"
        : sousMille(milliers, false) + " mille";
    if (reste != 0) resultat += " " + sousMille(reste, true);
    return resultat;
}

}  // namespace

std::string enLettres(std::int64_t n)
{
    if (n < 0 || n > 999999999) return "";
    if (n < 1000000) return sousMillion(static_cast<int>(n));

    const int millions = static_cast<int>(n / 1000000);
    const int reste = static_cast<int>(n % 1000000);
    std::string resultat = sousMille(millions, true) + " million";
    if (millions > 1) resultat += 's';
    if (reste != 0) resultat += " " + sousMillion(reste);
    return resultat;
}

std::string montantEnLettres(Montant n)
{
    if (n < 0 || n > 999999999) return "";
    std::string resultat = enLettres(n);
    if (n == 0 || n == 1) return resultat + " franc CFA";
    if (n >= 1000000 && n % 1000000 == 0) return resultat + " de francs CFA";
    return resultat + " francs CFA";
}
