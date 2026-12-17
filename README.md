# Mini-compilateur en langage C

## Présentation

Ce projet universitaire consiste à développer un mini-compilateur en langage C capable d'effectuer l'analyse lexicale et syntaxique d'un pseudo-langage algorithmique.

Le compilateur lit un programme source, reconnaît ses unités lexicales (tokens), les stocke dans une liste simplement chaînée, puis vérifie que le programme respecte la grammaire définie dans le sujet.

Le projet a été réalisé progressivement en cinq exercices.

## Objectifs

- Lire un fichier source caractère par caractère.
- Repérer les numéros de ligne et de colonne.
- Reconnaître les mots-clés, identificateurs, nombres, chaînes, opérateurs et séparateurs.
- Construire une liste simplement chaînée de tokens.
- Vérifier la syntaxe par descente récursive.
- Détecter et afficher les erreurs lexicales et syntaxiques.
- Gérer les variables déclarées à l'aide d'une table des symboles.
- Étudier les complexités temporelles et spatiales.
- Mesurer expérimentalement le temps d'exécution avec `clock()`.

## Technologies utilisées

| Outil         | Utilisation                    |
| ------------- | ------------------------------ |
| C99           | Langage de programmation       |
| GCC           | Compilation                    |
| GNU Make      | Compilation automatique        |
| Git et GitHub | Gestion des versions           |
| VS Code       | Environnement de développement |
| PowerShell    | Terminal sous Windows          |

Options de compilation :

```bash
gcc -Wall -Wextra -std=c99
```

## Organisation du projet

Le projet est organisé en cinq exercices :

| Exercice | Travail réalisé                           |
| -------- | ----------------------------------------- |
| 1        | Lecture du fichier source                 |
| 2        | Analyse lexicale                          |
| 3        | Liste chaînée des tokens                  |
| 4        | Analyse syntaxique par descente récursive |
| 5        | Étude de complexité                       |

## Structure des fichiers

```text
mini-compilateur-c/
│
├── src/
│   ├── main.c
│   ├── lecture.c
│   ├── lexer.c
│   ├── liste.c
│   └── parser.c
│
├── include/
│   ├── lecture.h
│   ├── token.h
│   ├── lexer.h
│   ├── liste.h
│   └── parser.h
│
├── tests/
│   ├── fichiers de tests corrects
│   ├── fichiers de tests erronés
│   └── fichiers de mesure de complexité
│
├── docs/
│   └── documentation et compte rendu
│
├── Makefile
├── README.md
└── .gitignore
```

## Fonctionnement du compilateur

Le traitement d'un programme se déroule en plusieurs étapes :

1. **Lecture du fichier :** lecture caractère par caractère et repérage des positions.
2. **Analyse lexicale :** reconnaissance des unités lexicales et détection des erreurs.
3. **Construction de la liste :** stockage des tokens dans une liste simplement chaînée.
4. **Analyse syntaxique :** vérification de la grammaire par descente récursive.
5. **Bilan :** affichage des erreurs détectées ou du message `Programme correct.`.

Le programme utilise également une table des symboles pour vérifier les déclarations et les utilisations des variables.

## Compilation

Depuis le dossier principal du projet, exécuter :

```powershell
make
```

Le Makefile compile automatiquement les fichiers `.c` du dossier `src/` et produit l'exécutable `compilo.exe` sous Windows.

Pour supprimer les fichiers générés :

```powershell
make clean
```

## Exécution

Pour analyser un fichier source :

```powershell
.\compilo.exe tests\nom_du_test.algo
```

Le programme affiche les erreurs lexicales et syntaxiques détectées.

Si aucune erreur n'est détectée, il affiche :

```text
Programme correct.
```

Le temps d'exécution est également affiché.

## Étude de complexité

L'exercice 5 étudie notamment :

- La complexité de la lecture du fichier.
- La recherche séquentielle et la recherche dichotomique.
- Le coût de l'insertion en fin de liste.
- La complexité de l'analyse syntaxique.
- La mémoire utilisée par la récursivité.
- La complexité globale du compilateur.

### Mesures expérimentales

Des fichiers contenant différentes quantités de lignes ont été générés afin de mesurer le temps d'exécution avec la fonction `clock()`.

Résultats obtenus :

| Nombre de lignes | Temps d'exécution |
| ---------------: | ----------------: |
|            1 000 |     0,003 seconde |
|           10 000 |     0,027 seconde |
|          100 000 |     0,256 seconde |
|        1 000 000 |    2,436 secondes |

Les mesures montrent une évolution proche de la complexité linéaire O(n) : lorsque le nombre de lignes est multiplié par 10, le temps d'exécution est approximativement multiplié par 10.

Ces résultats expérimentaux sont globalement cohérents avec l'étude théorique.

## Suivi du projet

- [x] Exercice 1 : Lecture du fichier source
- [x] Exercice 2 : Analyse lexicale
- [x] Exercice 3 : Liste chaînée des tokens
- [x] Exercice 4 : Analyse syntaxique
- [x] Exercice 5 : Étude de complexité
- [x] Mesures expérimentales
- [x] Tests et validation
- [x] Documentation du projet

## Auteur

Projet universitaire réalisé dans le cadre du module Algorithmique et Programmation en C.
