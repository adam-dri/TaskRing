#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

#include "ipc.h"
#include "logger.h"


/**
 * Exécute le logger : Lit les messages du tube et les écrit dans le fichier de journalisation.
 *
 * @param fd_lecture  : Descripteur de fichier pour lire depuis le tube.
 * @return            : void
 */
void executerLogger(int fd_lecture) {
    int fd_ecriture = open("logs/execution.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd_ecriture == -1) {
        perror("Erreur lors de l'ouverture du fichier execution.log");
        exit(1);
    }

    char tampon[TAILLE_MESSAGE];
    ssize_t octets_lus;

    // Lire les messages du pipe et les écrire dans le fichier execution.log
    while ((octets_lus = read(fd_lecture, tampon, sizeof(tampon))) > 0) {
        write(fd_ecriture, tampon, octets_lus);
    }

    close(fd_ecriture);
    close(fd_lecture);
    exit(0);
}


/**
 * Envoie un message au logger : Écrit une chaîne de caractères formatée dans le tube.
 *
 * @param fd_ecriture : Descripteur de fichier pour écrire dans le journal.
 * @param message     : Message à envoyer.
 * @return            : void
 */
void envoyerLog(int fd_ecriture, const char *message) {
    write(fd_ecriture, message, strlen(message));
}
