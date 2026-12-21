
#include "EquipementReseau.h"
#include <iostream>
#include <stdexcept>

using namespace std;

// ==========================================
// 1. Constructeur
// ==========================================

EquipementReseau::EquipementReseau(
    const string& numeroSerie,
    const string& marque,
    const string& modele,
    int anneeAcquisition,
    double prixAchat,
    int nbPorts,
    double debitGbps,
    const string& adresseIP)

    : Equipement(numeroSerie, marque, modele,
                 anneeAcquisition, prixAchat),
      nbPorts(nbPorts),
      debitGbps(debitGbps),
      adresseIP(adresseIP)
{
    if (nbPorts <= 0) {
        throw invalid_argument(
            "Le nombre de ports doit etre positif !"
        );
    }

    if (!(debitGbps > 0)) {
        throw invalid_argument(
            "Le debit doit etre positif !"
        );
    }
}

// ==========================================
// 2. Getters
// ==========================================

int EquipementReseau::getNbPorts() const {
    return nbPorts;
}

double EquipementReseau::getDebitGbps() const {
    return debitGbps;
}

string EquipementReseau::getAdresseIP() const {
    return adresseIP;
}

// ==========================================
// 3. Calcul du cout de maintenance
// ==========================================

double EquipementReseau::calculerCoutMaintenance() const {

    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0;
    }

    double cout = getPrixAchat() * 0.07;

    if (debitGbps >= 10) {
        cout += nbPorts * 5;
    }

    return cout;
}

// ==========================================
// 4. Affichage des informations
// ==========================================

void EquipementReseau::afficherInfos() const {

    Equipement::afficherInfos();

    cout << "Categorie : Equipement reseau" << endl;

    cout << "Nombre de ports : "
         << nbPorts << endl;

    cout << "Debit : "
         << debitGbps << " Gbps" << endl;

    cout << "Adresse IP : "
         << adresseIP << endl;

    cout << "Maintenance annuelle : "
         << calculerCoutMaintenance() << endl;

    cout << "-----------------------------" << endl;
}
std::string EquipementReseau::getCategorie() const {
    return "Equipement reseau";
}
EquipementReseau::~EquipementReseau() {
    cout << "Destruction de l'equipement reseau"
         << endl;
}