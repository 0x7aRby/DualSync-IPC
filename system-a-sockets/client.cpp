#include <iostream>
#include <string>
#include <cstring>
#include <thread>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include "common.h"

using namespace std;

void receive_loop(int sock_fd) {
    char buffer[BUFFER_SIZE];
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes = read(sock_fd, buffer, BUFFER_SIZE - 1);
        if (bytes <= 0) break;
        cout << "\n" << buffer << "\n> " << flush;
    }
}

int main() {
    string ip, name;
    cout << "Server IP (Enter = 127.0.0.1): ";
    getline(cin, ip);
    if (ip.empty()) ip = "127.0.0.1";

    cout << "Username: ";
    getline(cin, name);

    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serv_addr{};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, ip.c_str(), &serv_addr.sin_addr);

    if (connect(sock_fd, (sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        cout << "Connection failed!\n";
        return 1;
    }

    thread(receive_loop, sock_fd).detach();

    string msg;
    while (true) {
        cout << "> " << flush;
        getline(cin, msg);
        if (msg == "exit") break;
        string full = name + ": " + msg;
        send(sock_fd, full.c_str(), full.size(), 0);
    }

    close(sock_fd);
    return 0;
}