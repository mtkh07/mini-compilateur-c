
#ifndef PARSER_H
#define PARSER_H
#include "liste.h"

/* Vérifie si le token courant correspond au token attendu.
   Paramètres : attendu (type recherché), message (message d'erreur).
   Retour : 1 si accepté, 0 sinon. */
int accepter(TypeToken attendu, const char *message);

/* Vérifie la syntaxe d'une déclaration.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void declaration();

/* Vérifie et analyse la partie des déclarations.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void declarations();

/* Vérifie la syntaxe d'une instruction Lire.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void lecture();

/* Vérifie la syntaxe d'une instruction Ecrire.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void ecriture();

/* Vérifie la syntaxe d'une condition composée de deux opérandes
   séparés par un opérateur relationnel.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void condition();

/* Analyse une instruction selon son type (Lire, Ecrire ou Si).
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void instruction();
void instructions();

/* Vérifie la structure générale du programme.
   Paramètres : aucun (utilise le pointeur global courant).
   Retour : aucun. */
void programme();

void afficher_erreur(int ligne, const char *message);

int Analyse_syntaxe(ListeTokens *L);

void reprendre_apres_erreur(void);

int indexer(char lettre);
#endif
