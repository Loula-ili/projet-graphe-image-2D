#include "graphe.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>

// Initialisation de la grille
void Graphe::initialiserGraphe(unsigned largeur, unsigned hauteur) {
    this->largeur = largeur;
    this->hauteur = hauteur;
    grille.resize(largeur * hauteur);
}

// Définir l'intensité d'un pixel
void Graphe::definirSommet(unsigned i, unsigned j, unsigned valeur) {
    if (i < hauteur && j < largeur) {
        grille[convertir2DEn1D(i, j)].intensite = valeur;
    }
}

// Obtenir un pixel
Sommet Graphe::obtenirSommet(unsigned i, unsigned j) const {
    return grille[convertir2DEn1D(i, j)];
}

// Convertir coordonnées 2D en index 1D
int Graphe::convertir2DEn1D(int x, int y) const {
    return x * largeur + y;
}

// Convertir index 1D en coordonnées 2D
std::vector<int> Graphe::convertir1DEn2D(int index) const {
    return {static_cast<int>(index / largeur), static_cast<int>(index % largeur)};
}

// Initialiser les voisins pour chaque pixel
void Graphe::initialiserVoisins() {
    for (unsigned i = 0; i < hauteur; ++i) {
        for (unsigned j = 0; j < largeur; ++j) {
            Position actuel = {i, j};
            Sommet& sommet = grille[convertir2DEn1D(i, j)];
            sommet.voisins.clear();

            // Vérifier les 4 voisins (haut, bas, gauche, droite)
            if (i > 0) sommet.voisins.push_back({i - 1, j}); 
            if (i < hauteur - 1) sommet.voisins.push_back({i + 1, j}); 
            if (j > 0) sommet.voisins.push_back({i, j - 1}); 
            if (j < largeur - 1) sommet.voisins.push_back({i, j + 1}); 
        }
    }
}

// Afficher les voisins d'un pixel
void Graphe::afficherVoisins(int index) const {
    auto coords = convertir1DEn2D(index);
    unsigned i = coords[0], j = coords[1];
    const Sommet& sommet = grille[index];

    std::cout << "Voisins du pixel (" << i << ", " << j << ") : ";
    for (const auto& pos : sommet.voisins) {
        std::cout << "(" << pos.i << ", " << pos.j << ") ";
    }
    std::cout << std::endl;
}

// Lecture d'un fichier PGM
void Graphe::lireFichierPGM(const char* nomFichier) {
    std::ifstream fichier(nomFichier);
    if (!fichier.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir le fichier PGM.");
    }

    std::string ligne;
    std::getline(fichier, ligne); 
    if (ligne != "P2") {
        throw std::runtime_error("Format PGM non valide.");
    }

    // Ignorer les commentaires
    do {
        std::getline(fichier, ligne);
    } while (ligne[0] == '#'); 

    // Lire les dimensions
    std::istringstream dimensions(ligne);
    dimensions >> largeur >> hauteur;

    // Lire la valeur maximale 
    unsigned max_val;
    fichier >> max_val;

    // Initialiser la grille
    initialiserGraphe(largeur, hauteur);

    // Lire les intensités des pixels
    unsigned valeur;
    for (unsigned i = 0; i < hauteur; ++i) {
        for (unsigned j = 0; j < largeur; ++j) {
            fichier >> valeur;
            definirSommet(i, j, valeur);
        }
    }
}

