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
    if (n < 20) {
        return UNITES[n];
    }

    if (n < 70) {
        const int d = n / 10;
        const int u = n % 10;
        std::string res = DIZAINES[d];
        if (u == 1) {
            res += " et un";
        } else if (u > 0) {
            res += "-";
            res += UNITES[u];
        }
        return res;
    }

    if (n < 80) {
        const int r = n - 60;
        if (r == 0) {
            return "soixante";
        }
        if (r == 11) {
            return "soixante et onze";
        }
        return std::string("soixante-") + UNITES[r];
    }

    // 80..99
    const int r = n - 80;
    if (r == 0) {
        return final ? "quatre-vingts" : "quatre-vingt";
    }
    return std::string("quatre-vingt-") + UNITES[r];
}

std::string sousMille(int n, bool final)
{
    const int c = n / 100;
    const int reste = n % 100;
    std::string res;

    if (c > 0) {
        if (c > 1) {
            res += UNITES[c];
            res += " ";
        }
        if (c > 1 && reste == 0 && final) {
            res += "cents";
        } else {
            res += "cent";
        }
    }

    if (reste > 0) {
        if (!res.empty()) {
            res += " ";
        }
        res += sousCent(reste, final);
    }

    return res;
}

std::string sousMillion(std::int64_t n, bool final)
{
    const int m = static_cast<int>(n / 1000);
    const int reste = static_cast<int>(n % 1000);
    std::string res;

    if (m > 0) {
        if (m == 1) {
            res = "mille";
        } else {
            res = sousMille(m, false) + " mille";
        }
    }

    if (reste > 0) {
        if (!res.empty()) {
            res += " ";
        }
        res += sousMille(reste, final);
    }

    return res;
}

}  // namespace

std::string enLettres(std::int64_t n)
{
    if (n < 0 || n > 999999999LL) {
        return "";
    }
    if (n == 0) {
        return "zero";
    }

    const std::int64_t millions = n / 1000000LL;
    const std::int64_t reste = n % 1000000LL;
    std::string res;

    if (millions > 0) {
        if (millions == 1) {
            res = "un million";
        } else {
            res = sousMille(static_cast<int>(millions), false) + " millions";
        }
    }

    if (reste > 0) {
        if (!res.empty()) {
            res += " ";
        }
        res += sousMillion(reste, true);
    }

    return res;
}

std::string montantEnLettres(Montant n)
{
    if (n < 0) {
        return "";
    }

    const std::string lettres = enLettres(n);
    if (lettres.empty()) {
        return "";
    }

    if (n == 0 || n == 1) {
        return lettres + " franc CFA";
    }

    if (n >= 1000000LL && (n % 1000000LL) == 0) {
        return lettres + " de francs CFA";
    }

    return lettres + " francs CFA";
}