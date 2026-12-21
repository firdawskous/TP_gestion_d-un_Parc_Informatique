
#ifndef POSTETRAVAIL_H
#define POSTETRAVAIL_H

#include "Equipement.h"
#include <string>

class PosteTravail : public Equipement {

private:

    std::string os;
    int ramGo;
    std::string utilisateur;

public:
	~PosteTravail() override;
    // Constructeur
    PosteTravail(const std::string& numeroSerie,
                 const std::string& marque,
                 const std::string& modele,
                 int anneeAcquisition,
                 double prixAchat,
                 const std::string& os,
                 int ramGo,
                 const std::string& utilisateur = "Non affecte");

    // Getters
    std::string getOs() const;
    int getRamGo() const;
    std::string getUtilisateur() const;

    // Affectation d'un utilisateur
    void affecterUtilisateur(const std::string& nom);

    // Calcul de la maintenance
    double calculerCoutMaintenance() const override;

	void afficherInfos() const override;

	std::string getCategorie() const override;
};


#endif
