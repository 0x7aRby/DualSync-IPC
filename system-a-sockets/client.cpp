#include <iostream>
#include <string>
#include <cstring>
#include <csignal>
#include <thread>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include "common.h"

using namespace std;

void receive_loop(int sock_fd) {
    char buffer[BUFFER_SIZE];
    string pending;
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes = read(sock_fd, buffer, BUFFER_SIZE - 1);
        if (bytes <= 0) break;


        pending.append(buffer, bytes);
        size_t pos;
        while ((pos = pending.find('\n')) != string::npos) {
            string line = pending.substr(0, pos);
            pending.erase(0, pos + 1);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (!line.empty()) {
                cout << "\n" << line << "\n> " << flush;
            }
        }
        if (pending.size() > 4096) pending.clear();
    }
}

int main() {
    signal(SIGPIPE, SIG_IGN);

    string ip, name;
    cout << "Server IP (Enter = 127.0.0.1): ";
    getline(cin, ip);
    if (ip.empty()) ip = "127.0.0.1";

    cout << "Username: ";
    getline(cin, name);

    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        cout << "Socket creation failed!\n";
        return 1;
    }

    sockaddr_in serv_addr{};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, ip.c_str(), &serv_addr.sin_addr) <= 0) {
        cout << "Invalid IP address!\n";
        close(sock_fd);
        return 1;
    }

    if (connect(sock_fd, (sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        cout << "Connection failed!\n";
        close(sock_fd);
        return 1;
    }

    thread(receive_loop, sock_fd).detach();

    string msg;
    while (true) {
        cout << "> " << flush;
        if (!getline(cin, msg)) break;
        if (msg == "exit") break;
        if (msg.empty()) continue;
        string full = name + ": " + msg + "\n";
        send(sock_fd, full.data(), full.size(), MSG_NOSIGNAL);
    }

    shutdown(sock_fd, SHUT_RDWR);
    close(sock_fd);
    return 0;
}
