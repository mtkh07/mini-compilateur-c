#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include "liste.h"

/* Pointeur vers le token actuellement analysé */
Token *courant = NULL;
/* nombre derreurs en tant que variable globale pour quelle etre utilisé dans tout le code */
int nombre_erreurs = 0;


/* Affiche une erreur syntaxique avec le numéro de ligne.
   Paramètres : ligne (numéro de ligne), message (description de l'erreur).
   Retour : aucun. */
void afficher_erreur(int ligne, const char *message)
{
    printf("Erreur syntaxique [ligne %d] : %s\n", ligne, message);
    nombre_erreurs++;
}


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

    if (courant != NULL)
    {
        afficher_erreur(courant->ligne, message);
    }
    else
    {
        afficher_erreur(0, message);
    }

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

/* Vérifie la syntaxe d'une condition composée de deux opérandes
   séparés par un opérateur relationnel.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void condition()
{
    if (courant == NULL)
    {
        printf("Erreur : opérande attendu\n");
        return;
    }

    if (courant->type == T_IDENT)
    {
        if (!accepter(T_IDENT, "Erreur : identificateur attendu"))
            return;
    }
    else if (courant->type == T_NOMBRE)
    {
        if (!accepter(T_NOMBRE, "Erreur : nombre attendu"))
            return;
    }
    else
    {
        printf("Erreur : identificateur ou nombre attendu\n");
        return;
    }

    if (!accepter(T_OPREL, "Erreur : Operateur attendu"))
        return;
    
    if (courant == NULL)
    {
        printf("Erreur : opérande attendu\n");
        return;
    }

    if (courant->type == T_IDENT)
    {
        if (!accepter(T_IDENT, "Erreur : identificateur attendu"))
            return;
    }
    else if (courant->type == T_NOMBRE)
    {
        if (!accepter(T_NOMBRE, "Erreur : nombre attendu"))
            return;
    }
    else
    {
        printf("Erreur : identificateur ou nombre attendu\n");
        return;
    }
}

void selection(){
    if (!accepter(T_SI, "Erreur : 'SI' attendu"))
        return;
    if (!accepter(T_PAR_OUV, "Erreur : Parenthese ouvrante attendu"))
        return;
    condition();
    if (!accepter(T_PAR_FER, "Erreur : Parenthese fermante attendu"))
        return;
    if (!accepter(T_ALORS, "Erreur : 'Alors' attendu"))
        return;
    instructions();
    if (courant != NULL && courant->type == T_SINON)
    {
        if (!accepter(T_SINON, "Erreur : 'SINON' attendu"))
            return;
        instructions();
    }
    if (!accepter(T_FINSI, "Erreur : 'FINSI' attendu"))
            return;
}

/* Analyse une instruction selon son type (Lire, Ecrire ou Si).
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void instruction(){
    if (courant != NULL && courant->type == T_LIRE)
    {
        lecture();
    }else if (courant != NULL && courant->type == T_ECRIRE)
    {
        ecriture();
    }else if (courant != NULL && courant->type == T_SI)
    {
        selection();
    }else
    {
        printf("Erreur:instruction attendu\n");
    }
}

/* Analyse une ou plusieurs instructions successives.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void instructions()
{
    instruction();

    while (courant != NULL &&
           (courant->type == T_LIRE ||
            courant->type == T_ECRIRE ||
            courant->type == T_SI))
    {
        instruction();
    }
}


/* Vérifie la structure générale du programme.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void programme(){
    if (!accepter(T_DEBUT, "Erreur : 'Debut' attendu"))
        return;
    declarations();
    instructions();
    if (!accepter(T_FIN, "Erreur : 'Fin' attendu"))
        return;
}

/* Lance l'analyse syntaxique du programme.
   Paramètres : L (adresse de la liste des tokens).
   Retour : nombre d'erreurs syntaxiques détectées. */
int Analyse_syntaxe(ListeTokens *L)
{
    /* Réinitialiser le compteur d'erreurs */
    nombre_erreurs = 0;

    if (L == NULL)
    {
        return 0;
    }

    courant = L->tete;

    /* Analyser la structure générale du programme */
    programme();

    /* Vérifier qu'il ne reste aucun token après Fin */
    if (courant != NULL)
    {
        printf("Erreur : tokens inattendus après 'Fin'\n");
        nombre_erreurs++;
    }

    /* Retourner le nombre d'erreurs détectées */
    return nombre_erreurs;
}



