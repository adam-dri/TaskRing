#ifndef MANAGER_H
#define MANAGER_H

#include "ipc.h"

/**
 * Exécute le manager : Lit les tâches depuis un fichier et les ajoute dans la mémoire partagée.
 *
 * @param memoire     : Pointeur vers la mémoire partagée.
 * @param fd_ecriture : Descripteur de fichier pour écrire dans le journal.
 * @return            : void
 */
void executerManager(MemoirePartagee *memoire, int fd_ecriture);

#endif // MANAGER_H
