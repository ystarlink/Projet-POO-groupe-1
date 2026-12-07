# Jeu de la vie

Compilation (console) : issue du makefile
    make

Lancement :
    ./main

Fichier : 
    1re ligne "hauteur largeur", puis la grille en 0/1 avec espace entre chaque caractères.

Classes : 

1. Classe Menu
Classe principale de lancement
La classe Menu permet de piloter le programme. C'est elle qui propose les différentes possibilités d'exécution et qui permet de lancer le jeu ou les tests.
Elle fait le lien entre l'utilisateur et les différentes fonctionnalités du projet.

Attribut : 
Attribut	        Visibilité	Type	  Explication
fichierParDefaut_	Privée	    string	  Contient le nom ou le chemin du fichier utilisé par défaut pour charger une grille.

Cet attribut permet au programme de disposer d'un fichier de grille par défaut sans avoir à demander systématiquement un nouveau chemin.

Méthodes:
Méthode	                   Visibilité	Paramètres	Explication
executer()	               Publique	    Aucun	    Lance le fonctionnement général du menu.
lancerSFML()	           Privée	    Aucun	    Lance le jeu avec une interface graphique utilisant SFML.
lancerConsole()	           Privée	    Aucun	    Lance le jeu avec un affichage dans la console.
lancerTestsIntegres()	   Privée	    Aucun	    Lance les tests déjà intégrés au projet.
lancerTestPersonnalise()   Privée	    Aucun	    Permet de lancer un test personnalisé.

Fonctionnement : 
La méthode executer() constitue le point d'entrée fonctionnel du menu. Elle permet de diriger l'exécution vers les différentes fonctionnalités.
Les méthodes lancerSFML() et lancerConsole() permettent de choisir entre les deux modes d'affichage.
Les méthodes de test permettent quant à elles de vérifier le fonctionnement du programme.


2. Classe Jeu
Cœur de la simulation
La classe Jeu est le centre de notre projet. Elle coordonne les différentes classes nécessaires au déroulement de la simulation.
Elle fait communiquer la grille, les règles et le système d'affichage.

Attributs : 
Attribut	   Visibilité	Type	Explication
grille_	       Privée	    Grille	Contient la grille actuellement utilisée dans la simulation.
regle_	       Privée	    Regle*	Pointeur vers la règle utilisée pour déterminer l'évolution des cellules.
vue_	       Privée	    Vue*	Pointeur vers le système d'affichage sélectionné.
generation_	   Privée	    int	    Stocke le numéro de la génération actuelle.

Explication des types particuliers :
•	Grille : il s'agit d'un objet directement contenu dans la classe Jeu.
•	Regle* : le symbole * indique un pointeur. Il permet de désigner une règle particulière, comme RegleConway.
•	Vue* : ce pointeur permet de désigner différents types de vues, comme VueConsole, VueSFML ou VueMuette.
•	int : représente un nombre entier, ici utilisé pour compter les générations.

Méthodes : 
Méthode	                    Paramètres	            Type de retour	   Explication
lancer(iterations : int)	Nombre d'itérations  	Aucun précisé	   Lance la simulation pendant un nombre défini de générations.
etape()                 	Aucun	                Aucun précisé	   Effectue une génération complète du jeu.
grille()	                Aucun	                Grille&	           Retourne une référence vers la grille actuelle.

Explication de chaque méthode : 
lancer(iterations : int) : Cette méthode permet de démarrer la simulation. Elle reçoit en paramètre le nombre de générations à effectuer. Elle utilise notamment la méthode etape() pour faire évoluer le jeu et la vue pour afficher les résultats.
etape() : Cette méthode correspond au passage d'une génération à la suivante. Elle permet notamment de :
•	Parcourir les cellules de la grille.
•	Compter leurs voisins vivants.
•	Appliquer la règle sélectionnée.
•	Mettre à jour la grille.
•	Faire évoluer le numéro de génération.

grille() : Grille& : Cette méthode retourne une référence vers la grille actuelle. L'intérêt de la référence est de pouvoir accéder à la grille sans nécessairement en créer une copie.


