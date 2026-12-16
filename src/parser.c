#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include "liste.h"

/* Pointeur vers le token actuellement analysé */
Token *courant = NULL;
/* nombre derreurs en tant que variable globale pour quelle etre utilisé dans tout le code */
int nombre_erreurs = 0;
/*stocker les variables déclarées dans le programme*/
int table_symboles[52] = {0}; /*initialiser à zero*/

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
        if (attendu == T_FINSI)
        {
            char texte[TAILLE_MAX + 100];
            sprintf(texte, "'Finsi' attendu, trouve '%s'", courant->lexeme);
            afficher_erreur(courant->ligne, texte);
        }
        else
        {
            afficher_erreur(courant->ligne, message);
        }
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
        afficher_erreur(0, "declaration attendue");
        return;
    }

    ligne_debut = courant->ligne;

    if (!accepter(T_VARIABLE, "'Variable' attendu"))
        return;
    
    char lettre = courant->lexeme[0];
    int indice;

    if (!accepter(T_IDENT, "identificateur attendu")){
        return;
    }else
    {
        indice=indexer(lettre);
        if(table_symboles[indice]==1){
            afficher_erreur(ligne_debut, "double declaration detectee");
        }else{
            table_symboles[indice] = 1;
        }
    }
    

    if (!accepter(T_DEUX_POINTS, "':' attendu"))
        return;

    if (!accepter(T_TYPE, "type attendu"))
        return;

    if (courant == NULL)
    {
        afficher_erreur(ligne_debut, "';' attendu");
        return;
    }

    ligne_fin = courant->ligne;

    if (!accepter(T_PT_VIRGULE, "';' attendu"))
        return;

    if (ligne_debut != ligne_fin)
    {
        afficher_erreur(ligne_debut, "une seule declaration par ligne");
    }
}


