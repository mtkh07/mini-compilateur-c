#include <stdio.h>
#include "lecture.h"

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
 * Retour : longueur du mot, -1 si fin du fichier, -2 si le mot dépasse 10 caractères.
 */
int lire_mot(FILE *f, char mot[], int *ligne, int *colonne)
{
    int c;
    int suivant;
    int i = 0, depassement = 0;
    int chaine_fermee = 0;

    while ((c = fgetc(f)) != EOF)
    {
                /* Lire une chaîne de caractères sans interpréter les commentaires. */
        if (c == '"')
        {
            if (i < TAILLE_MAX + 2)
                mot[i++] = (char)c;
            else
                depassement = 1;

            avancer_position(c, ligne, colonne);

            while ((c = fgetc(f)) != EOF)
            {
                avancer_position(c, ligne, colonne);

                /* Une chaîne ne peut pas continuer sur une autre ligne. */
                if (c == '\n')
                    break;

                if (i < TAILLE_MAX + 2)
                    mot[i++] = (char)c;
                else
                    depassement = 1;

                /* Le guillemet fermant termine la chaîne. */
                if (c == '"'){
                    chaine_fermee=1;
                    break;
                }
            }

            break;
        }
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

        /* Reconnaître les opérateurs relationnels. */
        else if (c == '<' || c == '>' || c == '=')
        {
            /* Si le mot contient déjà des caractères, on termine ce mot. */
            if (i > 0)
            {
                ungetc(c, f);  // Remet l'opérateur dans le fichier pour la prochaine lecture.
                break;         // Termine la lecture du mot actuel.
            }

            /* Commence un nouveau mot avec le premier caractère de l'opérateur. */
            mot[i++] = (char)c;
            avancer_position(c, ligne, colonne);

            /* Les opérateurs < et > peuvent avoir un deuxième caractère. */
            if (c == '<' || c == '>')
            {
                suivant = fgetc(f);  // Lit le caractère qui vient juste après.

                /* Vérifie si les deux caractères forment un opérateur connu. */
                if ((c == '<' && (suivant == '=' || suivant == '>')) ||
                    (c == '>' && suivant == '='))
                {
                    mot[i++] = (char)suivant;  // Ajoute le deuxième caractère.
                    avancer_position(suivant, ligne, colonne);
                }
                else if (suivant != EOF)
                {
                    ungetc(suivant, f);  // Le caractère ne fait pas partie de l'opérateur : on le remet.
                }
            }

            break;  // L'opérateur est terminé : on arrête la lecture.
        }else if (c == '/')
        {
            if (i>0)
            {
                ungetc(c,f);
                break;
            }
            suivant = fgetc(f);
            if (suivant == '*')
            {
                int prec = 0;
                avancer_position('/',ligne,colonne);
                avancer_position('*',ligne,colonne);
                /* Lire jusqu'à la fin du commentaire ou du fichier. */
                while ((c = fgetc(f)) != EOF)
                {
                    avancer_position(c, ligne, colonne);

                    if (prec == '*' && c == '/')
                        break;

                    prec = c;
                }

                /* Si le commentaire est terminé, retourner dans main(). */
                if (c != EOF)
                    return 0;

                /* Si le fichier se termine avant la fin du commentaire, sortir de la boucle. */
                break;
            }
            
            
        }
        

        else
        {
            /* On conserve au maximum 10 caractères. */
            if (i < TAILLE_MAX + 2)
            {
                mot[i] = (char)c;
                i++;
            }
            else
            {
                depassement = 1;
            }

            avancer_position(c, ligne, colonne);
        }
    }
    if (mot[0] == '"' && chaine_fermee == 0)
    {
        return -3;    /*chaine non fermee*/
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