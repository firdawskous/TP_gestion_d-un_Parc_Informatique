
#include "Serveur.h"
#include <iostream>
#include <stdexcept>

using namespace std;

// ==========================================
// 1. Constructeur
// ==========================================

Serveur::Serveur(const string& numeroSerie,
                 const string& marque,
                 const string& modele,
                 int anneeAcquisition,
                 double prixAchat,
                 int nbCoeurs,
                 double stockageTo,
                 bool estVirtualise)

    : Equipement(numeroSerie, marque, modele,
                 anneeAcquisition, prixAchat),
      nbCoeurs(nbCoeurs),
      stockageTo(stockageTo),
      estVirtualise(estVirtualise)
{
    if (nbCoeurs <= 0) {
        throw invalid_argument(
            "Le nombre de coeurs doit etre positif !"
        );
    }

    if (!(stockageTo > 0)) {
        throw invalid_argument(
            "Le stockage doit etre positif !"
        );
    }
}

// ==========================================
// 2. Getters
// ==========================================

int Serveur::getNbCoeurs() const {
    return nbCoeurs;
}

double Serveur::getStockageTo() const {
    return stockageTo;
}

bool Serveur::getEstVirtualise() const {
    return estVirtualise;
}

// ==========================================
// 3. Calcul du cout de maintenance
// ==========================================

double Serveur::calculerCoutMaintenance() const {

    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0;
    }

    double cout = getPrixAchat() * 0.10;

    if (nbCoeurs > 16) {
        cout += (nbCoeurs - 16) * 15;
    }

    return cout;
}

// ==========================================
// 4. Affichage des informations
// ==========================================

void Serveur::afficherInfos() const {

    Equipement::afficherInfos();

    cout << "Categorie : Serveur" << endl;

    cout << "Nombre de coeurs : "
         << nbCoeurs << endl;

    cout << "Stockage : "
         << stockageTo << " To" << endl;

    cout << "Virtualise : "
         << (estVirtualise ? "Oui" : "Non") << endl;

    cout << "Maintenance annuelle : "
         << calculerCoutMaintenance() << endl;

    cout << "-----------------------------" << endl;
}
std::string Serveur::getCategorie() const {
    return "Serveur";
}
Serveur::~Serveur() {
    cout << "Destruction du serveur"
         << endl;
}