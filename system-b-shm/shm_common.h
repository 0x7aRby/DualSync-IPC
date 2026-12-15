#ifndef SHM_COMMON_H
#define SHM_COMMON_H

#include <sys/types.h>
#include <semaphore.h>
#include <time.h>
#include <errno.h>
#include <stdio.h>

#define SHM_NAME "/dualsync_shm"
#define SEM_NAME "/dualsync_sem"
#define MAX_MESSAGES 64
#define MSG_SIZE 256
#define SEM_LOCK_TIMEOUT_SEC 3

struct ChatMessage {
    pid_t sender_pid;
    char text[MSG_SIZE];
};

struct ChatMemory {
    int count;
    int active_users;
    ChatMessage messages[MAX_MESSAGES];
};


static inline bool sem_lock(sem_t *sem) {
    struct timespec ts;
    for (int attempt = 0; attempt < 2; ++attempt) {
        clock_gettime(CLOCK_REALTIME, &ts);
        ts.tv_sec += SEM_LOCK_TIMEOUT_SEC;
        if (sem_timedwait(sem, &ts) == 0) return true;
        if (errno != ETIMEDOUT) return false;
        sem_post(sem);
    }
    return false;
}

static inline void sem_unlock(sem_t *sem) {
    sem_post(sem);
}

static inline void shm_publish(ChatMemory *shm, sem_t *sem, pid_t sender, const char *text) {
    if (!sem_lock(sem)) return;
    int idx = shm->count % MAX_MESSAGES;
    shm->messages[idx].sender_pid = sender;
    snprintf(shm->messages[idx].text, MSG_SIZE, "%s", text);
    shm->count++;
    sem_unlock(sem);
}

#endif
