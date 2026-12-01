#ifndef LEXER_H
#define LEXER_H
#include "token.h"

/* Recherche dichotomique d'un mot-clé.
   Paramètre : mot, chaîne à rechercher.
   Retour : 1 si le mot est un mot-clé, 0 sinon. */
int recherche_dicho(const char mot[]);

/*
 * Rôle : vérifier si un mot est un identificateur valide.
 * Paramètre : mot, la chaîne de caractères à vérifier.
 * Retour : 1 si le mot est un identificateur valide, 0 sinon.
 */
int est_identificateur(const char mot[]);

#endif