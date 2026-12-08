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

DWORD WINAPI receiveMessages(LPVOID lpParam)
{
    SOCKET clientSocket = *(SOCKET*)lpParam;
    char buffer[1024];

    DWORD timeout = 500;
    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    while (running)
    {
        sockaddr_in senderAddress;
        int senderLength = sizeof(senderAddress);

        int bytesReceived = recvfrom(clientSocket, buffer,
                                     sizeof(buffer) - 1, 0,
                                     (sockaddr*)&senderAddress,
                                     &senderLength);

        if (bytesReceived == SOCKET_ERROR)
            continue;

        if (bytesReceived <= 0)
            break;

        buffer[bytesReceived] = '\0';

        EnterCriticalSection(&printMutex);
        cout << "\nServer: " << buffer << endl;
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

    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    string hello = "HELLO";
    sendto(clientSocket, hello.c_str(), (int)hello.length(), 0,
           (sockaddr*)&serverAddress, sizeof(serverAddress));

    cout << "Connected to UDP Server!" << endl;

    HANDLE receiver = CreateThread(NULL, 0, receiveMessages,
                                   &clientSocket, 0, NULL);

    string message;

    while (running)
    {
        EnterCriticalSection(&printMutex);
        cout << "You: " << flush;
        LeaveCriticalSection(&printMutex);

        getline(cin, message);

        sendto(clientSocket, message.c_str(),
               (int)message.length(), 0,
               (sockaddr*)&serverAddress,
               sizeof(serverAddress));

        if (message == "/exit")
            running = false;
    }

    if (receiver != NULL)
    {
        WaitForSingleObject(receiver, INFINITE);
        CloseHandle(receiver);
    }

    closesocket(clientSocket);
    DeleteCriticalSection(&printMutex);
    WSACleanup();

    return 0;
}
