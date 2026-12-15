#include <iostream>
#include <cstring>
#include <csignal>
#include <string>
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


void send_all(int fd, const string &data) {
    size_t sent = 0;
    while (sent < data.size()) {
        ssize_t n = send(fd, data.data() + sent, data.size() - sent, MSG_NOSIGNAL);
        if (n <= 0) break;
        sent += n;
    }
}


void broadcast(int sender_fd, const string &line) {
    lock_guard<mutex> lock(mtx);
    string payload = line + "\n";
    for (int fd : clients) {
        if (fd != sender_fd) {
            send_all(fd, payload);
        }
    }
}

void handle_client(int client_fd) {
    char buffer[BUFFER_SIZE];
    string pending;

    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes = read(client_fd, buffer, BUFFER_SIZE - 1);
        if (bytes <= 0) break;

        pending.append(buffer, bytes);
        size_t pos;
        while ((pos = pending.find('\n')) != string::npos) {
            string line = pending.substr(0, pos);
            pending.erase(0, pos + 1);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            cout << line << endl;
            broadcast(client_fd, line);
        }

        if (pending.size() > 4096) pending.clear();
    }

    lock_guard<mutex> lock(mtx);
    clients.erase(remove(clients.begin(), clients.end(), client_fd), clients.end());
    close(client_fd);
}

int main() {
    signal(SIGPIPE, SIG_IGN);

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        cerr << "Socket creation failed\n";
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        cout << "Bind failed (port busy)\n";
        return 1;
    }
    if (listen(server_fd, 5) < 0) {
        cout << "Listen failed\n";
        return 1;
    }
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
