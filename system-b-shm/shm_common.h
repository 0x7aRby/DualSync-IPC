#ifndef SHM_COMMON_H
#define SHM_COMMON_H

#include <sys/types.h>

#define SHM_NAME "/dualsync_shm"
#define SEM_NAME "/dualsync_sem"
#define MAX_MESSAGES 64
#define MSG_SIZE 256

struct ChatMessage {
    pid_t sender_pid;
    char text[MSG_SIZE];
};

struct ChatMemory {
    int count; // msgs counter
    ChatMessage messages[MAX_MESSAGES];  // Ring Buffer لآخر 64 ماسج
};

#endif