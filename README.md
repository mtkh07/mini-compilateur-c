# Mini-compilateur en langage C

## Présentation du projet

Ce projet universitaire consiste à développer un mini-compilateur en langage C permettant de réaliser l'analyse lexicale et syntaxique d'un pseudo-langage algorithmique.

Le compilateur traite un programme source en plusieurs étapes, depuis la lecture du fichier jusqu'à la vérification de sa structure grammaticale.

## Objectifs

Les principaux objectifs de ce projet sont :

- Lire un fichier source caractère par caractère.
- Effectuer une analyse lexicale pour reconnaître les différentes unités lexicales (tokens).
- Stocker les tokens dans une liste simplement chaînée.
- Effectuer une analyse syntaxique par descente récursive.
- Détecter et signaler les erreurs lexicales et syntaxiques.
- Étudier la complexité temporelle et spatiale des algorithmes développés.

## Technologies et outils

- **Langage :** C (norme C99).
- **Compilateur :** GCC.
- **Options de compilation :** `-Wall -Wextra -std=c99`.
- **Gestion de versions :** Git et GitHub.
- **Vérification mémoire :** Valgrind.

## Organisation du projet

Le projet est organisé en cinq exercices progressifs :

| Exercice | Description                               |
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
├── src/          # Fichiers sources C
├── include/      # Fichiers d'en-tête
├── tests/        # Programmes de test
├── docs/         # Documentation et compte rendu
│
├── README.md     # Présentation du projet
├── Makefile      # Compilation du programme
└── .gitignore    # Fichiers ignorés par Git
```

## Compilation

Le projet se compile avec le Makefile (norme C99, aucun avertissement) :

```
make
```

Le Makefile compile chaque fichier de `src/` puis produit l'exécutable `compilo`.
Pour supprimer les fichiers générés :

```
make clean
```

## Exécution

```
./compilo <fichier_source>
```

Exemple avec un programme de test :

```
./compilo tests/<nom_du_test>.algo
```

Sans argument, le programme lit l'entrée standard.

## Tests

Le projet comportera au minimum :

- 3 programmes sources corrects.
- 5 programmes contenant des erreurs lexicales ou syntaxiques.

Les résultats des tests seront conservés et présentés dans le compte rendu.

## Gestion de la mémoire

Lors de l'exercice 3, les tokens sont stockés dans une liste simplement chaînée.

Il faut notamment :

- Allouer dynamiquement la mémoire nécessaire aux éléments de la liste.
- Libérer la mémoire avec la fonction `liberer_liste()`.
- Vérifier l'absence de fuite mémoire avec Valgrind.

## Suivi du développement

- [ ] Exercice 1 : Lecture du fichier source
- [ ] Exercice 2 : Analyse lexicale
- [ ] Exercice 3 : Liste chaînée des tokens
- [ ] Exercice 4 : Analyse syntaxique
- [ ] Exercice 5 : Étude de complexité
- [ ] Tests et validation
- [ ] Documentation et compte rendu final

## Auteur

Projet universitaire réalisé dans le cadre du module Algorithmique et Programmation en C.