// Sauvegarder dans un fichier
void Graphe::sauvegarderDansFichier(const std::string& nomFichier) {
    std::ofstream fichier(nomFichier);
    if (!fichier.is_open()) {
        throw std::runtime_error("Impossible de sauvegarder dans le fichier.");
    }

    fichier << "P2\n";
    fichier << largeur << " " << hauteur << "\n";
    fichier << "255\n";

    for (unsigned i = 0; i < hauteur; ++i) {
        for (unsigned j = 0; j < largeur; ++j) {
            fichier << obtenirSommet(i, j).intensite << " ";
        }
        fichier << "\n";
    }
}
//Algorithme de dijkstra
void Graphe::dijkstra() {
    // Trouver un pixel d'intensité 0
    unsigned S_i = 0, S_j = 0;
    bool pixelTrouve = false;

    for (unsigned i = 0; i < hauteur && !pixelTrouve; ++i) {
        for (unsigned j = 0; j < largeur; ++j) {
            if (obtenirSommet(i, j).intensite == 0) {
                S_i = i;
                S_j = j;
                pixelTrouve = true;
                break;
            }
        }
    }

    // Vérification si un pixel d'intensité 0 a été trouvé
    if (!pixelTrouve) {
        std::cerr << "Erreur : Aucun pixel d'intensité 0 trouvé dans la grille" << std::endl;
        return;
    }

    // Réinitialisation de la carte de Dijkstra
    carte_dijkstra.clear();
    carte_dijkstra.resize(largeur * hauteur, {{0, 0}, {0, 0}, std::numeric_limits<unsigned>::max()});

    // Initialisation : Pixel source
    unsigned sourceIdx = convertir2DEn1D(S_i, S_j);
    carte_dijkstra[sourceIdx] = {{S_i, S_j}, {S_i, S_j}, 0};

    // Tableau des couleurs  "0 = blanc, 1 = gris, 2 = noir" et distances 
    std::vector<int> couleur(largeur * hauteur, 0);  
    couleur[sourceIdx] = 1;  

    // File de priorité pour traiter les pixels
    std::priority_queue<NoeudDijkstra> filePriorite;
    filePriorite.push({{S_i, S_j}, {S_i, S_j}, 0});  

    while (!filePriorite.empty()) {
        NoeudDijkstra actuel = filePriorite.top();
        filePriorite.pop();

        int idxActuel = convertir2DEn1D(actuel.position.i, actuel.position.j);
        if (couleur[idxActuel] == 2) continue;  

        couleur[idxActuel] = 2;

        // Parcourir les voisins
        const auto& voisins = grille[idxActuel].voisins;
        for (const auto& voisin : voisins) {
            int idxVoisin = convertir2DEn1D(voisin.i, voisin.j);
            if (couleur[idxVoisin] != 2) {  

                // Calculer le coût de l'arête
                unsigned distance = actuel.distance + grille[idxVoisin].intensite;

                // Si la nouvelle distance est plus courte, on met à jour
                if (distance < carte_dijkstra[idxVoisin].distance) {
                    carte_dijkstra[idxVoisin].distance = distance;
                    carte_dijkstra[idxVoisin].precedent = actuel.position;
                   
                    filePriorite.push({voisin, actuel.position, distance});

                    
                    if (couleur[idxVoisin] == 0) {
                        couleur[idxVoisin] = 1;
                    }
                }
            }
        }
    }
}

// Appliquer le degradé autour de la forme noire
void Graphe::appliquerDegrade() {

    unsigned dist_max = 0;
    for (const auto& noeud : carte_dijkstra) {
        if (noeud.distance > dist_max) {
            dist_max = noeud.distance;
        }
    }

    // Mettre à jour les pixels avec un dégradé de gris en fonction de la distance
    for (unsigned i = 0; i < hauteur; ++i) {
        for (unsigned j = 0; j < largeur; ++j) {
            int idx = convertir2DEn1D(i, j);
            unsigned distance = carte_dijkstra[idx].distance;

            // Normaliser la distance pour obtenir une intensité de gris (0 à 255)
            unsigned intensite_gris = static_cast<unsigned>(255.0 * distance / dist_max);
            grille[idx].intensite = intensite_gris;
        }
    }
}




// Afficher la grille
void Graphe::dessinerGraphe() const {
    for (unsigned i = 0; i < hauteur; ++i) {
        for (unsigned j = 0; j < largeur; ++j) {
            std::cout << std::setw(3) << obtenirSommet(i, j).intensite << " ";
        }
        std::cout << std::endl;
    }
}

// Afficher la carte de Dijkstra
void Graphe::dessinerCarteDijkstra() const {
    for (unsigned i = 0; i < hauteur; ++i) {
        for (unsigned j = 0; j < largeur; ++j) {
            int idx = convertir2DEn1D(i, j);
            unsigned dist = carte_dijkstra[idx].distance;
            if (dist == std::numeric_limits<unsigned>::max()) {
                std::cout << "distance est infinie"; // Pixel inaccessible
            } else {
                std::cout << std::setw(3) << dist << " ";
            }
        }
        std::cout << std::endl;
    }
}

//Eliminer le degrader
void Graphe::eliminerDegrade() {
    for (auto& sommet : grille) {
        sommet.intensite = (sommet.intensite > 0) ? 255 : 0;
    }
}


//Faire l'union de deux images
Graphe Graphe::unionImageDistance(const Graphe& autre) const {
    if (largeur != autre.largeur || hauteur != autre.hauteur) {
        throw std::runtime_error("Les dimensions des images ne correspondent pas !");
    }

    Graphe resultat;
    resultat.initialiserGraphe(largeur, hauteur);

    for (unsigned i = 0; i < hauteur; ++i) {
        for (unsigned j = 0; j < largeur; ++j) {
            unsigned idx = convertir2DEn1D(i, j);
            resultat.grille[idx].intensite = std::min(
                grille[idx].intensite,
                autre.grille[idx].intensite
            );
        }
    }

    return resultat;
}

