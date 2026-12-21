
#include <iostream>
#include <memory>
#include <stdexcept>

#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"
#include "EquipementReseau.h"

using namespace std;

// ==========================================
// Fonction d'affichage des statistiques
// ==========================================

void afficherStatistiques(const ParcInformatique& parc) {

    cout << "\n=== STATISTIQUES DU PARC ===" << endl;

    cout << "Cout total d'acquisition : "
         << parc.calculerCoutTotalAcquisition()
         << endl;

    cout << "Cout annuel de maintenance : "
         << parc.calculerCoutTotalMaintenance()
         << endl;

    cout << "Nombre d'equipements : "
         << Equipement::getNbEquipementsActifs()
         << endl;
}

// ==========================================
// Programme principal
// ==========================================

int main() {

    try {

        ParcInformatique parc;

        // ==================================
        // 1. Ajouter les six equipements
        // ==================================

        cout << "=== AJOUT DES EQUIPEMENTS ==="
             << endl;

        // Poste de travail 1

        parc.ajouterEquipement(
            make_unique<PosteTravail>(
                "PC001", "Dell", "Latitude",
                2024, 8000, "Windows 11", 16
            )
        );

        // Poste de travail 2

        parc.ajouterEquipement(
            make_unique<PosteTravail>(
                "PC002", "HP", "EliteBook",
                2025, 12000, "Ubuntu", 64
            )
        );

        // Serveur 1

        parc.ajouterEquipement(
            make_unique<Serveur>(
                "SRV001", "Dell", "PowerEdge",
                2024, 40000, 8, 4.0, false
            )
        );

        // Serveur 2

        parc.ajouterEquipement(
            make_unique<Serveur>(
                "SRV002", "HPE", "ProLiant",
                2025, 65000, 32, 8.0, true
            )
        );

        // Equipement reseau 1

        parc.ajouterEquipement(
            make_unique<EquipementReseau>(
                "NET001", "Cisco", "Catalyst 2960",
                2024, 10000, 24, 1.0,
                "192.168.10.1"
            )
        );

        // Equipement reseau 2

        parc.ajouterEquipement(
            make_unique<EquipementReseau>(
                "NET002", "Cisco", "Catalyst 9200",
                2025, 22000, 48, 10.0,
                "192.168.10.2"
            )
        );

        afficherStatistiques(parc);

        // ==================================
        // 2. Tester un numero de serie double
        // ==================================

        cout << "\n=== TEST DU DOUBLON ==="
             << endl;

        bool resultat = parc.ajouterEquipement(
            make_unique<PosteTravail>(
                "PC001", "Lenovo", "ThinkPad",
                2025, 9000, "Windows 11", 16
            )
        );

        if (!resultat) {
            cout << "Test reussi : doublon refuse."
                 << endl;
        } else {
            cout << "Test echoue : doublon accepte."
                 << endl;
        }

        // ==================================
        // 3. Affecter un utilisateur
        // ==================================

        cout << "\n=== AFFECTATION UTILISATEUR ==="
             << endl;

        Equipement* e = parc.rechercherParId(1);

        PosteTravail* poste =
            dynamic_cast<PosteTravail*>(e);

        if (poste != nullptr) {

            poste->affecterUtilisateur("Ahmed");

            cout << "Utilisateur affecte avec succes."
                 << endl;

            poste->afficherInfos();

        } else {

            cout << "Poste de travail introuvable."
                 << endl;
        }

        // ==================================
        // 4. Mise en maintenance du serveur
        // ==================================

        cout << "\n=== MISE EN MAINTENANCE ==="
             << endl;

        Equipement* serveur =
            parc.rechercherParId(3);

        if (serveur != nullptr) {

            serveur->changerEtat(
                EtatEquipement::EN_MAINTENANCE
            );
        }

        // ==================================
        // 5. Mise hors service du switch
        // ==================================

        cout << "\n=== MISE HORS SERVICE ==="
             << endl;

        Equipement* reseau =
            parc.rechercherParId(6);

        if (reseau != nullptr) {

            reseau->changerEtat(
                EtatEquipement::HORS_SERVICE
            );

            cout << "Maintenance du switch : "
                 << reseau->calculerCoutMaintenance()
                 << endl;

            if (reseau->calculerCoutMaintenance() == 0) {

                cout << "Test reussi : maintenance nulle."
                     << endl;
            }
        }

        // ==================================
        // 6. Recherche par numero de serie
        // ==================================

        cout << "\n=== RECHERCHE PAR SERIE ==="
             << endl;

        Equipement* trouve =
            parc.rechercherParNumeroSerie("SRV002");

        if (trouve != nullptr) {

            trouve->afficherInfos();

        } else {

            cout << "Equipement introuvable."
                 << endl;
        }

        // ==================================
        // 7. Afficher l'inventaire complet
        // ==================================

        parc.afficherInventaire();

        // ==================================
        // 8. Filtrer les equipements
        // ==================================

        cout << "\n=== EQUIPEMENTS EN SERVICE ==="
             << endl;

        parc.afficherParEtat(
            EtatEquipement::EN_SERVICE
        );

        // ==================================
        // 9. Statistiques avant suppression
        // ==================================

        afficherStatistiques(parc);

        // ==================================
        // 10. Supprimer le serveur ID 4
        // ==================================

        cout << "\n=== SUPPRESSION ID 4 ==="
             << endl;

        parc.supprimerEquipement(4);

        // ==================================
        // 11. Statistiques finales
        // ==================================

        afficherStatistiques(parc);

        cout << "\n=== FIN DU PROGRAMME ==="
             << endl;

    } catch (const exception& erreur) {

        cout << "Erreur : "
             << erreur.what()
             << endl;

        return 1;
    }

    cout << "\nNombre d'equipements restants en memoire : "
         << Equipement::getNbEquipementsActifs()
         << endl;

    return 0;
}
