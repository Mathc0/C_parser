// Cours Langage C - Parser un fichier CSV
// Copyright (c) 2026, Mathis CORCIA. All rights reserved.

#include <stdio.h>
#include <stdlib.h>
// J'utilise la bibliothèque string.h pour la fonction strstr qui compare deux chaînes de caractères
#include <string.h>
// J'utilise la bibliothèque stdbool.h pour pouvoir utiliser le type bool et les valeurs true et false
#include <stdbool.h>

// Déclaration de mes variables
FILE *fichier;
char nom_fichier[100];
char ligne[1000];
char valeur_recherchee[100];
bool valeur_trouvee = false;
int num_ligne;

// Fonctions pour les différentes options du menu
void afficher_brut() {
    // Affiche le contenu brut du fichier ligne par ligne
    while (fgets(ligne, sizeof(ligne), fichier)) {
        printf("%s", ligne);
    }
    rewind(fichier); // Remet le pointeur de fichier au début pour les autres options
}

void afficher_structure() {
    // Chaque cellule est séparée par un point-virgule j'utilise donc cette rêgle afin de définir quand revenir à la ligne suivante
    while (fgets(ligne, sizeof(ligne), fichier)) {
        for (int i = 0; ligne[i] != '\0'; i++) {
            if (ligne[i] == ';') {
                printf("\n");
            } else {
                printf("%c", ligne[i]);
            }
        }
    }
    rewind(fichier);
}

void rechercher_valeur() {
    // Permet de rechercher une valeur spécifique dans le fichier et d'afficher la ligne où elle se trouve
    printf("Entrez la valeur à rechercher : ");
    scanf("%s", valeur_recherchee);
    while (fgets(ligne, sizeof(ligne), fichier)) {
        if (strstr(ligne, valeur_recherchee) != NULL) {
            valeur_trouvee = true;
            printf("Valeur trouvée dans la ligne %d.\n", num_ligne + 1);
        }
        num_ligne++;
    }
    if (valeur_trouvee == false) {
        printf("Valeur non trouvée dans le fichier.\n");
    }
    // Réinitialise le compteur de ligne pour la prochaine recherche
    num_ligne = 0;
    rewind(fichier);
}

void changer_fichier() {
    fclose(fichier);
    printf("Entrez le nom du nouveau fichier CSV à parser : ");
    scanf("%s", nom_fichier);
    fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        exit(-1);
    } else {
        printf("Fichier ouvert avec succès.\n");
    }
}

// Fonction principale
int main() {
    printf("Entrez le nom du fichier CSV à parser : ");
    scanf("%s", nom_fichier);
    // J'ouvre le fichier en mode lecture
    fichier = fopen(nom_fichier, "r");
    // Je vérifie si le fichier a été ouvert correctement
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return -1;
    } else {
        printf("Fichier ouvert avec succès.\n");
        // Menu principal pour choisir l'action à effectuer sur le fichier
        int choix = 0;
        while (choix != 5) {
            printf("Que souhaitez-vous faire ?\n1. Afficher le contenu brut du fichier\n2. Afficher les données de manière structurée\n3. Rechercher une valeur spécifique\n4. Changer de fichier\n5. Quitter\n");
            scanf("%d", &choix);
            switch (choix) {
                case 1: afficher_brut();      break;
                case 2: afficher_structure(); break;
                case 3: rechercher_valeur();  break;
                case 4: changer_fichier();    break;
                case 5: fclose(fichier); printf("Aurevoir !\n"); break;
                default: printf("Choix invalide. Veuillez réessayer.\n"); break;
            }
        }
    }
}