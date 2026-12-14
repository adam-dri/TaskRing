#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>

#include "ipc.h"


/**
 * Initialisation de l'IPC : Configuration de la mémoire partagée, des sémaphores et du tube.
 *
 * @param memoire    : Pointeur vers la mémoire partagée.
 * @param fd_journal : Descripteurs de fichier pour le journal (tube).
 * @return           : void
 */
void initialiserIPC(MemoirePartagee **memoire, int fd_journal[2]) {
    // Création de la mémoire partagée
    *memoire = mmap(NULL, sizeof(MemoirePartagee), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    if (*memoire == MAP_FAILED) {
        perror("Erreur lors de la création de la mémoire partagée");
        exit(1);
    }

    // Initialisation du tube IPC
    if (pipe(fd_journal) == -1) {
        perror("Erreur lors de la création du pipe.");
        exit(1);
    }

    // Initalisation des buffers circulaires
    (*memoire)->buffer_taches.in = 0;
    (*memoire)->buffer_taches.out = 0;
    (*memoire)->buffer_resultats.in = 0;
    (*memoire)->buffer_resultats.out = 0;

    // Initalisation des sémaphores
    // buffer_taches
    sem_init(&(*memoire)->buffer_taches.mutex, 1, 1);
    sem_init(&(*memoire)->buffer_taches.empty, 1, TAILLE_BUFFER);
    sem_init(&(*memoire)->buffer_taches.full, 1, 0);
    // Buffer_resultats
    sem_init(&(*memoire)->buffer_resultats.mutex, 1, 1);
    sem_init(&(*memoire)->buffer_resultats.empty, 1, TAILLE_BUFFER);
    sem_init(&(*memoire)->buffer_resultats.full, 1, 0);
}


/**
 * Nettoyage de l'IPC : Destruction des sémaphores et libération de la mémoire partagée.
 *
 * @param memoire    : Pointeur vers la mémoire partagée.
 * @return           : void
 */
void nettoyerIPC(MemoirePartagee *memoire) {
    sem_destroy(&memoire->buffer_taches.mutex);
    sem_destroy(&memoire->buffer_taches.empty);
    sem_destroy(&memoire->buffer_taches.full);

    sem_destroy(&memoire->buffer_resultats.mutex);
    sem_destroy(&memoire->buffer_resultats.empty);
    sem_destroy(&memoire->buffer_resultats.full);

    // Supprimer les mappages
    if (munmap(memoire, sizeof(MemoirePartagee)) == -1) {
        perror("Erreur lors de la suppression du mappage.");
    }
}