/* Vérifie et analyse la partie des déclarations.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void declarations()
{
    if (!accepter(T_DECLARATION, "'Declaration' attendu"))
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
        afficher_erreur(0, "lecture attendue");
        return;
    }

    int ligne_debut = courant->ligne;

    if (!accepter(T_LIRE, "'Lire' attendu"))
        return;

    if (!accepter(T_PAR_OUV, "'(' attendu"))
        return;


    char lettre = courant->lexeme[0];
    int indice = indexer(lettre);

    if (!accepter(T_IDENT, "identificateur attendu"))
        return;

    if (table_symboles[indice] == 0)
    {
        afficher_erreur(ligne_debut, "variable utilisee mais non declaree");
    }
    
    if(!accepter(T_PAR_FER,"')' attendu"))
        return;
    
    if (courant == NULL)
    {
        afficher_erreur(ligne_debut, "';' attendu");
        return;
    }
    int ligne_fin = courant->ligne;

    if (!accepter(T_PT_VIRGULE, "';' attendu"))
        return;
    

    if (ligne_debut != ligne_fin)
    {
        afficher_erreur(ligne_debut, "une seule instruction par ligne");
    }
}

/* Vérifie la syntaxe d'une instruction Ecrire.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void ecriture()
{
    if (courant == NULL)
    {
        afficher_erreur(0, "ecriture attendue");
        return;
    }

    int ligne_debut = courant->ligne;

    if (!accepter(T_ECRIRE, "'Ecrire' attendu"))
        return;

    if (!accepter(T_PAR_OUV, "'(' attendu"))
        return;
    
    if (courant == NULL)
    {
        afficher_erreur(ligne_debut, "identificateur ou chaine attendu");
        return;
    }

    
    if (courant->type == T_IDENT)
    {
        char lettre = courant->lexeme[0];
        int indice = indexer(lettre);

        if (!accepter(T_IDENT, "identificateur attendu"))
            return;

        if (table_symboles[indice] == 0)
        {
            afficher_erreur(ligne_debut, "variable utilisee mais non declaree");
}
    }
    else if (courant->type == T_CHAINE)
    {
        if (!accepter(T_CHAINE, "chaine attendue"))
            return;
    }
    else
    {
        afficher_erreur(courant->ligne, "identificateur ou chaine attendu");
        return;
    }
    
    if(!accepter(T_PAR_FER,"')' attendu"))
        return;
    
    if (courant == NULL)
    {
        afficher_erreur(ligne_debut, "';' attendu");
        return;
    }
    int ligne_fin = courant->ligne;

    if (!accepter(T_PT_VIRGULE, "';' attendu"))
        return;
    

    if (ligne_debut != ligne_fin)
    {
        afficher_erreur(ligne_debut, "une seule instruction par ligne");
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
        afficher_erreur(0, "operande attendu");
        return;
    }

    if (courant->type == T_IDENT)
    {
        if (!accepter(T_IDENT, "identificateur attendu"))
            return;
    }
    else if (courant->type == T_NOMBRE)
    {
        if (!accepter(T_NOMBRE, "nombre attendu"))
            return;
    }
    else
    {
        afficher_erreur(courant->ligne, "identificateur ou nombre attendu");
        return;
    }

    if (!accepter(T_OPREL, "operateur relationnel attendu"))
        return;
    
    if (courant == NULL)
    {
        afficher_erreur(0, "operande attendu");
        return;
    }

    if (courant->type == T_IDENT)
    {
        if (!accepter(T_IDENT, "identificateur attendu"))
            return;
    }
    else if (courant->type == T_NOMBRE)
    {
        if (!accepter(T_NOMBRE, "Erreur : nombre attendu"))
            return;
    }
    else
    {
        afficher_erreur(courant->ligne, "identificateur ou nombre attendu");
        return;
    }
}

void selection(){
    if (!accepter(T_SI, "'Si' attendu"))
        return;
    if (!accepter(T_PAR_OUV, "'(' attendu"))
        return;
    condition();
    if (!accepter(T_PAR_FER, "')' attendu"))
        return;
    if (!accepter(T_ALORS, "'Alors' attendu"))
        return;
    instructions();
    if (courant != NULL && courant->type == T_SINON)
    {
        if (!accepter(T_SINON, "'Sinon' attendu"))
            return;
        instructions();
    }
    if (!accepter(T_FINSI, "'Finsi' attendu"))
            return;
}

/* Analyse une instruction et reprend après une erreur.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void instruction()
{
    int erreurs_avant = nombre_erreurs;

    if (courant != NULL && courant->type == T_LIRE)
    {
        lecture();
    }
    else if (courant != NULL && courant->type == T_ECRIRE)
    {
        ecriture();
    }
    else if (courant != NULL && courant->type == T_SI)
    {
        selection();
    }
    else
    {
        if (courant != NULL)
            afficher_erreur(courant->ligne, "instruction attendue");
        else
            afficher_erreur(0, "instruction attendue");
    }

    if (nombre_erreurs > erreurs_avant)
    {
        reprendre_apres_erreur();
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
    if (!accepter(T_DEBUT, "'Debut' attendu"))
        return;
    declarations();
    instructions();
    if (!accepter(T_FIN, "'Fin' attendu"))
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
        afficher_erreur(courant->ligne, "tokens inattendus apres 'Fin'");
    }

    /* Retourner le nombre d'erreurs détectées */
    return nombre_erreurs;
}

/* Reprend l'analyse après une erreur syntaxique.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void reprendre_apres_erreur()
{
    while (courant != NULL &&
           courant->type != T_PT_VIRGULE &&
           courant->type != T_LIRE &&
           courant->type != T_ECRIRE &&
           courant->type != T_SI &&
            courant->type != T_FIN)
    {
        courant = courant->suivant;
    }

    /* Si on trouve un point-virgule, on le dépasse. */
    if (courant != NULL && courant->type == T_PT_VIRGULE)
    {
        courant = courant->suivant;
    }
}


/*
 * Rôle : calculer l'indice d'une lettre dans la table des symboles de 52 cases.
 * Paramètre :
 *     lettre : caractère à convertir en indice.
 * Valeur de retour :
 *     Un indice entre 0 et 51 si le caractère est une lettre,
 *     ou -1 si le caractère n'est pas une lettre.
 */
int indexer(char lettre){
    int index;
    if (lettre>='A' && lettre <= 'Z')
    {
        index = lettre - 'A' + 26;
    }else if (lettre>='a' && lettre <= 'z')
    {
        index = lettre - 'a';
    }else
    {
        return -1;
    }
    

    return index;
}


