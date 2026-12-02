#include<stdio.h>
#include<stdlib.h>
#include"stack.h"
void empiler(Pile **sommet,Tache t)
{
    Pile *nouveau = (Pile*)malloc(sizeof(Pile));
    if (!nouveau)
    {
        printf("Erreur d'allocation memoire\n");
        return;
    }
    nouveau->tache = t;
    nouveau->suivant=*sommet;
    *sommet =nouveau;
}
int depiler (Pile **sommet,Tache *t) //ncopie tache depile fel varible li paseha utilisateur
{
    Pile *asupp = *sommet;
    if(*sommet==NULL)
    {
        return 0;
    }
    else
    {
        *t = asupp->tache;
        *sommet = asupp ->suivant;
        free(asupp);
        return 1;
    }

}
int pileEstVide(const Pile *sommet)
{
    return (sommet ==NULL);
}
void afficherPile(const Pile *sommet)
{
    const Pile *parcours =sommet;
    while(parcours !=NULL)
    {
        printf("Titre : %s\n", parcours->tache.titre);
        printf("Description : %s\n", parcours->tache.description);
        printf("Date : %s\n", parcours->tache.date_limite);
        printf("Priorite : %d\n", parcours->tache.priorite);
        printf("-----------------------------\n");
        parcours = parcours ->suivant;
    }
}
void libererPile(Pile **sommet)
{
    Pile * parcours = *sommet;
    Pile *asupp=*sommet;
    while(parcours != NULL)
    {
        asupp = parcours;
        parcours=parcours ->suivant;
        free(asupp);
    }
    *sommet =NULL;

}


