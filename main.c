#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#include "ipc.h"
#include "logger.h"
#include "manager.h"
#include "worker.h"


/**
 * Point d'entrée du programme.
 *
 * @return  : Code de retour (0 si succès).
 */
int main() {
    MemoirePartagee *memoire = NULL;
    int fd_journal[2];

    // Initialiser l'IPC.
    initialiserIPC(&memoire, fd_journal);

    pid_t pid_logger, pid_manager;
    pid_t pid_workers[3];

    // Créer le processus logger.
    pid_logger = fork();
    if (pid_logger < 0) {
        perror("Erreur lors du fork logger.");
        exit(1);
    } else if (pid_logger == 0) {
        // Processus fils du logger.
        close(fd_journal[1]); // Fermer l'extrémité d'écriture.
        executerLogger(fd_journal[0]);
    }

    // Créer le processus manager.
    pid_manager = fork();
    if (pid_manager < 0) {
        perror("Erreur lors du fork manager.");
        exit(1);
    } else if (pid_manager == 0) {
        // Processus fils du manager.
        close(fd_journal[0]); // Fermer l'extrémité de lecture.
        executerManager(memoire, fd_journal[1]);
    }

    // Créer les processus workers.
    for (int i = 0; i < 3; i++) {
        pid_workers[i] = fork();
        if (pid_workers[i] < 0) {
            perror("Erreur lors du fork worker.");
            exit(1);
        } else if (pid_workers[i] == 0) {
            close(fd_journal[0]);
            executerWorker(memoire, fd_journal[1]);
        }
    }

    // Fermer le descripteur de fichier dans le processus parent.
    close(fd_journal[0]);

    // Collecteur
    FILE *fichier_resultats = fopen("output/results.txt", "w");
    if (fichier_resultats == NULL) {
        perror("Erreur lors de l'ouverture de output/results.txt");
        exit(1);
    }

    int resultat;
    int compteur_resultats = 0;

    // Consommateur du buffer_resultats
    while(1) {
        // Attendre un résultat.
        sem_wait(&memoire->buffer_resultats.full);
        // Vérrouiller l'accès au buffer des résultats.
        sem_wait(&memoire->buffer_resultats.mutex);

        resultat = memoire->buffer_resultats.donnees[memoire->buffer_resultats.out];
        memoire->buffer_resultats.out = (memoire->buffer_resultats.out + 1) % TAILLE_BUFFER;

        // Déverrouiller l'accès au buffer des résultats.
        sem_post(&memoire->buffer_resultats.mutex);
        // Signaler une case vide.
        sem_post(&memoire->buffer_resultats.empty);

        // Si -1, un travailleur a terminé.
        if (resultat == -1) {
            compteur_resultats++;
            if (compteur_resultats == 3) {
                break;
            }
            continue;
        }

        // Écrire le résultat dans le fichier.
        fprintf(fichier_resultats, "%d\n", resultat);
        fflush(fichier_resultats);

        // Log du résultat écrit dans le fichier.
        char message_log[TAILLE_MESSAGE];
        sprintf(message_log, "Collecteur: Résultat %d écrit dans le fichier.\n", resultat);
        envoyerLog(fd_journal[1], message_log);
    }

    fclose(fichier_resultats);

    // Fermeture du descripteur d'écriture du journal.
    close(fd_journal[1]);

    // Attendre la fin de tous les processus fils (wait).
    waitpid(pid_manager, NULL, 0); // Manager
    for (int i = 0; i < 3; i++) {
        waitpid(pid_workers[i], NULL, 0); // Workers
    }
    waitpid(pid_logger, NULL, 0); // Logger

    // Nettoyer la mémoire partagée et les sémaphores.
    nettoyerIPC(memoire);

    return 0;
}
