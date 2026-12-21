
#include "PosteTravail.h"
#include <iostream>
#include <stdexcept>

using namespace std;

// ==========================================
// 1. Constructeur
// ==========================================

PosteTravail::PosteTravail(
    const string& numeroSerie,
    const string& marque,
    const string& modele,
    int anneeAcquisition,
    double prixAchat,
    const string& os,
    int ramGo,
    const string& utilisateur)

    : Equipement(numeroSerie, marque, modele,
                 anneeAcquisition, prixAchat),
      os(os),
      ramGo(ramGo),
      utilisateur(utilisateur)
{
    if (ramGo <= 0) {
        throw invalid_argument("La RAM doit etre positive !");
    }
}

// ==========================================
// 2. Getters
// ==========================================

string PosteTravail::getOs() const {
    return os;
}

int PosteTravail::getRamGo() const {
    return ramGo;
}

string PosteTravail::getUtilisateur() const {
    return utilisateur;
}

// ==========================================
// 3. Affectation d'un utilisateur
// ==========================================

void PosteTravail::affecterUtilisateur(const string& nom) {

    utilisateur = nom;
}

// ==========================================
// 4. Calcul du cout de maintenance
// ==========================================

double PosteTravail::calculerCoutMaintenance() const {

    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0;
    }

    double cout = getPrixAchat() * 0.05;

    if (ramGo > 32) {
        cout += 25;
    }

    return cout;
}

// ==========================================
// 5. Affichage des informations
// ==========================================

void PosteTravail::afficherInfos() const {

    Equipement::afficherInfos();

    cout << "Categorie : Poste de travail" << endl;
    cout << "Systeme d'exploitation : " << os << endl;
    cout << "RAM : " << ramGo << " Go" << endl;
    cout << "Utilisateur : " << utilisateur << endl;
    cout << "Maintenance annuelle : "
         << calculerCoutMaintenance() << endl;

    cout << "-----------------------------" << endl;
}

std::string PosteTravail::getCategorie() const {
    return "Poste de travail";
}
PosteTravail::~PosteTravail() {
    cout << "Destruction du poste de travail"
         << endl;
}
