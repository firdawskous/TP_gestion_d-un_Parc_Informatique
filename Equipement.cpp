
#include "Equipement.h"
#include <iostream>
#include <stdexcept>

using namespace std;

// ==========================================
// 1. Initialisation des attributs statiques
// ==========================================

int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;

// ==========================================
// 2. Conversion de l'etat en texte
// ==========================================

string etatToString(EtatEquipement etat) {

    switch (etat) {

        case EtatEquipement::EN_SERVICE:
            return "En service";

        case EtatEquipement::EN_MAINTENANCE:
            return "En maintenance";

        case EtatEquipement::HORS_SERVICE:
            return "Hors service";

        default:
            return "Etat inconnu";
    }
}

// ==========================================
// 3. Constructeur parametre
// ==========================================

Equipement::Equipement(const string& numeroSerie,
                       const string& marque,
                       const string& modele,
                       int anneeAcquisition,
                       double prixAchat)

    : id(prochainId),
      numeroSerie(numeroSerie),
      marque(marque),
      modele(modele),
      anneeAcquisition(anneeAcquisition),
      prixAchat(prixAchat),
      etat(EtatEquipement::EN_SERVICE)
{
    // Verification du numero de serie
    if (numeroSerie.empty()) {
        throw invalid_argument("Numero de serie vide !");
    }

    // Verification du prix
    if (!(prixAchat > 0)) {
        throw invalid_argument("Le prix doit etre positif !");
    }

    // Verification de l'annee
    if (anneeAcquisition < 1990) {
        throw invalid_argument("Annee invalide !");
    }

    // Incrementation des compteurs
    prochainId++;
    nbEquipementsActifs++;
}

// ==========================================
// 4. Constructeur de copie
// ==========================================

Equipement::Equipement(const Equipement& autre)

    : id(prochainId),
      numeroSerie(autre.numeroSerie),
      marque(autre.marque),
      modele(autre.modele),
      anneeAcquisition(autre.anneeAcquisition),
      prixAchat(autre.prixAchat),
      etat(autre.etat)
{
    prochainId++;
    nbEquipementsActifs++;
}

// ==========================================
// 5. Destructeur
// ==========================================

Equipement::~Equipement() {

    nbEquipementsActifs--;

    cout << "Destruction de l'equipement ID : "
         << id << endl;
}

// ==========================================
// 6. Methode statique
// ==========================================

int Equipement::getNbEquipementsActifs() {

    return nbEquipementsActifs;
}

// ==========================================
// 7. Getters
// ==========================================

int Equipement::getId() const {
    return id;
}

string Equipement::getNumeroSerie() const {
    return numeroSerie;
}

string Equipement::getMarque() const {
    return marque;
}

string Equipement::getModele() const {
    return modele;
}

int Equipement::getAnneeAcquisition() const {
    return anneeAcquisition;
}

double Equipement::getPrixAchat() const {
    return prixAchat;
}

EtatEquipement Equipement::getEtat() const {
    return etat;
}

// ==========================================
// 8. Setters
// ==========================================

void Equipement::setNumeroSerie(const string& numeroSerie) {

    if (numeroSerie.empty()) {
        throw invalid_argument("Numero de serie vide !");
    }

    this->numeroSerie = numeroSerie;
}

void Equipement::setPrixAchat(double prixAchat) {

    if (!(prixAchat > 0)) {
        throw invalid_argument("Le prix doit etre positif !");
    }

    this->prixAchat = prixAchat;
}

// ==========================================
// 9. Modification de l'etat
// ==========================================

void Equipement::changerEtat(EtatEquipement nouvelEtat) {

    if (etat == EtatEquipement::HORS_SERVICE) {

        cout << "Erreur : equipement definitivement hors service !"
             << endl;

        return;
    }

    etat = nouvelEtat;

    cout << "Etat modifie avec succes." << endl;
}

// ==========================================
// 10. Affichage des informations
// ==========================================

void Equipement::afficherInfos() const {

    cout << "-----------------------------" << endl;
    cout << "ID : " << id << endl;
    cout << "Numero de serie : " << numeroSerie << endl;
    cout << "Marque : " << marque << endl;
    cout << "Modele : " << modele << endl;
    cout << "Annee : " << anneeAcquisition << endl;
    cout << "Prix d'achat : " << prixAchat << endl;
    cout << "Etat : " << etatToString(etat) << endl;
    cout << "-----------------------------" << endl;
}
