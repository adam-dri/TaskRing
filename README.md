## 1. Description du projet

TP2 - Communication Interprocessus.

Un gestionnaire de traitements parallèles composé d'un Manager, d'un pool de trois travailleurs, d'un Collecteur et d'un système de journalisation. Les processus communiquent exclusivement par des mécanismes IPC.

## 2. Comment exécuter

- **Compilation** : Tapez `make` pour créer l'exécutable `tp2_ipc`.
- **Exécution** : Lancez avec `./tp2_ipc`.
- **Nettoyage** : Tapez `make clean` pour tout nettoyer (exécutable, résultats et journal).

## 3. Architecture

```
Manager → Buffer des tâches → Workers → Buffer des résultats → Collecteur → Journal
```

## 4. Fonctionnement

- Le Manager lit les tâches depuis un fichier `jobs.txt`.
- Les Workers récupèrent et exécutent les tâches.
- Le Collecteur enregistre les résultats.
- Chaque événement est inscrit dans un fichier journal.

## 5. Implémentation

Deux buffers circulaires : `buffer_taches` et `buffer_resultats`, chacun avec un tableau fixe, des indices `in`/`out` et une synchronisation par `mutex`, `empty` et `full`.

## 6. Choix techniques

Trois mécanismes IPC ont été utilisés :

1. **Mémoire partagée (mmap)** : Je l'ai utilisée pour créer l'espace des deux buffers circulaires. C'était la façon la plus simple de partager les données entre tous les processus créés avec `fork()`.

2. **Sémaphores POSIX** : Pour la synchronisation, j'ai utilisé les sémaphores (`mutex`, `empty`, `full`). Ça permet de bloquer l'accès aux buffers quand il faut et d'éviter les problèmes de concurrence comme les interblocages.

3. **Tubes anonymes (Pipes)** : J'ai mis un tube en place pour que le Manager, les Workers et le Collecteur puissent envoyer leurs messages au Logger facilement.

**Le travail des Workers** : Pour simuler le traitement d'une tâche, j'ai juste fait une petite fonction mathématique (hachage) avec une boucle et des modulos.
