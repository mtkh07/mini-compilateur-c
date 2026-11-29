#ifndef LECTURE_H
#define LECTURE_H

#include <stdio.h>

#define TAILLE_MAX 10

/* Lit un mot ou un séparateur.
   Retour : longueur du mot, -1 en fin de fichier, -2 si mot trop long. */
int lire_mot(FILE *f, char mot[], int *ligne, int *colonne);

/* Ignore espaces, tabulations et retours à la ligne. */
void sauter_espaces(FILE *f, int *ligne, int *colonne);

#endif