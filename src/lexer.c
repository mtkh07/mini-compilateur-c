#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lecture.h"
#include "lexer.h"

const char mot_cle[10][12] = {"Alors",
"Debut",
"Declaration",
"Ecrire",
"Fin",
"Finsi",
"Lire",
"Si",
"Sinon",
"Variable"};
void min(char mot[])
{
    int i = 0;
    while (mot[i] != '\0')
    {
        mot[i] = (char)tolower((unsigned char)mot[i]);
        i++;
    }
}


int recherche_dicho(const char mot[]){
    int debut=0;
    int fin=9;
    int milieu,result;
    char mot1[12];
    char mot2[12];
    while (debut<=fin)
    {
        milieu=(debut+fin)/2;
        strcpy(mot1, mot_cle[milieu]);
        strcpy(mot2, mot);
        min(mot1);
        min(mot2);
        result = strcmp(mot1, mot2);
        if (result == 0)
        {
            return 1;
        }else if (result < 0)
        {
            debut=milieu+1;
        }else{
            fin=milieu-1;
        }
    }
    return 0;
}
/*
 * Rôle : vérifier si un mot est un identificateur valide.
 * Paramètre : mot, la chaîne de caractères à vérifier.
 * Retour : 1 si le mot est un identificateur valide, 0 sinon.
 */

int est_identificateur(const char mot[]){
    if(strlen(mot)==1 && isalpha((unsigned char)mot[0])){
        return 1;
    }else
    {
        return 0;
    }
}

int  est_nombre(const char mot []){
    int length = strlen(mot);
    int decimalpt = 0;

    if (length == 0){ //si le mot est vide ,  il n'est pas un nombre
    return 0;
    }
    if (mot[0]=='.'  || mot[length-1]=='.')
    {
        return 0;
    }
    
    for (int i = 0; i < length; i++)
    {   
        if (mot[i] == '.')
        {
            decimalpt++;
            if (decimalpt>1)
            {
                return 0;
            }
            
        }
        if(isdigit(mot[i]) == 0 && mot[i]!= '.'){
            return 0;
        }
    }
    return 1;
}

/* Vérifie si un mot est un opérateur relationnel.
   Paramètre : mot, la chaîne de caractères à vérifier.
   Retour : 1 si c'est un opérateur valide, 0 sinon. */
int est_operateur(const char mot[])
{
    if (strcmp(mot, "<") == 0 ||
        strcmp(mot, ">") == 0 ||
        strcmp(mot, "<=") == 0 ||
        strcmp(mot, ">=") == 0 ||
        strcmp(mot, "=") == 0 ||
        strcmp(mot, "<>") == 0)
    {
        return 1;
    }

    return 0;
}

/*
 * Rôle : déterminer la catégorie lexicale d'un mot.
 * Paramètre : mot, la chaîne de caractères à analyser.
 * Retour : le type du token correspondant, ou T_ERREUR
 *          si le mot n'appartient à aucune catégorie.
 */
TypeToken Analyser_lex(const char mot[])
{
    int longueur = (int)strlen(mot);
    char mot_min[12];

    /* Vérifier que le mot tient dans notre tableau. */
    if (longueur == 0 || longueur > 11)
    {
        return T_ERREUR;
    }

    /* Copier le mot et le convertir en minuscules. */
    strcpy(mot_min, mot);
    min(mot_min);

    /* 1. Reconnaître les mots-clés. */
    if (recherche_dicho(mot))
    {
        if (strcmp(mot_min, "debut") == 0) return T_DEBUT;
        if (strcmp(mot_min, "fin") == 0) return T_FIN;
        if (strcmp(mot_min, "declaration") == 0) return T_DECLARATION;
        if (strcmp(mot_min, "variable") == 0) return T_VARIABLE;
        if (strcmp(mot_min, "si") == 0) return T_SI;
        if (strcmp(mot_min, "alors") == 0) return T_ALORS;
        if (strcmp(mot_min, "sinon") == 0) return T_SINON;
        if (strcmp(mot_min, "finsi") == 0) return T_FINSI;
        if (strcmp(mot_min, "lire") == 0) return T_LIRE;
        if (strcmp(mot_min, "ecrire") == 0) return T_ECRIRE;
    }

    /* 2. Reconnaître les types. */
    if (strcmp(mot_min, "entier") == 0 ||
        strcmp(mot_min, "reel") == 0 ||
        strcmp(mot_min, "caractere") == 0)
    {
        return T_TYPE;
    }

    /* 3. Reconnaître les identificateurs. */
    if (est_identificateur(mot))
    {
        return T_IDENT;
    }

    /* 4. Reconnaître les nombres. */
    if (est_nombre(mot))
    {
        return T_NOMBRE;
    }

    /* 5. Reconnaître les chaînes entre guillemets. */
    if (longueur >= 2 && mot[0] == '"' &&
        mot[longueur - 1] == '"')
    {
        return T_CHAINE;
    }

    /* 6. Reconnaître les opérateurs relationnels. */
    if (est_operateur(mot))
    {
        return T_OPREL;
    }

    /* 7. Reconnaître les séparateurs. */
    if (strcmp(mot, "(") == 0) return T_PAR_OUV;
    if (strcmp(mot, ")") == 0) return T_PAR_FER;
    if (strcmp(mot, ":") == 0) return T_DEUX_POINTS;
    if (strcmp(mot, ";") == 0) return T_PT_VIRGULE;

    /* 8. Aucun type reconnu. */
    return T_ERREUR;
}

