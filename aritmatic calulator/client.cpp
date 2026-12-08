#include <bits/stdc++.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main()
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cerr << "WSAStartup failed" << endl;
        return 1;
    }

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket == INVALID_SOCKET)
    {
        cerr << "Socket creation failed" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);

    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (serverAddress.sin_addr.s_addr == INADDR_NONE)
    {
        cerr << "Invalid IP address" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    if (connect(clientSocket, (sockaddr*)&serverAddress, sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cerr << "Connection failed. Make sure server.cpp is running first." << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    string operation;
    double firstNumber = 0, secondNumber = 0;

    cout << "Enter operation (ADD/SUB/MUL/DIV/SIN/COS/TAN): ";
    cin >> operation;

    cout << "Enter first number: ";
    cin >> firstNumber;

    if (operation == "ADD" || operation == "SUB" || operation == "MUL" || operation == "DIV")
    {
        cout << "Enter second number: ";
        cin >> secondNumber;
    }

    string message = operation + " " + to_string(firstNumber) + " " + to_string(secondNumber);

    if (send(clientSocket, message.c_str(), static_cast<int>(message.size()), 0) == SOCKET_ERROR)
    {
        cerr << "Send failed" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    char buffer[100] = {0};
    int received = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (received > 0)
    {
        buffer[received] = '\0';
        cout << "Server Result: " << buffer << endl;
    }

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
