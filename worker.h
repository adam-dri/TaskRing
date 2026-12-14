#ifndef WORKER_H
#define WORKER_H

#include "ipc.h"


/**
 * Exécute le worker : Lit les tâches de la mémoire partagée, les hache et insère les résultats.
 *
 * @param memoire     : Pointeur vers la mémoire partagée.
 * @param fd_ecriture : Descripteur de fichier pour écrire dans le journal.
 * @return            : void
 */
void executerWorker(MemoirePartagee *memoire, int fd_ecriture);

#endif
