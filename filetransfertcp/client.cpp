#include <bits/stdc++.h>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(clientSocket, (sockaddr*)&server, sizeof(server));

    ifstream file("sample.txt", ios::binary);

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
                cout << "Sending failed!" << endl;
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
