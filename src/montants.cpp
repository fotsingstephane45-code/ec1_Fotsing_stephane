// montants.cpp -- EXERCICE 1 : A COMPLETER (lire montants.hpp, qui contient les specifications)
#include "montants.hpp"

#include <cstdint>
#include <limits>   // std::numeric_limits<std::int64_t>::max() donne le plus grand int64_t
#include <string>

namespace {

constexpr std::int64_t kMaxInt64 = std::numeric_limits<std::int64_t>::max();
constexpr std::int64_t kDiviseur = 10000;
constexpr std::int64_t kDemiUnite = 5000;

bool depasseProduit(std::int64_t a, std::int64_t b)
{
    if (a <= 0 || b <= 0) {
        return false;
    }
    return a > kMaxInt64 / b;
}

} // namespace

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

    const std::int64_t pu = static_cast<std::int64_t>(prixUnitaire);
    if (depasseProduit(quantite, personnes)) {
        erreur = "depassement de capacite";
        return false;
    }

    const std::int64_t part = quantite * personnes;
    if (depasseProduit(part, pu)) {
        erreur = "depassement de capacite";
        return false;
    }

    resultat = static_cast<Montant>(part * pu);
    erreur.clear();
    return true;
}

Montant appliquerTaux(Montant base, std::int64_t tauxCentiemes)
{
    if (base <= 0 || tauxCentiemes <= 0) {
        return 0;
    }

    const std::int64_t b = static_cast<std::int64_t>(base);
    if (depasseProduit(b, tauxCentiemes)) {
        return 0;
    }

    const std::int64_t produit = b * tauxCentiemes;
    if (produit > kMaxInt64 - kDemiUnite) {
        return 0;
    }

    return static_cast<Montant>((produit + kDemiUnite) / kDiviseur);
}

Montant montantRemise(Montant htBrut, std::int64_t remiseCentiemes)
{
    return appliquerTaux(htBrut, remiseCentiemes);
}

Montant montantTVA(Montant htNet, bool exonere)
{
    if (exonere) {
        return 0;
    }
    return appliquerTaux(htNet, TAUX_TVA_CENTIEMES);
}