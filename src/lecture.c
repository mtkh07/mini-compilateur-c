#include <stdio.h>
#define TAILLE_MAX 10

/*
 * Rôle : mettre à jour les compteurs de ligne et de colonne.
 * Paramètres : le caractère lu, les adresses des deux compteurs.
 * Retour : aucun.
 */
void avancer_position(int c, int *ligne, int *colonne)
{
    if (c == '\n')
    {
        (*ligne)++;
        *colonne = 1;
    }
    else
    {
        (*colonne)++;
    }
}

/*
 * Rôle : ignorer les espaces, tabulations et retours à la ligne.
 * Paramètres : le fichier et les adresses des compteurs.
 * Retour : aucun.
 */
void sauter_espaces(FILE *f, int *ligne, int *colonne)
{
    int c;

    while ((c = fgetc(f)) != EOF)
    {
        if (c == ' ' || c == '\t' || c == '\n')
        {
            avancer_position(c, ligne, colonne);
        }
        else
        {
            ungetc(c, f);
            return;
        }
    }
}

/*
 * Rôle : lire un mot ou un séparateur dans le fichier.
 * Paramètres : le fichier, le tableau du mot et les compteurs.
 * Retour : longueur du mot, ou -1 si la fin du fichier est atteinte.
 */
int lire_mot(FILE *f, char mot[], int *ligne, int *colonne)
{
    int c;
    int i = 0 , depassement=0;

    while ((c = fgetc(f)) != EOF)
    {
        /* Un espace termine le mot. */
        if (c == ' ' || c == '\t' || c == '\n')
        {
            avancer_position(c, ligne, colonne);

            if (i > 0)
                break;
        }
        /* Un séparateur constitue un mot à lui seul. */
        else if (c == '(' || c == ')' || c == ':' || c == ';')
        {
            if (i > 0)
            {
                ungetc(c, f);
                break;
            }

            mot[i] = (char)c;
            i++;
            avancer_position(c, ligne, colonne);
            break;
        }
        else
        {
            /* On conserve au maximum 10 caractères. */
            if (i < TAILLE_MAX)
            {
                mot[i] = (char)c;
                i++;
            }else
            {
                depassement = 1;
            }
            

            avancer_position(c, ligne, colonne);
        }
    }

    mot[i] = '\0';

    if (depassement)
    {
        return -2;
    }
    

    if (i == 0)
        return -1;

    return i;
}


