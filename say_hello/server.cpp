
#include <bits/stdc++.h>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create server socket
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to port 8080
    bind(serverSocket, (sockaddr*)&server, sizeof(server));

    // Wait for client
    listen(serverSocket, 1);
    cout << "Waiting for client..." << endl;

    // Accept client connection
    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    char buffer[1024] = {0};

    // Receive message
    recv(clientSocket, buffer, sizeof(buffer), 0);
    cout << "Client says: " << buffer << endl;

    // Send reply
    string msg = "Hello Client!";
    send(clientSocket, msg.c_str(), msg.size(), 0);

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
