#ifndef IPC_H
#define IPC_H

#include <semaphore.h>

// Tailles fixes pour les buffers
#define TAILLE_BUFFER 10
#define TAILLE_MESSAGE 256


// Structure pour Buffer circulaire
typedef struct {
    int donnees[TAILLE_BUFFER]; // Tableau pour stocker les données
    int in;
    int out;
    sem_t mutex;
    sem_t empty;
    sem_t full;
} BufferCirculaire;

// Structure pour mémoire partagée
typedef struct {
    BufferCirculaire buffer_taches;
    BufferCirculaire buffer_resultats;
} MemoirePartagee;


/**
 * Initialisation de l'IPC : Configuration de la mémoire partagée, des sémaphores et du tube.
 *
 * @param memoire    : Pointeur vers la mémoire partagée.
 * @param fd_journal : Descripteurs de fichier pour le journal (tube).
 * @return           : void
 */
void initialiserIPC(MemoirePartagee **memoire, int fd_journal[2]);


/**
 * Nettoyage de l'IPC : Destruction des sémaphores et libération de la mémoire partagée.
 *
 * @param memoire    : Pointeur vers la mémoire partagée.
 * @return           : void
 */
void nettoyerIPC(MemoirePartagee *memoire);

#endif // IPC_H
