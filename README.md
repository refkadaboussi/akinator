# akinator
# 🎮 Akinator – Jeu de devinettes en langage C

## 📌 Présentation du projet

**Akinator** est une application développée en langage C. Son objectif est de deviner le mot auquel pense l'utilisateur (animal, personne ou objet) en posant une série de questions auxquelles il faut répondre par **Oui (1)** ou **Non (0)**.

Le programme utilise des structures de données et des algorithmes pour gérer les questions, enregistrer les réponses et rechercher le résultat correspondant.

## 🎯 Objectifs

- Manipuler les structures de données en langage C.
- Comprendre le fonctionnement d'un arbre binaire.
- Utiliser une file FIFO pour gérer les réponses.
- Lire et écrire dans des fichiers texte.
- Gérer dynamiquement la mémoire avec `malloc()` et `free()`.
- Organiser un projet en plusieurs fonctions.

## 🛠️ Technologies utilisées

- **Langage :** C
- **Compilateur :** GCC
- **Interface :** Console
- **Sauvegarde :** Fichiers texte (`.txt`)
- **Environnement :** Windows / Linux

## 📂 Structure du projet

```text
Akinator/
│
├── main.c
├── questions.txt
├── mots.txt
└── README.md
```

## ⚙️ Structures de données utilisées

### 1. Arbre binaire

Chaque nœud contient une question et deux pointeurs :

- Gauche : réponse NON (0).
- Droite : réponse OUI (1).

### 2. File FIFO

La file permet de stocker les réponses de l'utilisateur dans leur ordre d'arrivée.

- `enfiler()` : ajouter une réponse.
- `defiler()` : retirer une réponse.

## 📚 Concepts étudiés

- Structures en C (`struct`)
- Arbres binaires
- Listes chaînées
- Files FIFO
- Allocation dynamique
- Pointeurs
- Récursivité
- Manipulation des fichiers
- Recherche de données



