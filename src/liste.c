#include "liste.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


/*
 * Rôle : initialiser une liste de tokens vide.
 * Paramètre : L, pointeur vers la liste à initialiser.
 * Retour : aucun.
 */
void initialiser_liste(ListeTokens *L) {
    L->tete = NULL;
    L->queue = NULL;
    L->taille = 0;
}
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
void inserer_fin(ListeTokens*L , TypeToken t,const char *lex , int lig , int col){
    Token *nouveau; 
    nouveau = malloc(sizeof(Token));
    if (nouveau == NULL)
    {
        printf("Erreur : allocation dynamique echouee\n");
        return;
    }
    nouveau->type = t;
    nouveau->ligne = lig;
    nouveau->colonne = col;
    strcpy(nouveau->lexeme , lex);
    nouveau->suivant = NULL;
    if (L->tete == NULL)
    {
        L->tete = nouveau;
        L->queue = nouveau;
    }else
    {
        L->queue->suivant = nouveau; 
        L->queue = nouveau;
    }
    L->taille ++;
}
/*
 * Rôle : convertir une catégorie de token en son nom sous forme de texte.
 * Paramètre : type, catégorie du token.
 * Retour : le nom de la catégorie sous forme de chaîne de caractères.
 */
const char *nom_token(TypeToken type) /* '*' indique que la fonction renvoie un pointeur vers une chaîne de caractères. */
{
    switch (type)
    {
        case T_DEBUT:        return "T_DEBUT";
        case T_FIN:          return "T_FIN";
        case T_DECLARATION:  return "T_DECLARATION";
        case T_VARIABLE:     return "T_VARIABLE";
        case T_SI:           return "T_SI";
        case T_ALORS:        return "T_ALORS";
        case T_SINON:        return "T_SINON";
        case T_FINSI:        return "T_FINSI";
        case T_LIRE:         return "T_LIRE";
        case T_ECRIRE:       return "T_ECRIRE";
        case T_TYPE:         return "T_TYPE";
        case T_IDENT:        return "T_IDENT";
        case T_NOMBRE:       return "T_NOMBRE";
        case T_CHAINE:       return "T_CHAINE";
        case T_OPREL:        return "T_OPREL";
        case T_PAR_OUV:      return "T_PAR_OUV";
        case T_PAR_FER:      return "T_PAR_FER";
        case T_DEUX_POINTS:  return "T_DEUX_POINTS";
        case T_PT_VIRGULE:   return "T_PT_VIRGULE";
        case T_ERREUR:       return "T_ERREUR";
        case T_EOF:          return "T_EOF";
        default:             return "INCONNU";
    }
}
/*
 * Rôle : afficher tous les tokens de la liste.
 * Paramètre : L, pointeur constant vers la liste de tokens.
 * Retour : aucun.
 */
void afficher_liste(const ListeTokens*L){
    Token*current = L->tete;
    while (current != NULL)
    {
        printf("ligne: %d / colonne : %d / categorie : %s / lexeme: %s \n",current->ligne,current->colonne,nom_token(current->type),current->lexeme);
        current = current->suivant;
    }  
}


/*
 * Rôle : libérer toute la mémoire occupée par les tokens de la liste.
 * Paramètre : L, pointeur vers la liste à libérer.
 * Retour : aucun.
 */
void liberer_liste(ListeTokens *L){
    Token *current;
    Token *current_2;
    current = L->tete;  // Commencer par le premier token.
    while (current != NULL)
    {
        current_2 = current->suivant;  // Sauvegarder le token suivant.
        free(current);                 // Libérer le token actuel.
        current = current_2;           // Passer au token suivant.
    }

    // Réinitialiser la liste pour qu'elle soit vide.
    L->tete = NULL;
    L->queue = NULL;
    L->taille = 0;
}

