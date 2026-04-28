#ifndef TACHE_H_INCLUDED
#define TACHE_H_INCLUDED
typedef struct
{
    char titre [100];
    char description [250];
    char date_limite[11];
    int priorite;

}Tache;
void ajouterTaches(Tache **liste);
void afficherTaches(const Tache *liste);



#endif // TACHE_H_INCLUDED
