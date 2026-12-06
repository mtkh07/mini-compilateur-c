#ifndef PERSER_H
#define PERSER_H
#include "liste.h"

/* Vérifie si le token courant correspond au token attendu.
   Paramètres : attendu (type recherché), message (message d'erreur).
   Retour : 1 si accepté, 0 sinon. */
int accepter(TypeToken attendu, const char *message);

#endif
