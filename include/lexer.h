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

/*
 * Rôle : vérifier si un mot est un nombre valide.
 * Paramètre : mot, la chaîne de caractères à vérifier.
 * Retour : 1 si le mot est un nombre valide, 0 sinon.
 */

int  est_nombre(const char mot []);
/* Vérifie si un mot est un opérateur relationnel.
   Paramètre : mot, la chaîne de caractères à vérifier.
   Retour : 1 si c'est un opérateur valide, 0 sinon. */
int est_operateur(const char mot[]);

/*
 * Rôle : déterminer la catégorie lexicale d'un mot.
 * Paramètre : mot, la chaîne de caractères à analyser.
 * Retour : le type du token correspondant, ou T_ERREUR
 *          si le mot n'appartient à aucune catégorie.
 */
TypeToken Analyser_lex(const char mot[]);
#endif