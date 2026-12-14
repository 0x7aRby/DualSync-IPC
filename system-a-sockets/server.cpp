#include <iostream>
#include <cstring>
#include <vector>
#include <mutex>
#include <thread>
#include <algorithm>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include "common.h"

using namespace std;

vector<int> clients;
mutex mtx;

void handle_client(int client_fd) {
    char buffer[BUFFER_SIZE];
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes = read(client_fd, buffer, BUFFER_SIZE - 1);
        if (bytes <= 0) break;

        cout << buffer << endl;

        lock_guard<mutex> lock(mtx);
        for (int fd : clients) {
            if (fd != client_fd) {
                send(fd, buffer, bytes, 0);
            }
        }
    }

    lock_guard<mutex> lock(mtx);
    clients.erase(remove(clients.begin(), clients.end(), client_fd), clients.end());
    close(client_fd);
}

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        cout << "Bind failed (port busy)\n";
        return 1;
    }
    listen(server_fd, 5);
    cout << "[Server] Listening on port " << PORT << "...\n";

    while (true) {
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd < 0) continue;

        {
            lock_guard<mutex> lock(mtx);
            clients.push_back(client_fd);
        }
        cout << "[Server] New client connected\n";
        thread(handle_client, client_fd).detach();
    }
}