# Projet C-WildWater

## Description générale

Ce projet a pour objectif de développer une application permettant de synthétiser et d’analyser des données issues d’un système de distribution d’eau potable. Les données sont fournies sous la forme d’un fichier CSV de grande taille (plusieurs millions de lignes), représentant une topologie simplifiée mais réaliste du réseau de distribution d’eau en France.

Le traitement des données repose sur :

* un **script Shell**, point d’entrée de l’application,
* un **programme en langage C**, chargé d’effectuer les calculs intensifs afin de garantir de bonnes performances.

Les données manipulées décrivent le cheminement de l’eau depuis les **sources**, à travers les **usines de traitement**, les **espaces de stockage**, les réseaux de **distribution**, jusqu’aux **usagers finaux**, en tenant compte des pertes (fuites) sur chaque tronçon.

---

## Objectifs du projet

L’application permet de réaliser deux types de traitements principaux :

### 1. Histogrammes des performances des usines

Pour chaque usine de traitement, le programme peut calculer **une seule** des valeurs suivantes (au choix de l’utilisateur) :

* la **capacité maximale de traitement** annuelle,
* le **volume total capté** depuis les sources,
* le **volume réellement traité**, tenant compte des fuites entre les sources et les usines.

Les résultats sont :

* exportés dans un fichier de données ,
* triés par identifiant d’usine (ordre alphabétique inverse),
* utilisés par le script Shell pour générer deux histogrammes :

  * les **50 plus petites usines**,
  * les **10 plus grandes usines**.

Les histogrammes sont générés au format **PNG**, avec titres, légendes et unités appropriées.

### 2. Calcul des pertes d’eau d’une usine

Pour une usine donnée, le programme calcule le **volume total d’eau perdu** sur l’ensemble de son réseau aval, depuis la sortie de l’usine jusqu’aux usagers.

Résultat attendu :

* un volume de pertes exprimé en **millions de m³ par an (M.m³/an)**,
* la valeur **-1** si l’identifiant de l’usine est introuvable.

Chaque calcul est ajouté à un fichier d’historique suffixé en `.dat`.




### Commandes disponibles

#### Histogrammes des usines


bash main.sh <fichier_donnees.csv> histo max
bash main.sh <fichier_donnees.csv> histo src
bash main.sh <fichier_donnees.csv> histo real


* `max`  : capacité maximale de traitement
* `src`  : volume total capté par les sources
* `real` : volume réellement traité

#### Calcul des fuites d’une usine


bash main.sh <fichier_donnees.csv> leaks "Facility complex #RH400057F"


L’identifiant de l’usine doit être complet et respecter la casse.


