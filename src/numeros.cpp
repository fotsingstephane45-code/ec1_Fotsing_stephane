// numeros.cpp -- EXERCICE 2 : A COMPLETER (lire numeros.hpp, qui contient les specifications)
#include "numeros.hpp"

#include <cctype>  // Utilitaires de caracteres (non utilises ici car on filtre explicitement ASCII)
#include <string>  // Pour std::string, std::to_string, find, substr, insert
#include <vector>  // Pour std::vector<std::string> lors du decoupage

namespace {

// Verifie si le type de document correspond exactement aux valeurs autorisees.
bool typeValide(const std::string& type)
{
    return type == "DEV" || type == "FAC" || type == "AV";
}

// Verifie qu'un caractere est un chiffre ASCII strict ('0' a '9').
bool estChiffreAscii(char c)
{
    return c >= '0' && c <= '9';
}

// Verifie qu'une chaine est non vide et composee uniquement de chiffres ASCII.
bool tousChiffres(const std::string& s)
{
    if (s.empty()) {
        return false;
    }
    for (char c : s) {
        if (!estChiffreAscii(c)) {
            return false;
        }
    }
    return true;
}

// Decoupe `texte` autour du caractere '-' en conservant les segments vides
// (ex. "FAC--0001" -> {"FAC", "", "0001"}).
// Retourne true si et seulement si on obtient exactement 3 segments.
bool decouperSurTiret(const std::string& texte, std::vector<std::string>& parts)
{
    parts.clear();
    std::size_t debut = 0;
    while (true) {
        const std::size_t pos = texte.find('-', debut);
        if (pos == std::string::npos) {
            // Plus de '-' : on ajoute le reste de la chaine jusqu'a la fin
            parts.push_back(texte.substr(debut));
            break;
        }
        // Ajoute le morceau situe entre `debut` et `pos`
        parts.push_back(texte.substr(debut, pos - debut));
        debut = pos + 1;
    }
    return parts.size() == 3;
}

// Convertit une chaine de chiffres en entier en verifiant qu'il reste dans [minVal, maxVal].
// Utilise `long long` comme accumulateur pour eviter un depassement pendant la lecture.
bool parserEntierBorne(const std::string& s, int minVal, int maxVal, int& outVal)
{
    long long acc = 0;
    for (char c : s) {
        acc = acc * 10 + (c - '0');
        if (acc > maxVal) {
            return false;
        }
    }
    if (acc < minVal || acc > maxVal) {
        return false;
    }
    outVal = static_cast<int>(acc);
    return true;
}

// Formate un entier de sequence sur au moins 4 caracteres en ajoutant des '0' a gauche
// (ex. 1 -> "0001", 42 -> "0042", 12500 -> "12500").
std::string formaterSequence4(int seq)
{
    std::string s = std::to_string(seq);
    if (s.size() < 4) {
        s.insert(s.begin(), 4 - s.size(), '0');
    }
    return s;
}

} // namespace

// Genere un numero au format TYPE-ANNEE-SEQUENCE, ou retourne "" si un parametre est hors borne.
std::string genererNumero(const std::string& type, int annee, int sequence)
{
    if (!typeValide(type)) {
        return "";
    }
    if (annee < 2000 || annee > 2999) {
        return "";
    }
    if (sequence < 1 || sequence > 999999) {
        return "";
    }
    return type + "-" + std::to_string(annee) + "-" + formaterSequence4(sequence);
}

// Analyse `texte` et remplit `type`, `annee`, `sequence` en cas de succes.
// En cas d'erreur, retourne false et renseigne `erreur` sans modifier les variables de sortie.
bool analyserNumero(const std::string& texte, std::string& type, int& annee, int& sequence,
                    std::string& erreur)
{
    // 1. Verification de la structure en 3 parties separees par '-'
    std::vector<std::string> parts;
    if (!decouperSurTiret(texte, parts)) {
        erreur = "format invalide";
        return false;
    }

    const std::string& candType = parts[0];
    const std::string& candAnnee = parts[1];
    const std::string& candSeq = parts[2];

    // 2. Verification du type de document
    if (!typeValide(candType)) {
        erreur = "type inconnu";
        return false;
    }

    // 3. Verification de l'annee (exactement 4 chiffres entre 2000 et 2999)
    int parsedAnnee = 0;
    if (candAnnee.size() != 4 || !tousChiffres(candAnnee) ||
        !parserEntierBorne(candAnnee, 2000, 2999, parsedAnnee)) {
        erreur = "annee invalide";
        return false;
    }

    // 4. Verification de la sequence (4 a 9 chiffres, entier >= 1)
    int parsedSeq = 0;
    if (candSeq.empty() || !tousChiffres(candSeq) ||
        candSeq.size() < 4 || candSeq.size() > 9 ||
        !parserEntierBorne(candSeq, 1, 999999999, parsedSeq)) {
        erreur = "sequence invalide";
        return false;
    }

    // 5. Tous les controles sont valides : on met a jour les variables de sortie
    type = candType;
    annee = parsedAnnee;
    sequence = parsedSeq;
    erreur.clear();
    return true;
}

// Verifie qu'une suite de numeros a le meme type et la meme annee,
// commence a 1 et progresse de 1 en 1 sans trou ni doublon.
bool sansTrou(const std::vector<std::string>& numeros, std::string& erreur)
{
    // Une liste vide ne contient ni trou ni erreur
    if (numeros.empty()) {
        erreur.clear();
        return true;
    }

    std::string refType;
    int refAnnee = 0;
    int attendu = 1;

    for (std::size_t i = 0; i < numeros.size(); ++i) {
        const std::string& courant = numeros[i];
        std::string t;
        int a = 0;
        int s = 0;
        std::string motif;

        // Verifie d'abord que le numero courant est syntaxiquement valide
        if (!analyserNumero(courant, t, a, s, motif)) {
            erreur = "numero invalide : " + courant + " (" + motif + ")";
            return false;
        }

        // Le premier element fixe le type et l'annee de reference pour toute la suite
        if (i == 0) {
            refType = t;
            refAnnee = a;
        } else if (t != refType || a != refAnnee) {
            erreur = "type ou annee different : " + courant;
            return false;
        }

        // Controle de la continuité de la sequence par rapport a `attendu`
        if (s > attendu) {
            erreur = "trou avant : " + courant;
            return false;
        }
        if (s < attendu) {
            erreur = "doublon ou desordre : " + courant;
            return false;
        }

        // Sequence conforme : on attend la suivante au tour d'apres
        ++attendu;
    }

    erreur.clear();
    return true;
}