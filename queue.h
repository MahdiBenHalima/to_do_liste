#ifndef QUEUE_H_INCLUDED
#define QUEUE_H_INCLUDED
#include"task.h"
typedef struct File
{
    Tache tache ;
    struct File *suivant;
}File;
void initialiserFile(File **f);
void enfiler (File **f,Tache t);
int defiler(File **f, Tache *t);
int FileEstVide(const File *f);
void afficherFile(const File *f);
void libererFile(File **f);
int chargerTachesDepuisFichier(File **f, const char *nomFichier);
int sauvegarderTachesDansFichier(const File *f, const char *nomFichier);

#endif // QUEUE_H_INCLUDED
