#include <iostream>
#include <fstream>
#include <string>
#include "graphe.h"

void afficherMenu() {
    std::cout << "\n=== Menu ===" << std::endl;
    std::cout << "1. Ajouter un dégradé à une image" << std::endl;
    std::cout << "2. Supprimer le dégradé d'une image" << std::endl;
    std::cout << "3. Faire l'union de deux images" << std::endl;
    std::cout << "0. Quitter" << std::endl;
    std::cout << "Votre choix : ";
}

void proposerAffichage(Graphe &graphe) {
    char reponse;
    std::cout << "Voulez-vous afficher la grille ? (o/n) : ";
    std::cin >> reponse;
    if (reponse == 'o' || reponse == 'O') {
        graphe.dessinerGraphe();
    }

    std::cout << "Voulez-vous afficher la carte de Dijkstra ? (o/n) : ";
    std::cin >> reponse;
    if (reponse == 'o' || reponse == 'O') {
        graphe.dessinerCarteDijkstra();
    }
}

int main() {
    int choix = -1;

    while (choix != 0) {
        afficherMenu();
        std::cin >> choix;
	
        if (choix == 1) {
       	    // Ajouter un dégradé
            std::string nomFichierEntree, nomFichierSortie;
            std::cout << "Entrez le nom du fichier image (PGM) : ";
            std::cin >> nomFichierEntree;

            Graphe graphe;
            graphe.lireFichierPGM(nomFichierEntree.c_str());
            graphe.initialiserVoisins();

            graphe.dijkstra();
            graphe.appliquerDegrade();

            std::cout << "Entrez le nom du fichier de sortie (PGM) : ";
            std::cin >> nomFichierSortie;

            graphe.sauvegarderDansFichier(nomFichierSortie.c_str());

            std::cout << "Dégradé ajouté et sauvegardé dans '" << nomFichierSortie << "'.\n";
            proposerAffichage(graphe);
	  
        } else if (choix == 2) {
            // Supprimer le dégradé
            std::string nomFichierEntree, nomFichierSortie;
            std::cout << "Entrez le nom du fichier image (PGM) : ";
            std::cin >> nomFichierEntree;

            Graphe graphe;
            graphe.lireFichierPGM(nomFichierEntree.c_str());

            graphe.eliminerDegrade();

            std::cout << "Entrez le nom du fichier de sortie (PGM) : ";
            std::cin >> nomFichierSortie;

            graphe.sauvegarderDansFichier(nomFichierSortie.c_str());

            std::cout << "Dégradé supprimé et image sauvegardée dans '" << nomFichierSortie << "'.\n";

        } else if (choix == 3) {
            // Faire l'union de deux images
            std::string fichier1, fichier2, nomFichierSortie;
            std::cout << "Entrez le nom du premier fichier image (PGM) : ";
            std::cin >> fichier1;
            std::cout << "Entrez le nom du deuxième fichier image (PGM) : ";
            std::cin >> fichier2;

            Graphe graphe1, graphe2;
            graphe1.lireFichierPGM(fichier1.c_str());
            graphe2.lireFichierPGM(fichier2.c_str());

            Graphe resultat = graphe1.unionImageDistance(graphe2);

            std::cout << "Entrez le nom du fichier de sortie (PGM) : ";
            std::cin >> nomFichierSortie;

            resultat.sauvegarderDansFichier(nomFichierSortie.c_str());

            std::cout << "Union des images réalisée et sauvegardée dans '" << nomFichierSortie << "'.\n";

        } else if (choix == 0) {
            std::cout << "Le programme s'arrête ici, mais les pixels continuent de briller !" << std::endl;
        } else {
            std::cout << "Choix invalide. Veuillez réessayer.\n";
        }
    }

    return 0;
}

