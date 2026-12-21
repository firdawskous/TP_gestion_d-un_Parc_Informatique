
#include "ParcInformatique.h"
#include <iostream>
#include <utility>

using namespace std;

// ==========================================
// 1. Ajouter un equipement
// ==========================================

bool ParcInformatique::ajouterEquipement(
    unique_ptr<Equipement> equipement)
{
    if (equipement == nullptr) {
        return false;
    }

    // Verification du numero de serie
    if (rechercherParNumeroSerie(
            equipement->getNumeroSerie()) != nullptr)
    {
        cout << "Erreur : numero de serie deja existant !"
             << endl;

        return false;
    }

    equipements.push_back(move(equipement));

    cout << "Equipement ajoute avec succes."
         << endl;

    return true;
}

// ==========================================
// 2. Rechercher un equipement par ID
// ==========================================

Equipement* ParcInformatique::rechercherParId(
    int id) const
{
    for (const auto& e : equipements) {

        if (e->getId() == id) {
            return e.get();
        }
    }

    return nullptr;
}

// ==========================================
// 3. Rechercher par numero de serie
// ==========================================

Equipement* ParcInformatique::rechercherParNumeroSerie(
    const string& sn) const
{
    for (const auto& e : equipements) {

        if (e->getNumeroSerie() == sn) {
            return e.get();
        }
    }

    return nullptr;
}

// ==========================================
// 4. Supprimer un equipement
// ==========================================

bool ParcInformatique::supprimerEquipement(int id)
{
    for (auto it = equipements.begin();
         it != equipements.end(); ++it)
    {
        if ((*it)->getId() == id) {

            equipements.erase(it);

            cout << "Equipement supprime avec succes."
                 << endl;

            return true;
        }
    }

    cout << "Equipement introuvable !" << endl;

    return false;
}

// ==========================================
// 5. Afficher l'inventaire complet
// ==========================================

void ParcInformatique::afficherInventaire() const
{
    if (equipements.empty()) {

        cout << "Le parc informatique est vide."
             << endl;

        return;
    }

    cout << "\n=== INVENTAIRE COMPLET ==="
         << endl;

    for (const auto& e : equipements) {

        e->afficherInfos();
    }
}

// ==========================================
// 6. Afficher les equipements par etat
// ==========================================

void ParcInformatique::afficherParEtat(
    EtatEquipement etat) const
{
    bool trouve = false;

    for (const auto& e : equipements) {

        if (e->getEtat() == etat) {

            e->afficherInfos();

            trouve = true;
        }
    }

    if (!trouve) {

        cout << "Aucun equipement dans cet etat."
             << endl;
    }
}

// ==========================================
// 7. Calculer le cout total d'acquisition
// ==========================================

double ParcInformatique::calculerCoutTotalAcquisition() const
{
    double total = 0;

    for (const auto& e : equipements) {

        total += e->getPrixAchat();
    }

    return total;
}

// ==========================================
// 8. Calculer le cout total de maintenance
// ==========================================

double ParcInformatique::calculerCoutTotalMaintenance() const
{
    double total = 0;

    for (const auto& e : equipements) {

        total += e->calculerCoutMaintenance();
    }

    return total;
}
