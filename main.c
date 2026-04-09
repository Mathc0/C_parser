#include <stdio.h>
#include <stdlib.h>

void main() {
    FILE *fichier;
    char nom_fichier[100];
    printf("Entrez le nom du fichier CSV à parser");
    scanf("%s", nom_fichier);

    fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return 0;
    }
    else {
        printf("Fichier ouvert avec succès.\n");
        int choix = 0;
        while (choix != 4)
        {
            printf("Que souhaitez-vous faire ?\n1. Afficher le contenu brut du fichier\n2. Afficher les données de manière structurée\n3. Rechercher une valeur spécifique\n4. Quitter\n");
        scanf("%d", &choix);
        switch (choix) {
            case 1:
            case 2:
            case 3:
            case 4:
                printf("Aurevoir !\n");
                break;
            default:
                printf("Choix invalide. Veuillez réessayer.\n");
                break;}
        }

    }
}