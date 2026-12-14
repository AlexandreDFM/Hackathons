# Exercice d'optimisation

> Texte de la question en : · Exemples d'entrées et de sorties

Ton aide a été précieuse, mais ce n'est pas suffisant : il faudrait réduire l'aire des secteurs réservés. Ta nouvelle tâche : en utilisant au plus le nombre de segments spécifié, calcule des secteurs polygonaux qui englobent toutes les zones d'influence circulaires, en visant une aire minimale !

## Données

### Entrée

- **ligne 1 :**
  - `N`, le nombre de cercles qui sont en jeu
  - `S`, le nombre maximum de segments utilisables dans la sortie, `S >= 4`
- **les `N` prochaines lignes** : triplets `x y r` sur chaque ligne :
  - `x` coordonnée x du centre du cercle, entier, `0 <= x <= 10000`
  - `y` coordonnée y du centre du cercle, entier, `0 <= y <= 10000`
  - `r` rayon du cercle, entier, `1 <= r <= 100`
  - des cercles peuvent être en intersection

### Sortie

Une ligne pour chaque polygone, représenté par une liste de coordonnées séparées par des points-virgules sur la même ligne, où chaque coordonnée est représentée par `x,y`.

### Contraintes

- Au maximum `S` segments au total dans tous les polygones
- Tous les polygones doivent être simples (ne se recroisent pas) mais peuvent être convexes ou non convexes, ils ne peuvent pas être faiblement simples.
- Aucun polygone ne peut contenir un autre polygone intégralement, mais des polygones peuvent se croiser
- Aucun cercle ne peut être contenu dans 2 ou plus polygones différents
- L'ensemble de tous les polygones fournis doit contenir l'intégralité des cercles
- Aucun polygone ne peut croiser de cercle mais ils peuvent en être tangent

> **Remarque :** Pour produire des informations de debug lisibles facilement, il faut les écrire sur la sortie STDERR et non STDOUT que les fonctions type print utilisent par défaut. Des informations pour écrire sur STDERR dans le langage de votre choix se trouvent dans le commentaire au début du code fourni pour celui-ci.

## Score

Le score pour cet exercice est le ratio entre l'aire totale des cercles et celle des polygones fournis :

```
score = {aire totale des cercles} / {aire totale des polygones}
```

Il faut le maximiser, donc couvrir tous les cercles avec les polygones ayant la plus petite aire possible tout en respectant les contraintes imposées.

**Remarques :**

- Le score final est normalisé de 0 à 1 000 000, au lieu de 0 à 1
- l'intersection de polygones est comptée 2 fois
- le score total est toujours nul si les conditions imposées sur la sortie ne sont pas respectées
- Vous pouvez remarquer que votre solution au premier exercice est aussi une solution valide à celui-ci

> **Attention :**
>
> - votre solution doit pouvoir résoudre tous les datasets, aucun codage en dur (« hardcoding ») des solutions ne sera toléré.
> - Seul votre meilleur score compte, donc votre score ne peut pas diminuer
> - Les jeux de données sont les mêmes pour tous les participants. Si votre code ne renvoie pas de solution dans le temps imparti (15 secondes par jeu de données), une erreur s'affichera : le score sera de 0 pour ce dataset, et les datasets suivants ne seront pas évalués.

## Exemples

### Exemple 1

À l'entrée :

```
3 12
0 0 5
15 0 5
0 10 3
```

une solution correspondante est :

```
-5,-5;-5,13;20,13;20,-5
```

Cette solution a un score de : 0.411 environ

<p align="center"><img src="img/example1.svg" alt="Visualisation du rectangle minimal" width="360"><br><sub>Visualisation du rectangle minimal</sub></p>

**Remarques :**

- Il n'est pas nécessaire d'utiliser `S` segments, `S` est une limite supérieure
- Chaque polygone doit être fermé (le dernier point se connecte automatiquement au premier)
- Les coordonnées peuvent être des nombres flottants

### Exemple 2

À l'entrée :

```
3 12
0 0 5
15 0 5
0 10 3
```

une solution correspondante est :

```
-5.0,-5.0;-5.0,5.0;5.0,5.0;5.0,-5.0
10.0,-5.0;10.0,5.0;20.0,5.0;20.0,-5.0
-3.0,7.0;-3.0,13.0;3.0,13.0;3.0,7.0
```

Cette solution a un score de 411897 environ, c'est donc une meilleure solution au même problème que l'exemple 1 !

<p align="center"><img src="img/example2.svg" alt="Visualisation du découpage" width="360"><br><sub>Visualisation du découpage</sub></p>

**Remarques :**

- Ici, on a utilisé 12 segments au total (4+4+4) ce qui respecte la limite supérieure `S=12`
- Les coordonnées dans la sortie peuvent avoir ou non une décimale, les coordonnées flottantes sont prises en charge
- Chaque ligne représente un polygone complet avec ses sommets dans l'ordre

### Exemple 3

À l'entrée :

```
5 10
2 2 2
2 6 2
4 2 2
8 2 1
8 5 1
```

une solution correspondante est :

```
0,0;0,8;3.2,8;6,3.2;6,0
7,1;9,1;9,6;7,6
```

Cette solution a un score de 761872 environ

<p align="center"><img src="img/example3.svg" alt="Visualisation du découpage en 2 polygones" width="360"><br><sub>Visualisation du découpage en 2 polygones</sub></p>

**Remarques :**

- Ici, on a utilisé 9 segments au total (5+4) ce qui est en dessous de la limite `S=10` de cet exemple, comme annoncé plus tôt, la seule limite inférieure à `S` est 4, il faut faire attention à votre utilisation des segments disponibles pour arriver à un résultat correct
- le premier polygone est convexe et a des segments non alignés avec les axes, ce qui est permis. Les polygones non convexes sont aussi permis.

---

<sub>Visualisations : cercles en orange, polygones en bleu, générées à partir des exemples ci-dessus.</sub>
