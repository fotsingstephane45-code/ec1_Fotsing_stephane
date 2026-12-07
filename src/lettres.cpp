// lettres.cpp -- EXERCICE 3 : A COMPLETER (lire lettres.hpp, qui contient les specifications)
#include "lettres.hpp"  // Declare enLettres, montantEnLettres et le type Montant

#include <string>       // Pour manipuler std::string (concatenation, chaines vides, etc.)

namespace {

// Tables de correspondance pour eviter de repeter des chaines litterales :
// UNITES couvre de 0 ("zero") a 19 ("dix-neuf"), y compris les nombres composes 17..19.
const char* const UNITES[20] = {"zero", "un", "deux", "trois", "quatre", "cinq", "six", "sept",
                                "huit", "neuf", "dix", "onze", "douze", "treize", "quatorze",
                                "quinze", "seize", "dix-sept", "dix-huit", "dix-neuf"};
// DIZAINES indexe par le chiffre des dizaines (indices 0 et 1 vides, puis 20..60).
const char* const DIZAINES[7] = {"", "", "vingt", "trente", "quarante", "cinquante", "soixante"};

// Convertit un entier `n` compris entre 1 et 99 en lettres.
// Le booleen `final` indique si ce bloc termine le nombre complet (utile pour "quatre-vingts").
std::string sousCent(int n, bool final)
{
    // Cas 1 : de 0 a 19, lecture directe dans le tableau UNITES.
    if (n < 20) {
        return UNITES[n];
    }

    // Cas 2 : de 20 a 69 (dizaines regulieres avec "et un" pour l'unite 1).
    if (n < 70) {
        const int d = n / 10;           // Chiffre des dizaines (2 pour 20..29, ..., 6 pour 60..69)
        const int u = n % 10;           // Chiffre des unites (0..9)
        std::string res = DIZAINES[d];  // Base : "vingt", "trente", etc.

        if (u == 1) {
            res += " et un";            // Ex. 21 -> "vingt et un", 31 -> "trente et un"
        } else if (u > 0) {
            res += "-";                 // Ex. 22 -> "vingt-deux"
            res += UNITES[u];
        }
        return res;
    }

    // Cas 3 : de 70 a 79, construit a partir de "soixante" + valeur de 0 a 19 (n - 60).
    if (n < 80) {
        const int r = n - 60;           // Donne 10 pour 70, 11 pour 71, ..., 19 pour 79
        if (r == 0) {
            return "soixante";          // Securite si appele avec 60
        }
        if (r == 11) {
            return "soixante et onze";  // Exception grammaticale : "et onze" sans tiret
        }
        return std::string("soixante-") + UNITES[r]; // Ex. 70 -> "soixante-dix", 75 -> "soixante-quinze"
    }

    // Cas 4 : de 80 a 99, construit a partir de "quatre-vingt" + reste (n - 80).
    const int r = n - 80;               // Donne 0 pour 80, 1 pour 81, ..., 19 pour 99
    if (r == 0) {
        // Prend un "-s" uniquement s'il vaut 80 exactement ET qu'il termine le nombre (`final == true`).
        return final ? "quatre-vingts" : "quatre-vingt";
    }
    // Pour 81..99, le "-s" disparait et on relie par un tiret (ex. 81 -> "quatre-vingt-un").
    return std::string("quatre-vingt-") + UNITES[r];
}

// Convertit un entier `n` compris entre 1 et 999 en lettres.
// `final` indique si ce bloc est a la toute fin du nombre (pour l'accord de "cents").
std::string sousMille(int n, bool final)
{
    const int c = n / 100;      // Nombre de centaines (0 a 9)
    const int reste = n % 100;  // Reste de 0 a 99
    std::string res;            // Accumule le texte construit

    if (c > 0) {
        if (c > 1) {
            // Pour 200..900, on ajoute d'abord le multiplicateur ("deux ", "trois ", etc.).
            res += UNITES[c];
            res += " ";
        }
        // "cent" prend un "-s" seulement si :
        // - il y a plus d'une centaine (`c > 1`),
        // - il n'y a rien apres (`reste == 0`),
        // - on est bien en fin de nombre (`final == true`, ex. pas suivi de "mille").
        if (c > 1 && reste == 0 && final) {
            res += "cents";
        } else {
            res += "cent";
        }
    }

    if (reste > 0) {
        // Ajoute un espace uniquement si `res` contient deja la partie des centaines.
        if (!res.empty()) {
            res += " ";
        }
        // Transmet `final` a `sousCent` pour que la fin du nombre garde son accord (`final`).
        res += sousCent(reste, final);
    }

    return res;
}

// Convertit un entier `n` jusqu'a 999 999 en lettres (tranche des milliers + reste sous mille).
std::string sousMillion(std::int64_t n, bool final)
{
    const int m = static_cast<int>(n / 1000);      // Nombre de milliers (0 a 999)
    const int reste = static_cast<int>(n % 1000);  // Reste de 0 a 999
    std::string res;

    if (m > 0) {
        if (m == 1) {
            // En francais, on dit "mille" et jamais "un mille".
            res = "mille";
        } else {
            // `mille` est invariable et n'est pas en fin de nombre -> `final = false` pour `sousMille(m, false)`
            // (ex. 200 000 -> "deux cent mille", pas "deux cents mille").
            res = sousMille(m, false) + " mille";
        }
    }

    if (reste > 0) {
        if (!res.empty()) {
            res += " ";
        }
        // Si `reste` existe, c'est lui qui porte la fin du nombre (`final`).
        res += sousMille(reste, final);
    }

    return res;
}

}  // namespace

// Convertit un entier `n` (de 0 a 999 999 999) en lettres en francais.
// Retourne une chaine vide "" si `n` est negatif ou hors plage.
std::string enLettres(std::int64_t n)
{
    // Garde-fou sur les bornes autorisees.
    if (n < 0 || n > 999999999LL) {
        return "";
    }
    // Cas particulier du zero.
    if (n == 0) {
        return "zero";
    }

    const std::int64_t millions = n / 1000000LL;  // Partie des millions (0 a 999)
    const std::int64_t reste = n % 1000000LL;     // Partie inferieure au million (0 a 999 999)
    std::string res;

    if (millions > 0) {
        if (millions == 1) {
            // Singulier pour 1 000 000..1 999 999.
            res = "un million";
        } else {
            // Pluriel "millions" pour >= 2 millions ; `sousMille(..., false)` garde `final = false`.
            res = sousMille(static_cast<int>(millions), false) + " millions";
        }
    }

    if (reste > 0) {
        if (!res.empty()) {
            res += " ";
        }
        // `reste` est a la fin du nombre total, donc on passe `true`.
        res += sousMillion(reste, true);
    }

    return res;
}

// Formate un montant entier en lettres suivi de l'unite monetaire ("franc CFA" / "francs CFA").
std::string montantEnLettres(Montant n)
{
    if (n < 0) {
        return "";
    }

    const std::string lettres = enLettres(n);
    // Si `enLettres` a rejete la valeur (chaine vide), on propage la chaine vide.
    if (lettres.empty()) {
        return "";
    }

    // Singulier pour 0 et 1.
    if (n == 0 || n == 1) {
        return lettres + " franc CFA";
    }

    // Formule "de francs CFA" pour un multiple exact d'un million (>= 1 000 000).
    if (n >= 1000000LL && (n % 1000000LL) == 0) {
        return lettres + " de francs CFA";
    }

    // Cas general : pluriel standard.
    return lettres + " francs CFA";
}