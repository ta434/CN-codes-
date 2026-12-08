#include <bits/stdc++.h>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create client socket
    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    // Server IP address
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    connect(clientSocket, (sockaddr*)&server, sizeof(server));

    // Send message
    string msg = "Hello Server!";
    send(clientSocket, msg.c_str(), msg.size(), 0);

    char buffer[1024] = {0};

    // Receive reply
    recv(clientSocket, buffer, sizeof(buffer), 0);
    cout << "Server says: " << buffer << endl;

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
