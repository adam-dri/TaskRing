CC = gcc
CFLAGS = -Wall -Wextra -std=gnu99 -pthread

tp2_ipc: main.c manager.c worker.c ipc.c logger.c
	$(CC) $(CFLAGS) -o tp2_ipc main.c manager.c worker.c ipc.c logger.c -lrt

clean:
	rm -f tp2_ipc
	rm -f logs/execution.log
	rm -f output/results.txt