3. Classe Grille
Gestion du terrain de jeu
La classe Grille représente l'ensemble du terrain sur lequel évoluent les cellules. Elle gère les dimensions de la grille, le stockage des cellules, leur accès et le comptage de leurs voisins.
Attributs
Attribut	Visibilité	Type	          Explication
hauteur_	Privée	    int	              Définit le nombre de lignes de la grille.
largeur_	Privée	    int	              Définit le nombre de colonnes de la grille.
cellules_	Privée	    vector<Cellule>	  Contient l'ensemble des cellules qui composent la grille.

Explication du vecteur cellules_
vector<Cellule> correspond à un conteneur de la bibliothèque standard C++ qui permet de stocker plusieurs objets de type Cellule. Par exemple, une grille de 3 lignes et 4 colonnes contient 12 cellules. Le vecteur permet donc de conserver toutes les cellules dans un même attribut et de les retrouver pour effectuer les opérations nécessaires.

Méthodes : 
Méthode	                              Paramètres	       Type de retour	Explication
cellule(l : int, c : int)	          Ligne et colonne	   Cellule&	        Permet d'accéder à une cellule précise dans la grille.
compterVoisins(l : int, c : int)	  Ligne et colonne	   int	            Compte le nombre de voisins vivants autour            d'une cellule.
operator==(autre : Grille)	          Une autre grille	   bool	             Compare deux grilles pour savoir si elles sont identiques.

Explication de chaque méthode :
cellule(l : int, c : int) : Cellule&
Cette méthode permet de récupérer une cellule à partir de ses coordonnées.
•	l correspond à la ligne.
•	c correspond à la colonne.
•	Cellule& signifie que la méthode retourne une référence vers la cellule.

compterVoisins(l : int, c : int) : int
Cette méthode permet de compter les cellules vivantes autour d'une cellule donnée. Dans le jeu de Conway, une cellule peut avoir jusqu'à huit voisins. Le résultat obtenu sera ensuite utilisé par la classe RegleConway.

operator==(autre : Grille) : bool
Cette méthode surcharge l'opérateur ==. Elle permet de comparer deux grilles directement avec l'opérateur d'égalité. Par exemple, cela peut servir à vérifier si une grille obtenue après une simulation correspond à une grille attendue dans un test.



4. Classe Cellule
Gestion d'une case individuelle
La classe Cellule représente une case de la grille. Chaque cellule possède un état qui peut être vivant ou mort.

Attribut : 
Attribut	Visibilité	Type	Explication
etat_	    Privée	    Etat*	Pointeur vers l'état actuel de la cellule.
L'attribut etat_ est un pointeur vers la classe abstraite Etat. Il peut donc désigner un objet de type EtatVivant ou EtatMort. Cela permet de gérer les différents états grâce au polymorphisme.

Méthodes:
Méthode	                    Paramètres	Type de retour	Explication
estVivante()	            Aucun	    bool	        Vérifie si la cellule est vivante.
setVivante(vivante : bool)	Un booléen	Aucun précisé	Modifie l'état de la cellule selon la valeur reçue.
symbole()	                Aucun	    char	        Retourne le caractère représentant la cellule.

Explication de chaque méthode : 
estVivante() : bool : Cette méthode permet de savoir si une cellule est vivante. Elle retourne :
•	true si la cellule est vivante.
•	false si la cellule est morte.

setVivante(vivante : bool) : Cette méthode permet de modifier l'état de la cellule. Elle reçoit un booléen :
•	true pour rendre la cellule vivante.
•	false pour rendre la cellule morte.

symbole() : char
Cette méthode retourne un caractère permettant de représenter visuellement la cellule. Ce caractère pourra ensuite être utilisé pour afficher la grille dans la console ou dans un autre système d'affichage.



5. Classe abstraite Etat
Classe abstraite
La classe Etat représente le modèle général des états possibles d'une cellule. Elle est abstraite car elle ne représente pas directement un état précis. Elle sert de classe parent aux classes EtatVivant et EtatMort.

