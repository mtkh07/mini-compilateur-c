#ifndef LISTE_H
#define LISTE_H

#include "token.h"   // pour TypeToken
#include "lecture.h" // pour TAILLE_MAX

/* Représente un token dans la liste chaînée. */
typedef struct Token {
    TypeToken type;
    char lexeme[TAILLE_MAX + 1]; /* texte du mot */
    int ligne;
    int colonne;
    struct Token *suivant;
} Token;



/* Représente la liste chaînée de tokens. */
typedef struct {
    Token *tete;
    Token *queue;
    int taille;
} ListeTokens;



/*
 * Rôle : initialiser une liste de tokens vide.
 * Paramètre : L, adresse de la liste à initialiser.
 * Retour : aucun.
 */
void initialiser_liste(ListeTokens *L);




/*
 * Rôle : insérer un nouveau token à la fin de la liste chaînée.
 * Paramètres :
 *   L   : pointeur vers la liste de tokens.
 *   t   : type du token à insérer.
 *   lex : lexème (texte) du token.
 *   lig : numéro de la ligne où se trouve le token.
 *   col : numéro de la colonne où se trouve le token.
 * Retour : aucun.
 */
void inserer_fin(ListeTokens*L , TypeToken t,const char *lex , int lig , int col);



/*
 * Rôle : convertir une catégorie de token en son nom sous forme de texte.
 * Paramètre : type, catégorie du token.
 * Retour : le nom de la catégorie sous forme de chaîne de caractères.
 */
const char *nom_token(TypeToken type) ;/* '*' indique que la fonction renvoie un pointeur vers une chaîne de caractères. */


/*
 * Rôle : libérer toute la mémoire occupée par les tokens de la liste.
 * Paramètre : L, pointeur vers la liste à libérer.
 * Retour : aucun.
 */
void liberer_liste(ListeTokens *L);


/*
 * Rôle : afficher tous les tokens de la liste.
 * Paramètre : L, pointeur constant vers la liste de tokens.
 * Retour : aucun.
 */
void afficher_liste(const ListeTokens*L);

#endif
