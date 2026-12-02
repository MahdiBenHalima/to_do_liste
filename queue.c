#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"

void initialiserFile(File **f)
{
    *f = NULL;
}

void enfiler(File **f, Tache t)
{
    File *nouveau = (File *)malloc(sizeof(File));

    if (!nouveau)
    {
        printf("Erreur d'allocation memoire\n");
        return;
    }

    nouveau->tache = t;
    nouveau->suivant = NULL;

    if (*f == NULL)
    {
        *f = nouveau;
    }
    else
    {
        File *parcours = *f;
        while (parcours->suivant != NULL)
        {
            parcours = parcours->suivant;
        }
        parcours->suivant = nouveau;
    }
}

int defiler(File **f, Tache *t)
{
    File *asupp = *f;

    if (*f == NULL)
        return 0;

    *t = asupp->tache;
    *f = asupp->suivant;
    free(asupp);
    return 1;
}

int FileEstVide(const File *f)
{
    return f == NULL;
}

void afficherFile(const File *f)
{
    const File *parcours = f;
    while (parcours != NULL)
    {
        printf("Titre : %s\n", parcours->tache.titre);
        printf("Description : %s\n", parcours->tache.description);
        printf("Date : %s\n", parcours->tache.date_limite);
        printf("Priorite : %d\n", parcours->tache.priorite);
        printf("-----------------------------\n");
        parcours = parcours->suivant;
    }
}

void libererFile(File **f)
{
    File *parcours = *f;
    File *asupp;

    while (parcours != NULL)
    {
        asupp = parcours;
        parcours = parcours->suivant;
        free(asupp);
    }

    *f = NULL;
}

int chargerTachesDepuisFichier(File **f, const char *nomFichier)
{
    FILE *fp = fopen(nomFichier, "r");
    if (!fp)
    {
        printf("Impossible d'ouvrir le fichier %s\n", nomFichier);
        return 0;
    }

    Tache t;
    char ligne[200];

    while (fgets(t.titre, sizeof(t.titre), fp) != NULL)
    {
        fgets(t.description, sizeof(t.description), fp);
        fgets(t.date_limite, sizeof(t.date_limite), fp);
        fgets(ligne, sizeof(ligne), fp);
        sscanf(ligne, "%d", &t.priorite);

        // Nettoyage des \n
        t.titre[strcspn(t.titre, "\n")] = '\0';
        t.description[strcspn(t.description, "\n")] = '\0';
        t.date_limite[strcspn(t.date_limite, "\n")] = '\0';

        enfiler(f, t);
    }

    fclose(fp);
    return 1;
}

int sauvegarderTachesDansFichier(const File *f, const char *nomFichier)
{
    FILE *fp = fopen(nomFichier, "w");
    if (!fp)
    {
        printf("Erreur d'ouverture du fichier %s\n", nomFichier);
        return 0;
    }

    const File *parcours = f;
    while (parcours != NULL)
    {
        fprintf(fp, "%s\n", parcours->tache.titre);
        fprintf(fp, "%s\n", parcours->tache.description);
        fprintf(fp, "%s\n", parcours->tache.date_limite);
        fprintf(fp, "%d\n", parcours->tache.priorite);
        parcours = parcours->suivant;
    }

    fclose(fp);
    return 1;
}
