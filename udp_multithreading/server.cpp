// Wireshark Filter: udp.port == 8080

#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

CRITICAL_SECTION printMutex;
volatile bool running = true;
volatile bool hasClient = false;
sockaddr_in clientAddress;

DWORD WINAPI receiveMessages(LPVOID lpParam)
{
    SOCKET serverSocket = *(SOCKET*)lpParam;
    char buffer[1024];

    DWORD timeout = 500;
    setsockopt(serverSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    while (running)
    {
        sockaddr_in senderAddress;
        int senderLength = sizeof(senderAddress);

        int bytesReceived = recvfrom(serverSocket, buffer,
                                     sizeof(buffer) - 1, 0,
                                     (sockaddr*)&senderAddress,
                                     &senderLength);

        if (bytesReceived == SOCKET_ERROR)
            continue;

        if (bytesReceived <= 0)
            break;

        buffer[bytesReceived] = '\0';

        clientAddress = senderAddress;
        hasClient = true;

        EnterCriticalSection(&printMutex);
        cout << "\nClient: " << buffer << endl;
        cout << "You: " << flush;
        LeaveCriticalSection(&printMutex);

        if (string(buffer) == "/exit")
            running = false;
    }

    return 0;
}

int main()
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        cout << "Winsock initialization failed!" << endl;
        return 1;
    }

    InitializeCriticalSection(&printMutex);

    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (serverSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        DeleteCriticalSection(&printMutex);
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&serverAddress,
             sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Bind failed!" << endl;
        closesocket(serverSocket);
        DeleteCriticalSection(&printMutex);
        WSACleanup();
        return 1;
    }

    cout << "UDP Server waiting for client..." << endl;

    HANDLE receiver = CreateThread(NULL, 0, receiveMessages,
                                   &serverSocket, 0, NULL);

    while (!hasClient && running)
        Sleep(50);

    string message;

    while (running)
    {
        EnterCriticalSection(&printMutex);
        cout << "You: " << flush;
        LeaveCriticalSection(&printMutex);

        getline(cin, message);

        sendto(serverSocket, message.c_str(),
               (int)message.length(), 0,
               (sockaddr*)&clientAddress,
               sizeof(clientAddress));

        if (message == "/exit")
            running = false;
    }

    if (receiver != NULL)
    {
        WaitForSingleObject(receiver, INFINITE);
        CloseHandle(receiver);
    }

    closesocket(serverSocket);
    DeleteCriticalSection(&printMutex);
    WSACleanup();

    return 0;
}
