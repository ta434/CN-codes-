// Wireshark Filter: tcp.port == 8080

#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

CRITICAL_SECTION printMutex;

DWORD WINAPI receiveMessages(LPVOID lpParam)
{
    SOCKET clientSocket = *(SOCKET*)lpParam;
    char buffer[1024];

    while (true)
    {
        int bytesReceived = recv(clientSocket, buffer,
                                 sizeof(buffer) - 1, 0);

        if (bytesReceived <= 0)
        {
            EnterCriticalSection(&printMutex);
            cout << "\nClient disconnected!" << endl;
            LeaveCriticalSection(&printMutex);
            break;
        }

        buffer[bytesReceived] = '\0';

        EnterCriticalSection(&printMutex);
        cout << "\nClient: " << buffer << endl;
        cout << "You: " << flush;
        LeaveCriticalSection(&printMutex);
    }

    return 0;
}

int main()
{
    InitializeCriticalSection(&printMutex);

    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        cout << "Winsock initialization failed!" << endl;
        return 1;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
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
        WSACleanup();
        return 1;
    }

    listen(serverSocket, 5);

    cout << "TCP Server waiting for client..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Client connection failed!" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Client connected!" << endl;

    HANDLE hThread = CreateThread(NULL, 0, receiveMessages, &clientSocket, 0, NULL);

    string message;

    while (true)
    {
        {
            EnterCriticalSection(&printMutex);
            cout << "You: " << flush;
            LeaveCriticalSection(&printMutex);
        }

        getline(cin, message);

        int sent = send(clientSocket, message.c_str(),
                        (int)message.length(), 0);

        if (sent == SOCKET_ERROR)
        {
            cout << "Sending failed!" << endl;
            break;
        }

        if (message == "/exit")
            break;
    }

    shutdown(clientSocket, SD_BOTH);

    if (hThread != NULL)
    {
        WaitForSingleObject(hThread, INFINITE);
        CloseHandle(hThread);
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    DeleteCriticalSection(&printMutex);

    return 0;
}
