
#ifndef PARCINFORMATIQUE_H
#define PARCINFORMATIQUE_H

#include "Equipement.h"
#include <vector>
#include <memory>
#include <string>

class ParcInformatique {

private:

    std::vector<std::unique_ptr<Equipement>> equipements;

public:

    // Ajouter un equipement
    bool ajouterEquipement(
        std::unique_ptr<Equipement> equipement
    );

    // Rechercher par ID
    Equipement* rechercherParId(int id) const;

    // Rechercher par numero de serie
    Equipement* rechercherParNumeroSerie(
        const std::string& sn
    ) const;

    // Supprimer un equipement
    bool supprimerEquipement(int id);

    // Afficher tous les equipements
    void afficherInventaire() const;

    // Afficher les equipements par etat
    void afficherParEtat(EtatEquipement etat) const;

    // Calculer le cout total d'acquisition
    double calculerCoutTotalAcquisition() const;

    // Calculer le cout total de maintenance
    double calculerCoutTotalMaintenance() const;
};

#endif
