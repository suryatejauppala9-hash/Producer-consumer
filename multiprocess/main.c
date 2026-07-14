#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <errno.h>
#include <time.h>
#include <string.h>
#include "buff.h"

#define MUTEX 0
#define EMPTY 1
#define FULL  2
 
union semun {
    int val; 
    struct semid_ds *buf;
    unsigned short *array;
    struct seminfo *__buf; 
};

void perror_exit(const char *msg) { 
    perror(msg);
    exit(EXIT_FAILURE);
} 

void do_semop(int semid, struct sembuf *ops, size_t nops, const char *who_desc) {
    if (semop(semid, ops, nops) == -1) {  
        fprintf(stderr, "[%s] semop failed: %s\n", who_desc, strerror(errno));
        exit(EXIT_FAILURE);
    } 
}

int main() {
    key_t key = ftok(".", 'S');
    if (key == -1) perror_exit("ftok");

    int shmid = shmget(key, sizeof(shared_buffer), IPC_CREAT | 0666);
    if (shmid == -1) perror_exit("shmget");
 
    shared_buffer *buf = (shared_buffer *) shmat(shmid, NULL, 0);
    if (buf == (void *) -1) perror_exit("shmat");

    buffer_init(buf);

    int semid = semget(key, 3, IPC_CREAT | 0666);
    if (semid == -1) perror_exit("semget");
 
    union semun arg;
    unsigned short vals[3];
    vals[MUTEX] = 1;
    vals[EMPTY] = BUFFER_SIZE;
    vals[FULL]  = 0;
    arg.array = vals;
    if (semctl(semid, 0, SETALL, arg) == -1) perror_exit("semctl SETALL");
  
    srand(time(NULL) ^ getpid());

    pid_t p1 = fork();
    if (p1 < 0) perror_exit("fork");
    if (p1 == 0) {  
        const char *who = "Producer-1";
        for (int i = 0; i < 10; ++i) {
            int item = 100 + i;
            struct sembuf ops_p[2] = { { EMPTY, -1, 0 }, { MUTEX, -1, SEM_UNDO } };
            printf("[%s %d] wanting to produce %d\n", who, getpid(), item);
            fflush(stdout);
            do_semop(semid, ops_p, 2, who);

            buffer_put(buf, item);
            printf("[%s %d] produced %d (in=%d out=%d)\n", who, getpid(), item, buf->in, buf->out);
            fflush(stdout);  

            struct sembuf ops_v[2] = { { MUTEX, 1, SEM_UNDO }, { FULL, 1, 0 } };
            do_semop(semid, ops_v, 2, who);

            usleep((rand() % 400 + 100) * 1000);
        }
        shmdt(buf);
        exit(0);  
    }

    pid_t p2 = fork();
    if (p2 < 0) perror_exit("fork");
    if (p2 == 0) {
        const char *who = "Producer-2";
        for (int i = 0; i < 10; ++i) { 
            int item = 200 + i;
            struct sembuf ops_p[2] = { { EMPTY, -1, 0 }, { MUTEX, -1, SEM_UNDO } };
            printf("[%s %d] wanting to produce %d\n", who, getpid(), item);
            fflush(stdout);
            do_semop(semid, ops_p, 2, who);

            buffer_put(buf, item);
            printf("[%s %d] produced %d (in=%d out=%d)\n", who, getpid(), item, buf->in, buf->out);
            fflush(stdout);

            struct sembuf ops_v[2] = { { MUTEX, 1, SEM_UNDO }, { FULL, 1, 0 } };
            do_semop(semid, ops_v, 2, who);

            usleep((rand() % 400 + 100) * 1000);
        }
        shmdt(buf);
        exit(0);
    } 

    pid_t pc = fork();
    if (pc < 0) perror_exit("fork");
    if (pc == 0) {
        const char *who = "Consumer";
        for (int i = 0; i < 20; ++i) {
            struct sembuf ops_p[2] = { { FULL, -1, 0 }, { MUTEX, -1, SEM_UNDO } };
            printf("[%s %d] wanting to consume\n", who, getpid()); 
            fflush(stdout);
            do_semop(semid, ops_p, 2, who);

            int item = buffer_get(buf);
            printf("[%s %d] consumed %d (in=%d out=%d)\n", who, getpid(), item, buf->in, buf->out);
            fflush(stdout);

            struct sembuf ops_v[2] =  { { MUTEX, 1, SEM_UNDO }, { EMPTY, 1, 0 } };
            do_semop(semid, ops_v, 2, who);

            usleep((rand() % 500 + 100) * 1000);
        }
        shmdt(buf);
        exit(0);
    }

    int status; 
    for (int i =  0; i < 3; ++i) {
        pid_t w = wait(&status);
        if (w == -1) perror_exit("wait");
        printf("[Parent] child %d finished with status %d\n", w, WEXITSTATUS(status));
    }

    if (semctl(semid, 0, IPC_RMID) == -1) perror_exit("semctl IPC_RMID");
    if (shmdt(buf) == -1) perror_exit("shmdt");
    if (shmctl(shmid, IPC_RMID, NULL) == -1) perror_exit("shmctl IPC_RMID");

    printf("[Parent] cleaned up semaphores and shared memory. Exiting.\n");
    return 0;
}
