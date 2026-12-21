
#ifndef EQUIPEMENT_H
#define EQUIPEMENT_H

#include <string>

enum class EtatEquipement {
    EN_SERVICE,
    EN_MAINTENANCE,
    HORS_SERVICE
};

std::string etatToString(EtatEquipement etat);

class Equipement {

private:

    int id;
    std::string numeroSerie;
    std::string marque;
    std::string modele;
    int anneeAcquisition;
    double prixAchat;
    EtatEquipement etat;

    // Attributs statiques
    static int prochainId;
    static int nbEquipementsActifs;

public:

    // Constructeur parametre
    Equipement(const std::string& numeroSerie,
               const std::string& marque,
               const std::string& modele,
               int anneeAcquisition,
               double prixAchat);

    // Constructeur de copie
    Equipement(const Equipement& autre);

    // Interdire l'affectation entre objets
    Equipement& operator=(const Equipement&) = delete;

    // Destructeur
    virtual ~Equipement();

    // Methode statique
    static int getNbEquipementsActifs();

    // Getters
    int getId() const;
    std::string getNumeroSerie() const;
    std::string getMarque() const;
    std::string getModele() const;
    int getAnneeAcquisition() const;
    double getPrixAchat() const;
    EtatEquipement getEtat() const;

    // Setters
    void setNumeroSerie(const std::string& numeroSerie);
    void setPrixAchat(double prixAchat);

    // Methodes
    void changerEtat(EtatEquipement nouvelEtat);
    virtual void afficherInfos() const;
    virtual double calculerCoutMaintenance() const = 0;
	virtual std::string getCategorie() const = 0;
};

#endif
