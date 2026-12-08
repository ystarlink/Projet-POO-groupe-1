# Jeu de la vie

## SETUP

- **Installation de MSYS2 UCRT64**
  - Via le site web officiel.

- **Installation de SFML et Clang**
  - Dans la console **MSYS2 UCRT64**, exécuter :
    ```bash
    pacman -S mingw-w64-ucrt-x86_64-sfml mingw-w64-ucrt-x86_64-clang make
    ```

- **Déplacement dans le dossier parent** (comportant `src/`, `include/`, le `Makefile` et `grille.txt`)
  - Taper dans la console :
    ```bash
    cd C:/Votre_Chemin_d'accès_ici
    ```

- **Compilation du programme**
  - Dans le bon dossier parent, taper :
    ```bash
    make
    ```
  - Utilise le `Makefile` (donc nécessaire).

---

## GRILLE

Par défaut, le programme utilise `grille.txt`, mais n'importe quel fichier `.txt` fonctionne.

Le format de la grille est précis :
- **Première ligne** : 2 dimensions (`hauteur largeur` dans cet ordre, par exemple `40 80`).
- **Lignes suivantes** : la grille selon les dimensions indiquées.

> **Important :** l'espace entre les `0` et les `1` est indispensable.

Exemple (`10 20`) :

```text
10 20
0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
```

---

## UTILISATION

Pour lancer le programme depuis la console :

```bash
./main
```

Menu affiché au démarrage :

```text
===== JEU DE LA VIE =====
1. Simulation graphique (SFML)
2. Simulation console (ecrit une iteration par fichier dans <fichier>_out/)
3. Tests unitaires integres
4. Test personnalise (grille initiale, grille attendue, iterations)
0. Quitter
Votre choix :
```

### Cas par cas

#### Choix 1 : Simulation graphique (SFML)

```text
Votre choix : 1
Fichier de la grille [grille.txt] :
Nombre d'iterations (-1 : jusqu'a la fermeture de la fenetre) [100] :
```

- **Fichier de la grille `[grille.txt]`** : nom avec extension du fichier présent dans le dossier parent. Appuyer sur **Entrée** sans rien écrire sélectionne `grille.txt` par défaut.
- **Nombre d'itérations `[100]`** : nombre de générations souhaitées (`100` par défaut). Entrer `-1` lance des générations jusqu'à la fermeture de la fenêtre.
- Une fenêtre SFML s'ouvre ensuite (parfois derrière la console MSYS2).

#### Choix 2 : Simulation console

```text
Votre choix : 2
Fichier de la grille [grille.txt] :
Nombre d'iterations [10] :
```

- **Fichier de la grille `[grille.txt]`** : nom avec extension du fichier présent dans le dossier parent (`grille.txt` par défaut en appuyant sur **Entrée**).
- **Nombre d'itérations `[10]`** : `10` générations par défaut. Évitez un nombre trop élevé car toutes les générations s'affichent à la suite dans la console.
- Les générations sont également enregistrées dans un dossier `grille_out` (ou `<fichier>_out/`) dans le dossier parent.

#### Choix 3 : Tests unitaires intégrés

```text
Votre choix : 3

--- Tests unitaires ---
[OK]    Grille vide reste vide
[OK]    Cellule seule : meurt (moins de 2 voisines)
[OK]    Naissance avec exactement 3 voisines (L -> bloc)
[OK]    Bloc : nature morte stable apres 5 iterations
[OK]    Clignotant : horizontal -> vertical apres 1 iteration
[OK]    Clignotant : periode 2 (retour a l'etat initial)
[OK]    Planeur : decale d'une case en diagonale apres 4 iterations
[OK]    Le test detecte une grille attendue fausse

8/8 tests reussis
```

Permet de vérifier la logique du jeu ainsi que l'intégrité des fichiers du programme.

#### Choix 4 : Test personnalisé

> **Attention :** nécessite la création préalable d'un fichier texte dans le dossier parent.

Sert à vérifier qu'une génération `x` correspond bien à l'itération `n` de la grille initiale.

```text
Votre choix : 4
Fichier de la grille initiale [grille.txt] :
Fichier de la grille attendue : personnalised.txt
Nombre d'iterations [1] :
```

- **Fichier de la grille initiale `[grille.txt]`** : fichier de départ (`grille.txt` par défaut via **Entrée**).
- **Fichier de la grille attendue** : fichier créé dans le dossier parent au même format que la grille, contenant la génération future attendue (ex. `personnalised.txt`).
- **Nombre d'itérations `[1]`** : nombre de générations séparant la grille initiale de la grille attendue.
- **Résultats possibles :**
  - **Succès** : `[OK] la grille obtenue correspond a la grille attendue`
  - **Échec** : affichage des deux grilles (obtenue et attendue), suivi de `[ECHEC] la grille obtenue differe de la grille attendue`

#### Choix 0 : Quitter

```text
Votre choix : 0
```

Ferme simplement le programme.
