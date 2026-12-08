#include <stdio.h>
#include <stdlib.h>
#include "liste.h"

/* Pointeur vers le token actuellement analysé */
Token *courant = NULL;

/* Vérifie si le token courant correspond au token attendu.
   Paramètres : attendu (type recherché), message (message d'erreur).
   Retour : 1 si accepté, 0 sinon. */
int accepter(TypeToken attendu, const char *message)
{
    if (courant != NULL && courant->type == attendu)
    {
        courant = courant->suivant;
        return 1;
    }

    printf("%s\n", message);
    return 0;
}
/* Vérifie la syntaxe d'une déclaration.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void declaration()
{
    int ligne_debut;
    int ligne_fin;

    if (courant == NULL)
    {
        printf("Erreur : déclaration attendue\n");
        return;
    }

    ligne_debut = courant->ligne;

    if (!accepter(T_VARIABLE, "Erreur : 'Variable' attendu"))
        return;

    if (!accepter(T_IDENT, "Erreur : identificateur attendu"))
        return;

    if (!accepter(T_DEUX_POINTS, "Erreur : ':' attendu"))
        return;

    if (!accepter(T_TYPE, "Erreur : type attendu"))
        return;

    if (courant == NULL)
    {
        printf("Erreur : ';' attendu\n");
        return;
    }

    ligne_fin = courant->ligne;

    if (!accepter(T_PT_VIRGULE, "Erreur : ';' attendu"))
        return;

    if (ligne_debut != ligne_fin)
    {
        printf("Erreur : une seule déclaration par ligne\n");
    }
}


/* Vérifie et analyse la partie des déclarations.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void declarations()
{
    if (!accepter(T_DECLARATION, "Erreur : 'Declaration' attendu"))
    {
        return;
    }

    declaration();  //obligatoirement anayser une declaration

    while (courant != NULL && courant->type == T_VARIABLE)
    {
        declaration();
    }
}

/* Vérifie la syntaxe d'une instruction Lire.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void lecture()
{
    if (courant == NULL)
    {
        printf("Erreur : lecture attendue\n");
        return;
    }

    int ligne_debut = courant->ligne;

    if (!accepter(T_LIRE, "Erreur : 'Lire' attendu"))
        return;

    if (!accepter(T_PAR_OUV, "Erreur : parenthese ouvrante attendu"))
        return;


    if (!accepter(T_IDENT, "Erreur : identificateur attendu"))
        return;
    
    if(!accepter(T_PAR_FER,"Erreur : parenthese fermente attendu"))
        return;
    
    if (courant == NULL)
    {
        printf("Erreur : ';' attendue\n");
        return;
    }
    int ligne_fin = courant->ligne;

    if (!accepter(T_PT_VIRGULE, "Erreur : ';' attendu"))
        return;
    

    if (ligne_debut != ligne_fin)
    {
        printf("Erreur : une seule instruction par ligne\n");
    }
}

/* Vérifie la syntaxe d'une instruction Ecrire.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void ecriture()
{
    if (courant == NULL)
    {
        printf("Erreur : ecriture attendue\n");
        return;
    }

    int ligne_debut = courant->ligne;

    if (!accepter(T_ECRIRE, "Erreur : 'Ecrire' attendu"))
        return;

    if (!accepter(T_PAR_OUV, "Erreur : parenthese ouvrante attendu"))
        return;
    
    if (courant == NULL)
    {
        printf("Erreur :identificateur ou chaîne attendu\n");
        return;
    }

    
    if (courant->type == T_IDENT)
    {
        if (!accepter(T_IDENT, "Erreur : identificateur attendu"))
            return;
    }
    else if (courant->type == T_CHAINE)
    {
        if (!accepter(T_CHAINE, "Erreur : chaîne attendue"))
            return;
    }
    else
    {
        printf("Erreur : identificateur ou chaîne attendu\n");
        return;
    }
    
    if(!accepter(T_PAR_FER,"Erreur : parenthese fermente attendu"))
        return;
    
    if (courant == NULL)
    {
        printf("Erreur : ';' attendue\n");
        return;
    }
    int ligne_fin = courant->ligne;

    if (!accepter(T_PT_VIRGULE, "Erreur : ';' attendu"))
        return;
    

    if (ligne_debut != ligne_fin)
    {
        printf("Erreur : une seule instruction par ligne\n");
    }
}



