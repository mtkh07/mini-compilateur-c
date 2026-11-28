#include <stdio.h>
#include <stdlib.h>
/*
 * Rôle : ouvrir un fichier et afficher son contenu caractère par caractère.
 * Paramètres : aucun.
 * Retour : 0 si tout se passe bien, 1 si l'ouverture échoue.
 */
int main(void)
{
    FILE *f;
    int c;

    f = fopen("text.txt", "r");

    if (f == NULL)
    {
        printf("Erreur lors de l'ouverture du fichier\n");
        return 1;
    }

    while ((c = fgetc(f)) != EOF)
    {
        putchar(c);
    }

    fclose(f);

    return 0;
}