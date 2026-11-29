#ifndef LEXER_H
#define LEXER_H
#include "token.h"

/* Recherche dichotomique d'un mot-clé.
   Paramètre : mot, chaîne à rechercher.
   Retour : 1 si le mot est un mot-clé, 0 sinon. */
int recherche_dicho(const char mot[]);

#endif