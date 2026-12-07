// numeros.cpp -- EXERCICE 2 : A COMPLETER (lire numeros.hpp, qui contient les specifications)
#include "numeros.hpp"

#include <cctype>
#include <string>
#include <vector>

namespace {

bool typeValide(const std::string& type)
{
    return type == "DEV" || type == "FAC" || type == "AV";
}

bool estChiffreAscii(char c)
{
    return c >= '0' && c <= '9';
}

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

bool decouperSurTiret(const std::string& texte, std::vector<std::string>& parts)
{
    parts.clear();
    std::size_t debut = 0;
    while (true) {
        const std::size_t pos = texte.find('-', debut);
        if (pos == std::string::npos) {
            parts.push_back(texte.substr(debut));
            break;
        }
        parts.push_back(texte.substr(debut, pos - debut));
        debut = pos + 1;
    }
    return parts.size() == 3;
}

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

std::string formaterSequence4(int seq)
{
    std::string s = std::to_string(seq);
    if (s.size() < 4) {
        s.insert(s.begin(), 4 - s.size(), '0');
    }
    return s;
}

} // namespace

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

bool analyserNumero(const std::string& texte, std::string& type, int& annee, int& sequence,
                    std::string& erreur)
{
    std::vector<std::string> parts;
    if (!decouperSurTiret(texte, parts)) {
        erreur = "format invalide";
        return false;
    }

    const std::string& candType = parts[0];
    const std::string& candAnnee = parts[1];
    const std::string& candSeq = parts[2];

    if (!typeValide(candType)) {
        erreur = "type inconnu";
        return false;
    }

    int parsedAnnee = 0;
    if (candAnnee.size() != 4 || !tousChiffres(candAnnee) ||
        !parserEntierBorne(candAnnee, 2000, 2999, parsedAnnee)) {
        erreur = "annee invalide";
        return false;
    }

    int parsedSeq = 0;
    if (candSeq.empty() || !tousChiffres(candSeq) ||
        candSeq.size() < 4 || candSeq.size() > 9 ||
        !parserEntierBorne(candSeq, 1, 999999999, parsedSeq)) {
        erreur = "sequence invalide";
        return false;
    }

    type = candType;
    annee = parsedAnnee;
    sequence = parsedSeq;
    erreur.clear();
    return true;
}

bool sansTrou(const std::vector<std::string>& numeros, std::string& erreur)
{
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

        if (!analyserNumero(courant, t, a, s, motif)) {
            erreur = "numero invalide : " + courant + " (" + motif + ")";
            return false;
        }

        if (i == 0) {
            refType = t;
            refAnnee = a;
        } else if (t != refType || a != refAnnee) {
            erreur = "type ou annee different : " + courant;
            return false;
        }

        if (s > attendu) {
            erreur = "trou avant : " + courant;
            return false;
        }
        if (s < attendu) {
            erreur = "doublon ou desordre : " + courant;
            return false;
        }

        ++attendu;
    }

    erreur.clear();
    return true;
}