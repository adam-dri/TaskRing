#ifndef LOGGER_H
#define LOGGER_H


/**
 * Exécute le logger : Lit les messages du tube et les écrit dans le fichier de journalisation.
 *
 * @param fd_lecture  : Descripteur de fichier pour lire depuis le tube.
 * @return            : void
 */
void executerLogger(int fd_lecture);


/**
 * Envoie un message au logger : Écrit une chaîne de caractères formatée dans le tube.
 *
 * @param fd_ecriture : Descripteur de fichier pour écrire dans le journal.
 * @param message     : Message à envoyer.
 * @return            : void
 */
void envoyerLog(int fd_ecriture, const char *message);

#endif // LOGGER_H
