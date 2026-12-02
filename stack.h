#ifndef STACK_H_INCLUDED
#define STACK_H_INCLUDED
#include "task.h"
typedef struct Pile {
    Tache tache;
    struct Pile* suivant;
} Pile;
void empiler(Pile **sommet,Tache t);
int depiler (Pile **sommet,Tache *t);
int pileEstVide(const Pile *sommet);
void afficherPile(const Pile *sommet);
void libererPile(Pile **sommet);



#endif // STACK_H_INCLUDED
