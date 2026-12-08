#include <stdio.h>
#include "lecture.h"
#include "lexer.h"
#include "liste.h"  
#include "parser.h"

/*
 * Rôle : lire le fichier source, analyser lexicalement chaque mot,
 *        stocker les tokens dans une liste, puis afficher cette liste.
 * Paramètres :
 *   argc : nombre d'arguments de la ligne de commande.
 *   argv : tableau contenant les arguments.
 * Retour : 0 si le programme se termine correctement, 1 en cas d'erreur.
 */
int main(int argc, char *argv[])
{
    FILE *f;
    char mot[TAILLE_MAX + 2];
    int longueur;
    int num_ligne = 1;
    int num_colonne = 1;
    int ligne_debut;
    int colonne_debut;
    TypeToken type;
    ListeTokens L;  /* AJOUT : déclaration de la liste */
    int erreurs_lexicales = 0;
    int erreurs_syntaxiques = 0;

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

    initialiser_liste(&L);  /* AJOUT : initialiser la liste vide */

    /* Lire les mots jusqu'à la fin du fichier. */
    while (1)
    {
        sauter_espaces(f, &num_ligne, &num_colonne);

        ligne_debut = num_ligne;
        colonne_debut = num_colonne;

        longueur = lire_mot(f, mot, &num_ligne, &num_colonne);

        if (longueur == -1)
        {
            break;
        }
        else if (longueur == -2)
        {
            printf("Erreur : mot trop long, ligne %d, colonne %d\n",
                   ligne_debut, colonne_debut);
            continue;
        }

        type = Analyser_lex(mot);

        if (type == T_ERREUR)
        {
            erreurs_lexicales++;
            printf("\n--------------Erreur lexicale [ligne %d, colonne %d] : mot \"%s\" invalide--------------\n",
                   ligne_debut, colonne_debut, mot);
        }
        else
        {
            /* AJOUT : stocker le token dans la liste au lieu de l'afficher immédiatement. */
            inserer_fin(&L, type, mot, ligne_debut, colonne_debut);
        }
    }

    /* AJOUT : afficher tous les tokens après la lecture complète du fichier. */
    printf("\nListe des tokens :\n");
    afficher_liste(&L);

    /* Lancer l'analyse syntaxique seulement si l'analyse lexicale est correcte. */
    if (erreurs_lexicales == 0)
    {
        erreurs_syntaxiques = Analyse_syntaxe(&L);
    }
    printf("\n========== BILAN ==========\n");

    printf("Exercice 1 : Lecture du fichier       OK\n");

    if (erreurs_lexicales == 0)
        printf("Exercice 2 : Analyse lexicale         OK\n");
    else
        printf("Exercice 2 : Analyse lexicale         %d erreur(s)\n",
            erreurs_lexicales);

    printf("Exercice 3 : Liste des tokens         OK\n");

    if (erreurs_lexicales > 0)
        printf("Exercice 4 : Analyse syntaxique       NON TESTEE (erreurs lexicales)\n");
    else if (erreurs_syntaxiques == 0)
        printf("Exercice 4 : Analyse syntaxique       OK (jusqu'a la question 6)\n");
    else
        printf("Exercice 4 : Analyse syntaxique       %d erreur(s)\n",
            erreurs_syntaxiques);

    printf("===========================\n");
    /* AJOUT : libérer la mémoire occupée par la liste. */
    liberer_liste(&L);

    if (f != stdin)
    {
        fclose(f);
    }

    return 0;
}

