// montants.cpp -- EXERCICE 1 : A COMPLETER (lire montants.hpp, qui contient les specifications)
#include "montants.hpp"

#include <cstdint>  // Pour std::int64_t (entier signe sur 64 bits)
#include <limits>   // Pour std::numeric_limits<std::int64_t>::max() (borne max int64_t)
#include <string>   // Pour std::string (messages d'erreur)

namespace {

// Constantes locales au fichier :
// - kMaxInt64 : valeur maximale representable dans un std::int64_t
// - kDiviseur : 10 000 (100 % exprime en centiemes de pourcent)
// - kDemiUnite : 5 000 (moitie de 10 000, utilisee pour l'arrondi half-up)
constexpr std::int64_t kMaxInt64 = std::numeric_limits<std::int64_t>::max();
constexpr std::int64_t kDiviseur = 10000;
constexpr std::int64_t kDemiUnite = 5000;

// Verifie si la multiplication a * b depasserait kMaxInt64 AVANT de la faire.
// Astuce : comparer `a > kMaxInt64 / b` evite un debordement pendant le test lui-meme.
bool depasseProduit(std::int64_t a, std::int64_t b)
{
    if (a <= 0 || b <= 0) {
        return false;
    }
    return a > kMaxInt64 / b;
}

} // namespace

// Calcule le montant d'une ligne : quantite * personnes * prixUnitaire.
// Retourne true en cas de succes et remplit `resultat` ; sinon retourne false et renseigne `erreur`.
bool montantLigne(std::int64_t quantite, std::int64_t personnes, Montant prixUnitaire,
                  Montant& resultat, std::string& erreur)
{
    // 1. Validation des parametres dans l'ordre attendu par la specification :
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

    // 2. Conversion en int64_t et verification du produit `quantite * personnes`
    const std::int64_t pu = static_cast<std::int64_t>(prixUnitaire);
    if (depasseProduit(quantite, personnes)) {
        erreur = "depassement de capacite";
        return false;
    }

    // 3. Verification du produit intermediaire `(quantite * personnes) * prixUnitaire`
    const std::int64_t part = quantite * personnes;
    if (depasseProduit(part, pu)) {
        erreur = "depassement de capacite";
        return false;
    }

    // 4. Tout est valide et dans les bornes : on enregistre le resultat et on efface `erreur`
    resultat = static_cast<Montant>(part * pu);
    erreur.clear();
    return true;
}

// Applique un taux exprime en centiemes de pourcent (ex. 200 = 2,00 %, 1925 = 19,25 %)
// sur `base`, avec arrondi "half-up" (vers l'entier le plus proche, >= 0,5 arrondi au superieur).
Montant appliquerTaux(Montant base, std::int64_t tauxCentiemes)
{
    // Si la base ou le taux est nul/negatif, le montant applique vaut 0
    if (base <= 0 || tauxCentiemes <= 0) {
        return 0;
    }

    // Verification du produit `base * tauxCentiemes` avant multiplication
    const std::int64_t b = static_cast<std::int64_t>(base);
    if (depasseProduit(b, tauxCentiemes)) {
        return 0;
    }

    // Verification que l'ajout de `kDemiUnite` pour l'arrondi ne depasse pas kMaxInt64
    const std::int64_t produit = b * tauxCentiemes;
    if (produit > kMaxInt64 - kDemiUnite) {
        return 0;
    }

    // Formule half-up en arithmétique entiere : (produit + diviseur / 2) / diviseur
    return static_cast<Montant>((produit + kDemiUnite) / kDiviseur);
}

// Calcule le montant de la remise a partir du HT brut et de la remise en centiemes
Montant montantRemise(Montant htBrut, std::int64_t remiseCentiemes)
{
    return appliquerTaux(htBrut, remiseCentiemes);
}

// Calcule le montant de la TVA : 0 si exonere, sinon applique TAUX_TVA_CENTIEMES au HT net
Montant montantTVA(Montant htNet, bool exonere)
{
    if (exonere) {
        return 0;
    }
    return appliquerTaux(htNet, TAUX_TVA_CENTIEMES);
}