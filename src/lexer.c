#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lecture.h"
#include "lexer.h"

const char mot_cle[10][12] = {"Alors",
"Debut",
"Declaration",
"Ecrire",
"Fin",
"Finsi",
"Lire",
"Si",
"Sinon",
"Variable"};
void min(char mot[])
{
    int i = 0;
    while (mot[i] != '\0')
    {
        mot[i] = (char)tolower((unsigned char)mot[i]);
        i++;
    }
}


int recherche_dicho(const char mot[]){
    int debut=0;
    int fin=9;
    int milieu,result;
    char mot1[12];
    char mot2[12];
    while (debut<=fin)
    {
        milieu=(debut+fin)/2;
        strcpy(mot1, mot_cle[milieu]);
        strcpy(mot2, mot);
        min(mot1);
        min(mot2);
        result = strcmp(mot1, mot2);
        if (result == 0)
        {
            return 1;
        }else if (result < 0)
        {
            debut=milieu+1;
        }else{
            fin=milieu-1;
        }
    }
    return 0;
}
/*
 * Rôle : vérifier si un mot est un identificateur valide.
 * Paramètre : mot, la chaîne de caractères à vérifier.
 * Retour : 1 si le mot est un identificateur valide, 0 sinon.
 */

int est_identificateur(const char mot[]){
    if(strlen(mot)==1 && isalpha((unsigned char)mot[0])){
        return 1;
    }else
    {
        return 0;
    }
}