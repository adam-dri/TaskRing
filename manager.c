#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "ipc.h"
#include "manager.h"
#include "logger.h"


/**
 * Exécute le manager : Lit les tâches depuis un fichier et les ajoute dans la mémoire partagée.
 *
 * @param memoire     : Pointeur vers la mémoire partagée.
 * @param fd_ecriture : Descripteur de fichier pour écrire dans le journal.
 * @return            : void
 */
void executerManager(MemoirePartagee *memoire, int fd_ecriture) {
    // Overture du fichier de tâches.
    FILE *fichier_taches = fopen("input/jobs.txt", "r");
    if (fichier_taches == NULL) {
        perror("Erreur lors de l'ouverture de input/jobs.txt");
        exit(1);
    }

    int id_tache;
    char message_log[TAILLE_MESSAGE];

    envoyerLog(fd_ecriture, "Manager: Début de l'exécution des tâches.\n");

    // Lecture des tâches depuis le fichier et ajout dans la mémoire partagée.
    while (fscanf(fichier_taches, "%d", &id_tache) == 1) {
        // Sémaphore Producteur.

        // Attendre une case vide.
        sem_wait(&memoire->buffer_taches.empty);
        // Verrouiller le buffer
        sem_wait(&memoire->buffer_taches.mutex);

        // Ajouter la tâche.
        memoire->buffer_taches.donnees[memoire->buffer_taches.in] = id_tache;
        memoire->buffer_taches.in = (memoire->buffer_taches.in + 1) % TAILLE_BUFFER;

        // Déverrouiller le buffer
        sem_post(&memoire->buffer_taches.mutex);
        // Signaler qu'une tâche a été ajoutée.
        sem_post(&memoire->buffer_taches.full);

        // Envoyer le log.
        sprintf(message_log, "Manager: Tâche %d ajoutée.\n", id_tache);
        envoyerLog(fd_ecriture, message_log);
    }

    fclose(fichier_taches);

    // Envoyer un signal de fin de tâches aux 3 travailleurs.
    for (int i = 0; i < 3; i++) {
        
        // Attendre une case vide.
        sem_wait(&memoire->buffer_taches.empty);
        // Verrouiller le buffer
        sem_wait(&memoire->buffer_taches.mutex);

        // Indiquer la fin d'une tâche avec -1.
        memoire->buffer_taches.donnees[memoire->buffer_taches.in] = -1;
        memoire->buffer_taches.in = (memoire->buffer_taches.in + 1) % TAILLE_BUFFER;

        // Déverrouiller le buffer
        sem_post(&memoire->buffer_taches.mutex);
        // Signaler qu'une tâche a été ajoutée.
        sem_post(&memoire->buffer_taches.full);
    }

    envoyerLog(fd_ecriture, "Manager: Fin du travail.\n");
    exit(0);
}