Méthodes : 
Méthode	    Visibilité	            Type de retour	Explication
estVivant()	Publique et abstraite	bool	        Indique si l'état correspond à une cellule vivante.
symbole()	Publique et abstraite	char	        Retourne le caractère associé à l'état.
Le mot « abstract » signifie que ces méthodes ne possèdent pas ici d'implémentation concrète. Les classes enfants doivent donc obligatoirement les redéfinir.


6. Classe EtatVivant
Classe enfant de Etat
La classe EtatVivant hérite de la classe abstraite Etat. Elle représente une cellule dont l'état actuel est vivant.

Méthodes héritées et redéfinies : 
Méthode	    Origine	          Type de retour	Explication
estVivant()	Héritée de Etat	  bool	            Retourne true, car l'état est vivant.
symbole()	Héritée de Etat	  char	            Retourne le caractère représentant une cellule vivante.

Explication : 
La classe EtatVivant reprend les deux méthodes de sa classe parent et leur donne un comportement spécifique. Par exemple, lorsqu'une cellule utilise un objet EtatVivant, la méthode estVivant() indique que la cellule est vivante. Il s'agit donc d'une redéfinition des méthodes abstraites.


7. Classe EtatMort
Classe enfant de Etat
La classe EtatMort hérite également de la classe abstraite Etat. Elle représente une cellule dont l'état actuel est mort.

Méthodes héritées et redéfinies :
Méthode	      Origine	        Type de retour	Explication
estVivant()   Héritée de Etat	bool	        Retourne false, car l'état est mort.
symbole()	  Héritée de Etat	char	        Retourne le caractère représentant une cellule morte.

Explication : 
Comme pour EtatVivant, cette classe redéfinit les deux méthodes de sa classe parent. La différence est que les résultats correspondent cette fois à un état mort.


8. Classe abstraite Regle
Classe abstraite
La classe Regle représente le fonctionnement général des règles du jeu. Elle sert de classe parent à RegleConway. Son objectif est de définir une méthode commune permettant de déterminer le prochain état d'une cellule.

Méthodes : 
Méthode	                Visibilité	            Paramètres	                Type de retour	Explication
prochainEtat(g, l, c)	Publique et abstraite	Grille, ligne et colonne	bool	        Détermine le prochain état d'une cellule en fonction de sa position dans la grille.

Explication de la méthode :
prochainEtat(g : Grille, l : int, c : int) : bool
Cette méthode reçoit trois paramètres :
•	g : la grille sur laquelle on travaille.
•	l : la ligne de la cellule.
•	c : la colonne de la cellule.
Elle retourne un booléen :
•	true si la cellule doit être vivante à la prochaine génération.
•	false si elle doit être morte.
Cette méthode est abstraite. Elle définit donc ce que les classes enfants doivent être capables de faire, sans imposer leur manière de le faire.



9. Classe RegleConway
Classe enfant de Regle
La classe RegleConway hérite de la classe abstraite Regle. Elle correspond aux règles classiques du jeu de la vie de Conway.

Méthodes héritées et redéfinies :
Méthode	                                    Origine	            Type de retour	Explication
prochainEtat(g : Grille, l : int, c : int)	Héritée de Regle	bool	        Applique les règles de Conway pour déterminer le prochain état d'une cellule.

Explication du fonctionnement :
Cette méthode applique les règles suivantes :
État actuel	   Nombre de voisins vivants	Résultat
Vivante	       Moins de 2	                Meurt
Vivante	       2 ou 3	                    Reste vivante
Vivante	       Plus de 3	                Meurt
Morte	       Exactement 3	                Naît
Morte	       Autre nombre	                Reste morte
Pourquoi utiliser une classe Regle et une classe RegleConway ?
Cela permet de séparer le fonctionnement général du jeu des règles spécifiques utilisées. Par exemple, si nous souhaitons créer une autre variante du jeu de la vie, nous pouvons créer une nouvelle classe qui hérite de Regle, sans modifier la classe Jeu.



