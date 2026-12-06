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