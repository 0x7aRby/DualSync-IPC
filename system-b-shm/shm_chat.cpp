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
        string out;
        if (sem_lock(sem)) {

            if (shm->count - last_seen > MAX_MESSAGES)
                last_seen = shm->count - MAX_MESSAGES;
            while (last_seen < shm->count) {
                int idx = last_seen % MAX_MESSAGES;
                if (shm->messages[idx].sender_pid != my_pid) {
                    if (!out.empty()) out += "\n";
                    out += shm->messages[idx].text;
                }
                last_seen++;
            }
            sem_unlock(sem);
        }
        if (!out.empty()) {
            cout << "\r" << out << "\n> " << flush;
        }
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

    if (!sem_lock(sem)) {
        perror("sem_lock");
        sem_close(sem);
        return 1;
    }

    bool created = false;
    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_EXCL | O_RDWR, 0666);
    if (shm_fd >= 0) {
        created = true;
        ftruncate(shm_fd, sizeof(ChatMemory));
    } else {
        shm_fd = shm_open(SHM_NAME, O_RDWR, 0666);

        struct stat st{};
        if (shm_fd >= 0 && fstat(shm_fd, &st) == 0 &&
            st.st_size != (off_t)sizeof(ChatMemory)) {
            close(shm_fd);
            shm_unlink(SHM_NAME);
            shm_fd = shm_open(SHM_NAME, O_CREAT | O_EXCL | O_RDWR, 0666);
            if (shm_fd >= 0) {
                created = true;
                ftruncate(shm_fd, sizeof(ChatMemory));
            }
        }
    }

    if (shm_fd < 0) {
        sem_unlock(sem);
        perror("shm_open");
        sem_close(sem);
        return 1;
    }

    ChatMemory* shm = (ChatMemory*)mmap(nullptr, sizeof(ChatMemory),
                                        PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (shm == MAP_FAILED) {
        sem_unlock(sem);
        close(shm_fd);
        perror("mmap");
        sem_close(sem);
        return 1;
    }

    if (created) {
        memset(shm, 0, sizeof(ChatMemory));
    }

    shm->active_users++;
    int start_index = shm->count;
    sem_unlock(sem);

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
        shm_publish(shm, sem, my_pid, full.c_str());
    }

    running = false;
    if (recv_thread.joinable()) recv_thread.join();


    if (sem_lock(sem)) {
        if (shm->active_users > 0) shm->active_users--;
        bool last = (shm->active_users == 0);
        if (last) {
            shm_unlink(SHM_NAME);
            sem_unlink(SEM_NAME);
        }
        sem_unlock(sem);
    }

    munmap(shm, sizeof(ChatMemory));
    close(shm_fd);
    sem_close(sem);
    return 0;
}