10. Interface Vue
Interface
L'interface Vue définit les fonctionnalités communes aux différents systèmes d'affichage du jeu. Elle permet de séparer le fonctionnement de la simulation de la manière dont elle est affichée.

Méthodes :
Méthode	                 Visibilité	   Paramètres	                            Type de retour	Explication
afficher(g, generation)	 Publique	   Une grille et un numéro de génération	Aucun précisé	Affiche la grille et sa génération actuelle.
estOuverte()	         Publique	   Aucun	                                bool	        Vérifie si la vue est toujours ouverte.

Explication des méthodes :
afficher(g : Grille, generation : int)
Cette méthode permet d'afficher la grille en fonction du système d'affichage utilisé. Elle reçoit :
•	Une grille à afficher.
•	Le numéro de génération correspondant.

estOuverte() : bool
Cette méthode permet de savoir si la vue est toujours ouverte. Elle retourne un booléen qui peut être utilisé pour contrôler la poursuite ou l'arrêt de la simulation. Les classes qui implémentent cette interface doivent obligatoirement proposer ces deux méthodes.


11. Classe VueConsole
Classe qui implémente Vue
La classe VueConsole implémente l'interface Vue. Elle permet d'afficher le jeu directement dans le terminal de l'ordinateur.

Attribut : 
Attribut	    Visibilité	Type	Explication
dossierSortie_	Privée	    string	Contient le chemin du dossier de sortie utilisé pour les fichiers de résultats.

Méthodes propres à VueConsole :
Méthode	                    Visibilité	            Paramètres	Type de retour	Explication
dossierPour(fichierEntree)	Publique et statique	string	    string	        Détermine le dossier de sortie à partir du fichier d'entrée.

Méthodes héritées de l'interface Vue et implémentées :
Méthode	                                Origine	   Explication
afficher(g : Grille, generation : int)	Vue	       Affiche la grille et son numéro de génération dans le terminal.
estOuverte()	                        Vue	       Retourne l'état d'ouverture permettant de gérer la poursuite de la simulation en mode console.

Explication de la méthode statique :
dossierPour(fichierEntree : string) : string
Cette méthode reçoit le chemin d'un fichier d'entrée et retourne un chemin de dossier de sortie. Elle est déclarée static, ce qui signifie qu'elle peut être appelée directement à partir de la classe, sans créer d'objet VueConsole.



12. Classe VueSFML
Classe qui implémente Vue
La classe VueSFML implémente également l'interface Vue. Elle permet d'afficher le jeu dans une fenêtre graphique grâce à la bibliothèque SFML.

Attributs :
Attribut	Visibilité	Type	        Explication
taille_	    Privée	    int	            Définit la taille utilisée pour représenter les cellules dans la fenêtre graphique.
fenetre_	Privée	    RenderWindow	Représente la fenêtre graphique dans laquelle la grille est affichée.

Explication des attributs :
taille_ : int
Cet attribut permet de définir la taille utilisée pour dessiner les cellules à l'écran.
fenetre_ : RenderWindow
Cet attribut représente la fenêtre graphique SFML. Elle sert de support à l'affichage du jeu et permet notamment de gérer la fenêtre utilisée pendant la simulation.

Méthodes héritées de l'interface Vue et implémentées :
Méthode	                                Origine	  Explication
afficher(g : Grille, generation : int)	Vue	      Dessine la grille et affiche la génération actuelle dans la fenêtre graphique.
estOuverte()	                        Vue	      Vérifie si la fenêtre SFML est toujours ouverte.

Son rôle dans le projet
Cette classe permet de proposer un affichage plus visuel et interactif que la console. Elle permet de visualiser l'évolution des cellules directement dans une fenêtre graphique.



13. Classe VueMuette
Classe qui implémente Vue
La classe VueMuette implémente également l'interface Vue. Sa particularité est de permettre l'exécution du jeu sans afficher la grille à l'écran.

