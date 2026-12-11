#include <iostream>
#include <string>
#include <cstring>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "common.h"

#pragma comment(lib, "Ws2_32.lib")

using namespace std;


SOCKET connect_to_server(const char* server_ip, int port) {
    // Create client socket (IPv4, TCP)
    SOCKET sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd == INVALID_SOCKET) {
        cerr << "[Client] Failed to create socket" << endl;
        return INVALID_SOCKET;
    }

    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(static_cast<u_short>(port));

    if (InetPtonA(AF_INET, server_ip, &serv_addr.sin_addr) <= 0) {
        cerr << "[Client] Invalid address" << endl;
        closesocket(sock_fd);
        return INVALID_SOCKET;
    }


    int status = connect(
        sock_fd,
        reinterpret_cast<struct sockaddr*>(&serv_addr),
        static_cast<int>(sizeof(serv_addr))
    );

    if (status == SOCKET_ERROR) {
        cerr << "[Client] Connection failed" << endl;
        closesocket(sock_fd);
        return INVALID_SOCKET;
    }

    cout << "[Client] Connected to server successfully" << endl;
    return sock_fd;
}




void send_message(SOCKET sock_fd, const string& msg) {
    int status = send(
        sock_fd,
        msg.c_str(),
        static_cast<int>(msg.length()),
        0
    );

    if (status == SOCKET_ERROR) {
        cerr << "[Client] Failed to send message" << endl;
        return;
    }

    cout << "[Client Sent] : " << msg << endl;
}

int main() {
    // Winsock must be initialized before using sockets.
    WSADATA wsa_data;
    int wsa_status = WSAStartup(MAKEWORD(2, 2), &wsa_data);

    if (wsa_status != 0) {
        cerr << "[Client] Failed to initialize Winsock" << endl;
        return 1;
    }

    cout << "--- Chat Client Starting ---" << endl;

    SOCKET sock_fd = connect_to_server("127.0.0.1", PORT);

    if (sock_fd == INVALID_SOCKET) {
        WSACleanup();
        return 1;
    }

    // - Only for testing
    // string message = "Hello from Client";
    // send_message(sock_fd, message);

    string message;
    while(true) {
        cout << "> ";
        getline(cin, message);

        if(message == "exit") {
            cout << "[Client] Exiting..." << endl;
            break;
        }

        if(message.empty()) {
            continue;
        }

        send_message(sock_fd, message);

    }
    
    closesocket(sock_fd);
    WSACleanup();

    cout << "--- Client end ---" << endl;
    return 0;
}

