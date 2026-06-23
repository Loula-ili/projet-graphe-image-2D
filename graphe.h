#ifndef GRAPHE_H
#define GRAPHE_H

#include <vector>
#include <queue>
#include <iostream>
#include <limits>


struct Position {
    unsigned i, j;
};

struct Pixel {
    int index;
    int distance;

    Pixel(int idx, int dist) : index(idx), distance(dist) {}

    // Comparaison pour la file de priorité
    bool operator<(const Pixel& autre) const {
        return distance > autre.distance; 
    }
};


struct Sommet {
    unsigned intensite;
    std::vector<Position> voisins;
};

struct NoeudDijkstra {
    Position position;
    Position precedent;
    unsigned distance;

    // Comparaison des nœuds par distance
    bool operator<(const NoeudDijkstra& autre) const {
        return distance > autre.distance;  
    }
};

class Graphe {
public:
    void initialiserGraphe(unsigned int largeur, unsigned int hauteur);
    void definirSommet(unsigned i, unsigned j, unsigned valeur);
    Sommet obtenirSommet(unsigned i, unsigned j) const;
    void lireFichierPGM(const char* nomFichier); 
    int convertir2DEn1D(int x, int y) const; 
    std::vector<int> convertir1DEn2D(int index) const; 

    void afficherVoisins(int index) const;

    void initialiserVoisins();
    void dijkstra();
    void appliquerDegrade() ; 
    void sauvegarderDansFichier(const std::string& nomFichier); 
    void dessinerGraphe() const;
    void dessinerCarteDijkstra() const;
    void eliminerDegrade() ;
    Graphe unionImageDistance(const Graphe& autre) const ;

private:
    unsigned int largeur, hauteur;
    std::vector<Sommet> grille; 
    std::vector<NoeudDijkstra> carte_dijkstra;
};

#endif 