Méthodes héritées de l'interface Vue et implémentées : 
Méthode	                                Origine	   Explication
afficher(g : Grille, generation : int)	Vue	       Ne réalise aucun affichage visuel.
estOuverte()	                        Vue	       Fournit la réponse nécessaire pour gérer la condition de poursuite de la simulation.

Pourquoi utiliser VueMuette ?
Cette classe est particulièrement intéressante pour les tests. Par exemple, lorsqu'on souhaite simuler plusieurs générations pour vérifier le résultat, il n'est pas forcément nécessaire d'afficher chaque génération. La vue muette permet donc d'utiliser la simulation sans interface graphique ni affichage dans le terminal.



14. Classe FichierGrille
Gestion des fichiers
La classe FichierGrille permet de gérer les fichiers contenant les grilles du jeu. Elle intervient principalement lors du chargement d'une grille au démarrage et lors de la sauvegarde des résultats.

Méthodes : 
Méthode	                    Visibilité	            Paramètres	      Type de retour	Explication
charger(nomFichier)	        Publique et statique	string	          Grille	        Charge une grille à partir d'un fichier et retourne cette grille.
sauvegarder(g, nomFichier)	Publique et statique	Grille, string	  Aucun précisé	    Enregistre une grille dans un fichier.
ecrire(g, flux)	            Publique et statique	Grille, ostream	  Aucun précisé	    Écrit le contenu d'une grille dans un flux de sortie.

Explication des méthodes
charger(nomFichier : string) : Grille
Cette méthode permet de lire un fichier contenant une grille et de reconstruire un objet Grille à partir de son contenu. Elle retourne ensuite la grille créée.
sauvegarder(g : Grille, nomFichier : string)
Cette méthode reçoit une grille et un nom de fichier. Elle permet d'enregistrer le contenu de cette grille dans le fichier indiqué.
ecrire(g : Grille, flux : ostream)
Cette méthode permet d'écrire le contenu d'une grille dans un flux de sortie. ostream est un type de la bibliothèque standard C++ utilisé pour représenter un flux de sortie, par exemple un flux associé à un fichier ou à la console.
Les trois méthodes sont déclarées statiques.



15. Classe TestJeu
Gestion des tests
La classe TestJeu permet de vérifier le bon fonctionnement du programme. Elle regroupe les différentes fonctionnalités nécessaires pour simuler le jeu, comparer les résultats et réaliser des tests à partir de fichiers.

Méthodes :
Méthode	                                                                     Visibilité	            Paramètres	                       Type de retour	Explication
simuler(initiale, iterations, regle)	                                     Publique et statique	Grille, int, Regle	               Grille	        Simule plusieurs générations et retourne la grille finale.
verifier(initiale, attendue, iterations, regle)	                             Publique et statique	Deux Grille, int, Regle	           bool	            Vérifie si le résultat de la simulation correspond à la grille attendue.
verifierFichiers(fichierInitial, fichierAttendu, iterations, regle, sortie)	 Publique et statique	Deux string, int, Regle, ostream   bool	            Vérifie les résultats d'une simulation en utilisant des fichiers.
executerTous(sortie)	                                                     Publique et statique	ostream	                           int	            Lance l'ensemble des tests intégrés et retourne un résultat entier.
depuisTexte(lignes)	                                                         Publique et statique	vector<string>	                   Grille	        Construit une grille à partir de plusieurs lignes de texte.

Explication de chaque méthode : 
simuler(initiale : Grille, iterations : int, regle : Regle) : Grille
Cette méthode permet de réaliser une simulation sans nécessairement passer par l'affichage du jeu. Elle reçoit :
•	La grille de départ.
•	Le nombre de générations à effectuer.
•	La règle à appliquer.
Elle retourne la grille obtenue à la fin de la simulation.
verifier(initiale : Grille, attendue : Grille, iterations : int, regle : Regle) : bool
Cette méthode permet de vérifier si une simulation produit le résultat attendu. Elle compare la grille obtenue après les différentes générations avec la grille de référence. Elle retourne :
•	true si les deux grilles correspondent.
•	false si elles sont différentes.

