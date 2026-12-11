#include <iostream>
#include <string>
#include <cstring>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "common.h"
#include <thread>

#pragma comment(lib, "Ws2_32.lib")

using namespace std;



SOCKET start_server(int port) {
    
    // grab a fresh TCP socket
    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == INVALID_SOCKET) {
        cerr << "Failed to create socket" << endl;
        return INVALID_SOCKET;
    }

    // setup server address IP & Port
    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(static_cast<u_short>(port)); // fix intgers reverse gpu & network
    address.sin_addr.s_addr = INADDR_ANY;

    // bind socket to port
    if (bind(
            server_fd,
            reinterpret_cast<struct sockaddr*>(&address),
            static_cast<int>(sizeof(address))
        ) == SOCKET_ERROR) {
        cerr << "[Server] Port " << port << " is already in use" << endl;
        closesocket(server_fd);
        return INVALID_SOCKET;
    }

    // listen for incoming connections
    if (listen(server_fd, 3) == SOCKET_ERROR) {
        cerr << "[Server] Failed to listen" << endl;
        closesocket(server_fd);
        return INVALID_SOCKET;
    }

    cout << "[Server] Listening on port " << port << "..." << endl;
    return server_fd;
}


// Wait and accept incoming client connection
SOCKET accept_client(SOCKET server_fd) {
    struct sockaddr_in client_addr;
    int addrlen = sizeof(client_addr);
    
    // Program pauses here until a client connects
    SOCKET client_fd = accept(
        server_fd,
        reinterpret_cast<struct sockaddr*>(&client_addr),
        &addrlen
    );

    if (client_fd == INVALID_SOCKET) {
        cerr << "[Server] Failed to accept client" << endl;
        return INVALID_SOCKET;
    }
    cout << "[Server] Client connected successfully" << endl;
    return client_fd;
}

// Read incoming message and print it out
void handle_client(SOCKET client_fd, int client_id) {
    char buffer[BUFFER_SIZE] = {0};
    while (true) {
        // Clear buffer before read
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_read = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
        // error occurred
        if (bytes_read <= 0) {
            cout << "[Server] Client " << client_id << " disconnected" << endl;
            break;
        }
        cout << "[ Client " << client_id << "] : " << buffer << endl;
    }

    closesocket(client_fd);
}

int main() {
    // Winsock must be initialized before using sockets.
    WSADATA wsa_data;
    int wsa_status = WSAStartup(MAKEWORD(2, 2), &wsa_data);

    if (wsa_status != 0) {
        cerr << "[Server] Failed to initialize Winsock" << endl;
        return 1;
    }

    SOCKET server_fd = start_server(PORT);

    if (server_fd == INVALID_SOCKET) {
        WSACleanup();
        return 1;
    }

    int client_counter = 0;

    while(true){
    SOCKET client_fd = accept_client(server_fd);

    if (client_fd == INVALID_SOCKET) {
        break;
    }

    client_counter++;

    cout << "[Server] Client " << client_counter << " joined the chat" << endl;

    thread(handle_client, client_fd, client_counter).detach();
    }
    
    closesocket(server_fd);
    WSACleanup();
    return 0;
}


