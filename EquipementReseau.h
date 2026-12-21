
#ifndef EQUIPEMENTRESEAU_H
#define EQUIPEMENTRESEAU_H

#include "Equipement.h"
#include <string>

class EquipementReseau : public Equipement {

private:

    int nbPorts;
    double debitGbps;
    std::string adresseIP;

public:
	~EquipementReseau() override;
    // Constructeur
    EquipementReseau(
        const std::string& numeroSerie,
        const std::string& marque,
        const std::string& modele,
        int anneeAcquisition,
        double prixAchat,
        int nbPorts,
        double debitGbps,
        const std::string& adresseIP
    );

    // Getters
    int getNbPorts() const;
    double getDebitGbps() const;
    std::string getAdresseIP() const;

    double calculerCoutMaintenance() const override;

	void afficherInfos() const override;

	std::string getCategorie() const override;
};

#endif