verifierFichiers(fichierInitial : string, fichierAttendu : string, iterations : int, regle : Regle, sortie : ostream) : bool
Cette méthode permet de réaliser une vérification à partir de deux fichiers. Elle reçoit :
•	Le fichier contenant la grille initiale.
•	Le fichier contenant la grille attendue.
•	Le nombre d'itérations.
•	La règle utilisée.
•	Un flux de sortie permettant d'écrire des informations sur la vérification.
Elle retourne un booléen indiquant si la vérification est réussie.

executerTous(sortie : ostream) : int
Cette méthode permet de lancer l'ensemble des tests intégrés au projet. Elle reçoit un flux de sortie pour communiquer les informations relatives aux tests. Elle retourne un entier représentant le résultat de l'exécution des tests. La signification exacte de cet entier dépend de l'implémentation.

depuisTexte(lignes : vector<string>) : Grille
Cette méthode permet de construire une grille à partir d'un ensemble de lignes de texte. Elle reçoit un vecteur de chaînes de caractères et retourne une grille correspondante. Cela permet notamment de créer des grilles directement à partir de texte plutôt que de devoir systématiquement passer par un fichier.




Relations entre les classes :

Dans notre diagramme de classes, nous avons plusieurs types de relations qui permettent de représenter les liens entre les différentes classes de notre jeu de la vie.
Tout d'abord, nous utilisons la composition, qui représente une relation forte entre deux classes. Elle est présente entre la classe Jeu et la classe Grille, car un jeu possède une grille qui constitue son terrain de fonctionnement. Nous retrouvons également cette relation entre Grille et Cellule, puisque la grille est composée de plusieurs cellules stockées dans un vecteur. Chaque cellule représente une case du jeu.
Ensuite, nous avons les associations, qui permettent de montrer qu'une classe utilise ou connaît une autre classe. La classe Jeu est associée à Regle, car elle utilise une règle pour déterminer l'évolution des cellules. Elle est également associée à Vue, qui permet de gérer l'affichage de la simulation. Enfin, la classe Cellule est associée à Etat, car chaque cellule possède un état qui peut être vivant ou mort.
Nous utilisons également l'héritage, qui permet à une classe enfant de récupérer les méthodes de sa classe parent. Dans notre projet, les classes EtatVivant et EtatMort héritent de la classe abstraite Etat. Cela permet de représenter les deux états possibles d'une cellule tout en conservant des méthodes communes. De la même manière, RegleConway hérite de Regle afin de définir les règles spécifiques du jeu de la vie de Conway.
Nous avons aussi une relation d'implémentation d'interface entre Vue et ses trois classes VueConsole, VueSFML et VueMuette. L'interface Vue définit des méthodes communes que chacune de ces classes doit implémenter. Elles permettent toutes de gérer l'affichage du jeu, mais de différentes manières : VueConsole affiche la grille dans le terminal, VueSFML l'affiche dans une fenêtre graphique et VueMuette permet de réaliser une simulation sans affichage. Cette organisation permet notamment d'utiliser le polymorphisme.
Enfin, nous avons des dépendances, qui indiquent qu'une classe utilise une autre classe pour réaliser certaines fonctionnalités. C'est notamment le cas de Menu, qui dépend de plusieurs classes comme Jeu, FichierGrille, RegleConway, VueConsole, VueSFML et TestJeu pour lancer les différentes fonctionnalités du programme. La classe TestJeu dépend également de Jeu, VueMuette, FichierGrille et Regle afin de réaliser les simulations et de vérifier leurs résultats. Pour terminer, VueConsole dépend de FichierGrille pour certaines opérations liées à la gestion des fichiers.
Pour conclure, toutes ces relations permettent de répartir les responsabilités entre les différentes classes. Elles rendent notre programme plus organisé, plus facile à comprendre et à faire évoluer. Elles nous permettent également d'appliquer les principaux concepts de la programmation orientée objet, notamment l'encapsulation, l'héritage, le polymorphisme et l'abstraction.
