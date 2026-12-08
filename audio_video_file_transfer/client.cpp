// Wireshark Filter: tcp.port == 8080

#include <bits/stdc++.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main(int argc, char* argv[])
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    // Convert IP address from string to binary form
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (server.sin_addr.s_addr == INADDR_NONE)
    {
        cout << "Invalid IP address!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    if (connect(clientSocket, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed! Start the server first." << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    string filename;

    if (argc > 1)
    {
        filename = argv[1];
    }
    else
    {
        cout << "Enter file name (song.mp3 / video.mp4): ";
        cin >> filename;
    }

    ifstream file(filename, ios::binary);

    if (!file)
    {
        cout << "File not found!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    char buffer[1024];

    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0)
    {
        int bytes = file.gcount();
        int sent = 0;

        while (sent < bytes)
        {
            int n = send(clientSocket, buffer + sent, bytes - sent, 0);

            if (n <= 0)
            {
                cout << "Transfer failed!" << endl;
                file.close();
                closesocket(clientSocket);
                WSACleanup();
                return 1;
            }

            sent += n;
        }
    }

    cout << "File sent successfully!" << endl;

    file.close();
    shutdown(clientSocket, SD_SEND);
    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
