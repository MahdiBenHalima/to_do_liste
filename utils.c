#include <ctype.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"utils.h"


void enleverSautLigne(char* chaine)   //  chaine lezem toufa bel \0 mouch  \n bech yejmou les fontions mta3 string yemchiw mrigel
{
    for(size_t i=0;i<strlen(chaine);i++)
    {
        if(chaine[i]=='\n')
        {
            chaine[i]='\0';
            break;
        }
    }
}


void chaineMinuscule(char* chaine)
{
    for(size_t i = 0 ;i<strlen(chaine);i++)
    {
        if((chaine[i]>=65) && (chaine[i] <=90))
            chaine[i]+=32;
    }
}



int dateValide(const char* date)
{
    if(strlen(date)!=10)
        return 0;
    if((date[2]!='/')||(date[5]!='/'))
        {
            return 0;
        }
    for(size_t i =0;i<strlen(date);i++)
        {
            if(i==2||i==5)
                continue;

            if (!isdigit(date[i]))
                return 0;
        }

    return 1;
}

int comparerDates(const char* d1, const char* d2)
{
    if (strlen(d1) != 10 || strlen(d2) != 10 || d1[2] != '/' || d1[5] != '/' || d2[2] != '/' || d2[5] != '/')
        return -2; // format invalide


    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit(d1[i]) || !isdigit(d2[i]))
            return -2; // caractère non numérique
    }

    int jour1  = (d1[0] - '0') * 10 + (d1[1] - '0');
    int mois1  = (d1[3] - '0') * 10 + (d1[4] - '0');
    int annee1 = (d1[6] - '0') * 1000 + (d1[7] - '0') * 100 + (d1[8] - '0') * 10 + (d1[9] - '0');

    int jour2  = (d2[0] - '0') * 10 + (d2[1] - '0');
    int mois2  = (d2[3] - '0') * 10 + (d2[4] - '0');
    int annee2 = (d2[6] - '0') * 1000 + (d2[7] - '0') * 100 + (d2[8] - '0') * 10 + (d2[9] - '0');

    if (annee1 > annee2)
        return 1;
    else if (annee1 < annee2)
        return -1;
    else {
        if (mois1 > mois2)
            return 1;
        else if (mois1 < mois2)
            return -1;
        else {
            if (jour1 > jour2)
                return 1;
            else if (jour1 < jour2)
                return -1;
            else
                return 0;
        }
    }
}

