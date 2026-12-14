#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "ipc.h"
#include "logger.h"
#include "worker.h"


/**
 * Hache une tâche : Algorithme simple simulant un travail sur le processeur.
 *
 * @param valeur      : Valeur entière de la tâche à hacher.
 * @return            : La valeur hachée finale.
 */
static int hacherTache(int valeur) {
    int hash = 10;

    while (valeur > 0) {
        int chiffre = valeur % 10;
        hash = hash * 31 + chiffre;
        valeur = valeur / 10;
    }

    return hash % 1000000;
}


/**
 * Exécute le worker : Lit les tâches de la mémoire partagée, les hache et insère les résultats.
 *
 * @param memoire     : Pointeur vers la mémoire partagée.
 * @param fd_ecriture : Descripteur de fichier pour écrire dans le journal.
 * @return            : void
 */
void executerWorker(MemoirePartagee *memoire, int fd_ecriture) {
    int tache;
    int resultat;
    char message_log[TAILLE_MESSAGE];

    // Log du démarrage du processus worker
    sprintf(message_log, "Worker %d: Démarrage du processus worker.\n", getpid());
    envoyerLog(fd_ecriture, message_log);

    while(1) {
        // Sémaphore Consommateur
        // Attendre une tâche.
        sem_wait(&memoire->buffer_taches.full);
        // Vérrouiler le buffer des tâches.
        sem_wait(&memoire->buffer_taches.mutex);

        // Récupérer la tâche du buffer.
        tache = memoire->buffer_taches.donnees[memoire->buffer_taches.out];
        memoire->buffer_taches.out = (memoire->buffer_taches.out + 1) % TAILLE_BUFFER;

        // Déverrouiller le buffer des tâches.
        sem_post(&memoire->buffer_taches.mutex);
        // Signaler une case vide.
        sem_post(&memoire->buffer_taches.empty);

        // Condition d'arrêt : Transmettre le signal au collecteur.
        if (tache == -1) {
            // Log de la fin du processus worker
            sem_wait(&memoire->buffer_resultats.empty);
            sem_wait(&memoire->buffer_resultats.mutex);

            memoire->buffer_resultats.donnees[memoire->buffer_resultats.in] = -1;
            memoire->buffer_resultats.in = (memoire->buffer_resultats.in + 1) % TAILLE_BUFFER;

            sem_post(&memoire->buffer_resultats.mutex);
            sem_post(&memoire->buffer_resultats.full);

            sprintf(message_log, "Worker %d: Fin du processus worker.\n", getpid());
            envoyerLog(fd_ecriture, message_log);
            exit(0);
    }

    // Traitement de la tâche.
    resultat = hacherTache(tache);

    // Log du résultat de la tâche.
    sprintf(message_log, "Worker %d a haché %d en %d.\n", getpid(), tache, resultat);
    envoyerLog(fd_ecriture, message_log);

    // Sémaphore Producteur
    // Attendre une case vide.
    sem_wait(&memoire->buffer_resultats.empty);
    // Vérrouiller le buffer des résultats.
    sem_wait(&memoire->buffer_resultats.mutex);

    // Insérer le résultat.
    memoire->buffer_resultats.donnees[memoire->buffer_resultats.in] = resultat;
    memoire->buffer_resultats.in = (memoire->buffer_resultats.in + 1) % TAILLE_BUFFER;

    // Déverrouiller le buffer des résultats.
    sem_post(&memoire->buffer_resultats.mutex);
    // Signaler un résultat disponible.
    sem_post(&memoire->buffer_resultats.full);
    }
}
