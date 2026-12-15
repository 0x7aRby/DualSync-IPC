#include <iostream>
#include <string>
#include <cstring>
#include <cstdio>
#include <thread>
#include <atomic>
#include <chrono>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <unistd.h>
#include "shm_common.h"

using namespace std;

atomic<bool> running(true);


void receive_loop(ChatMemory* shm, sem_t* sem, int last_seen, pid_t my_pid) {
    while (running) {
        sem_wait(sem);
        while (last_seen < shm->count) {
            int idx = last_seen % MAX_MESSAGES;
            if (shm->messages[idx].sender_pid != my_pid) {
                cout << "\r" << shm->messages[idx].text << "\n> " << flush;
            }
            last_seen++;
        }
        sem_post(sem);

        this_thread::sleep_for(chrono::milliseconds(50));
    }
}




int main() {
    string name;
    cout << "Username: ";
    getline(cin, name);
    if (name.empty()) name = "User";

    sem_t* sem = sem_open(SEM_NAME, O_CREAT, 0666, 1);
    if (sem == SEM_FAILED) {
        perror("sem_open");
        return 1;
    }

    sem_wait(sem);


    bool created = false;
    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_EXCL | O_RDWR, 0666);
    if (shm_fd >= 0) {
        created = true;
        ftruncate(shm_fd, sizeof(ChatMemory));
    } else {
        shm_fd = shm_open(SHM_NAME, O_RDWR, 0666);
    }

    if (shm_fd < 0) {
        sem_post(sem);
        perror("shm_open");
        return 1;
    }

    ChatMemory* shm = (ChatMemory*)mmap(nullptr, sizeof(ChatMemory),
                                        PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (shm == MAP_FAILED) {
        sem_post(sem);
        perror("mmap");
        return 1;
    }

    if (created) {
        memset(shm, 0, sizeof(ChatMemory));
    }

    int start_index = shm->count;
    sem_post(sem);

    pid_t my_pid = getpid();
    cout << "[SHM Chat] Ready! (PID: " << my_pid << ")\n";


    thread recv_thread(receive_loop, shm, sem, start_index, my_pid);

    string msg;
    while (running) {
        cout << "> " << flush;
        if (!getline(cin, msg)) break;
        if (msg == "exit") break;
        if (msg.empty()) continue;

        string full = name + ": " + msg;

        sem_wait(sem);
        int idx = shm->count % MAX_MESSAGES;
        shm->messages[idx].sender_pid = my_pid;
        snprintf(shm->messages[idx].text, MSG_SIZE, "%s", full.c_str());
        shm->count++;
        sem_post(sem);
    }

    running = false;
    if (recv_thread.joinable()) recv_thread.join();

    munmap(shm, sizeof(ChatMemory));
    close(shm_fd);
    sem_close(sem);
    return 0;
}