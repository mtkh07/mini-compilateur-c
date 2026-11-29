#include <stdio.h>
#include "lecture.h"
#include "lexer.h"

int main(int argc, char *argv[])
{
    FILE *f;
    char mot[TAILLE_MAX + 1];
    int longueur;
    int num_ligne = 1;
    int num_colonne = 1;
    int ligne_debut;
    int colonne_debut;

    /* Ouvrir le fichier ou utiliser l'entrée standard. */
    if (argc > 1)
    {
        f = fopen(argv[1], "r");

        if (f == NULL)
        {
            printf("Erreur lors de l'ouverture du fichier.\n");
            return 1;
        }
    }
    else
    {
        f = stdin;
    }

    /* Lire les mots jusqu'à la fin du fichier. */
    while (1)
    {
        sauter_espaces(f, &num_ligne, &num_colonne);

        ligne_debut = num_ligne;
        colonne_debut = num_colonne;

        longueur = lire_mot(f, mot, &num_ligne, &num_colonne);

        if (longueur == -1){
            break;
        }else if (longueur == -2)
        {
                printf("Erreur : mot trop long, ligne %d, colonne %d\n",ligne_debut, colonne_debut);
                continue;
        }
        


        printf("L%d C%d : %s\n",
               ligne_debut, colonne_debut, mot);
    }

    if (f != stdin)
        fclose(f);
    
    printf("Test 1 : %d\n", recherche_dicho("Alors"));
    printf("Test 2 : %d\n", recherche_dicho("ALORS"));
    printf("Test 3 : %d\n", recherche_dicho("variable"));
    printf("Test 4 : %d\n", recherche_dicho("Bonjour"));
    printf("Test 5 : %d\n", recherche_dicho("Lire"));

    return 0;
}
