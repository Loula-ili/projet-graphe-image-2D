**Projet Graphe d'une image 2D**

Réalisé par **Benaoudia Ilicia** (p2312407) et **AIT KACI ARAB Kahina** (p2310256)

Ce projet permet de manipuler des images au format PGM en appliquant divers traitements à l'aide d'un graphe de pixels. 
Le programme offre les fonctionnalités suivantes :

    Ajouter un dégradé à une image : Applique un dégradé sur une image PGM en utilisant un algorithme de Dijkstra pour déterminer les distances entre les pixels et modifier leur intensité en fonction de ces distances.

    Supprimer un dégradé d'une image : Réinitialise l'intensité des pixels de l'image à une valeur de base (0 ou 255) pour supprimer le dégradé.

    Faire l'union de deux images : Combine deux images PGM en fonction des distances entre les pixels de chaque image.


**Pour compiler le projet, vous pouvez utiliser la commande suivante dans votre terminal :**

make

Cela générera un fichier exécutable nommé "main".

**Lancer le programme : Exécutez le programme compilé :**

    ./main

**Description des fichiers**

    main.cpp : Contient la fonction principale et l'interface utilisateur avec le menu.
    graphe.h : Déclaration de la classe Graphe, qui représente l'image et les opérations liées au graphe de pixels.
    graphe.cpp : Implémentation des méthodes de la classe Graphe, y compris celles pour lire, traiter et sauvegarder les images, ainsi que l'algorithme de Dijkstra pour le traitement des dégradés.

**Structure de l'image PGM**

P2   format (P2)
4 4  Largeur et hauteur
255  intensité maximale
0 255 0 255  des valeurs des intensités de pixels 
255 0 255 0
0 255 0 255
255 0 255 0


**Menu interactif : Une fois le programme lancé, un menu s'affiche avec les options suivantes :**
        Ajouter un dégradé à une image
        Supprimer un dégradé d'une image
        Faire l'union de deux images
        Quitter



**Ajouter un dégradé**

    Sélectionner l'option "1. Ajouter un dégradé à une image".
    Entrer le nom du fichier image PGM à traiter.
    Entrer un nom de fichier pour sauvegarder l'image modifiée.
    L'image sera modifiée en fonction des distances calculées par l'algorithme de Dijkstra et sauvegardée sous le nom spécifié.

**Supprimer un dégradé**

    Sélectionner l'option "2. Supprimer le dégradé d'une image".
    Entrer le nom du fichier image PGM à traiter.
    Entrer un nom de fichier pour sauvegarder l'image réinitialisée.
    L'image sera réinitialisée en niveaux de gris uniformes et sauvegardée sous le nom spécifié.

**Union de deux images**

    Sélectionner l'option "3. Faire l'union de deux images".
    Entrer les noms des deux fichiers image PGM à combiner.
    Entrer un nom de fichier pour sauvegarder l'image résultante de l'union.
    L'image résultante de l'union sera sauvegardée sous le nom spécifié.

