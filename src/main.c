
#include <stdio.h>
#include "lecture.h"
#include "lexer.h"
#include "liste.h"
#include "parser.h"
#include <time.h>

/*
 * Rôle : lancer l'analyse lexicale puis l'analyse syntaxique
 *        du fichier source et afficher le bilan final.
 * Paramètres :
 *   argc : nombre d'arguments de la ligne de commande.
 *   argv : tableau contenant les arguments.
 * Retour : 0 si le traitement est terminé, 1 si le fichier
 *          ne peut pas être ouvert.
 */
int main(int argc, char *argv[])
{
    FILE *f;
    char mot[TAILLE_MAX + 3];
    int longueur;
    int num_ligne = 1;
    int num_colonne = 1;
    int ligne_debut;
    int colonne_debut;
    TypeToken type;
    ListeTokens L;
    int erreurs_lexicales = 0;
    int erreurs_syntaxiques = 0;
    clock_t debut, fin;
    double temps;

    /* Ouvrir le fichier source ou utiliser l'entrée standard. */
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

    /* Initialiser la liste qui recevra les tokens. */
    initialiser_liste(&L);
    debut = clock();
    /* Première étape : analyse lexicale. */
    printf("\n------------------ERREURS LEXICALES-----------------------\n");
    while (1)
    {
        sauter_espaces(f, &num_ligne, &num_colonne);

        ligne_debut = num_ligne;
        colonne_debut = num_colonne;

        longueur = lire_mot(f, mot, &num_ligne, &num_colonne);
        if (longueur == 0)
            continue;

        if (longueur == -1)
        {
            break;
        }

        if (longueur == -2)
        {
            erreurs_lexicales++;
            printf("Erreur lexicale [ligne %d, colonne %d] : mot trop long\n",
                   ligne_debut, colonne_debut);
            continue;
        }
        if (longueur == -3)
        {
            erreurs_lexicales++;
            printf("Erreur lexicale [ligne %d, colonne %d] : chaine non fermee\n",
                ligne_debut, colonne_debut);
            continue;
        }

        type = Analyser_lex(mot);

        if (type == T_ERREUR)
        {
            erreurs_lexicales++;
            printf("Erreur lexicale [ligne %d, colonne %d] : mot \"%s\" invalide\n",
                   ligne_debut, colonne_debut, mot);
        }
        else
        {
            inserer_fin(&L, type, mot, ligne_debut, colonne_debut);
        }
    }

    /* Deuxième étape : analyse syntaxique.
       Elle est lancée même si des erreurs lexicales ont été trouvées. */
    printf("\n------------------ERREURS SYNTAXIQUES-----------------------\n");
    erreurs_syntaxiques = Analyse_syntaxe(&L);
    fin = clock();
    temps = (double)(fin - debut) / CLOCKS_PER_SEC;
    /* Afficher le bilan final. */
    printf("\n");

    if (erreurs_lexicales == 0 && erreurs_syntaxiques == 0)
    {
        printf("Temps d'execution : %f secondes\n", temps);
        printf("Programme correct.\n");
    }
    else
    {
        printf("Temps d'execution : %f secondes\n", temps);
        printf("\n------------------BILAN FINAL-----------------------\n");
        printf("Analyse terminee : %d erreur(s) lexicale(s), "
               "%d erreur(s) syntaxique(s).\n",
               erreurs_lexicales, erreurs_syntaxiques);
        printf("\n");
    }
    /* Libérer la mémoire utilisée par la liste. */
    liberer_liste(&L);

    /* Fermer le fichier uniquement s'il a été ouvert. */
    if (f != stdin)
    {
        fclose(f);
    }

    return 0;
}

