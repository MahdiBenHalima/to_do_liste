#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"
#include "task.h"
#define FICHIER_SAUVEGARDE "tasks_storage.txt"

void lireChaine(char *buffer, int taille) {
    if (fgets(buffer, taille, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';  // Enl?ve \n
    }
}

int main() {
    File *maFile;
    initialiserFile(&maFile);
    chargerTachesDepuisFichier(&maFile, FICHIER_SAUVEGARDE);

    int choix;
    Tache t;

    do {
        printf("\n=== MENU ===\n");
        printf("1. Ajouter une tache\n");
        printf("2. Afficher les taches\n");
        printf("3. Supprimer une tache\n");
        printf("4. Sauvegarder et quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);
        getchar(); // Pour consommer le \n apr?s scanf

        switch (choix) {
            case 1:
                printf("Titre : ");
                lireChaine(t.titre, sizeof(t.titre));

                printf("Description : ");
                lireChaine(t.description, sizeof(t.description));

                printf("Date (JJ/MM/AAAA) : ");
                lireChaine(t.date_limite, sizeof(t.date_limite));

                printf("Priorite (entier) : ");
                scanf("%d", &t.priorite);
                getchar();

                enfiler(&maFile, t);
                printf(" Tache ajoutee.\n");
                break;

            case 2:
                printf("\n Liste des taches :\n");
                afficherFile(maFile);
                break;

            case 3:
                if (defiler(&maFile, &t)) {
                    printf(" Tache supprimee : %s\n", t.titre);
                } else {
                    printf(" La file est vide.\n");
                }
                break;

            case 4:
                sauvegarderTachesDansFichier(maFile, FICHIER_SAUVEGARDE);
                printf(" Sauvegarde effectuee. Au revoir !\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 4);

    libererFile(&maFile);
    return 0;
}
