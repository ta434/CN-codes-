#include <bits/stdc++.h>
#include <winsock2.h>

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

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET)
    {
        cerr << "Socket creation failed" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&serverAddress, sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cerr << "Bind failed" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    if (listen(serverSocket, 1) == SOCKET_ERROR)
    {
        cerr << "Listen failed" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Waiting for client..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);
    if (clientSocket == INVALID_SOCKET)
    {
        cerr << "Accept failed" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    char buffer[100] = {0};
    int received = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (received <= 0)
    {
        cerr << "No data received" << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    buffer[received] = '\0';

    string operation;
    double firstNumber = 0, secondNumber = 0;
    stringstream inputStream(buffer);
    inputStream >> operation >> firstNumber >> secondNumber;

    double answer = 0;
    string errorMessage;

    if (operation == "ADD")
        answer = firstNumber + secondNumber;
    else if (operation == "SUB")
        answer = firstNumber - secondNumber;
    else if (operation == "MUL")
        answer = firstNumber * secondNumber;
    else if (operation == "DIV")
    {
        if (secondNumber == 0)
            errorMessage = "Error: Division by zero";
        else
            answer = firstNumber / secondNumber;
    }
    else if (operation == "SIN")
        answer = sin(firstNumber * 3.141592653589793 / 180.0);
    else if (operation == "COS")
        answer = cos(firstNumber * 3.141592653589793 / 180.0);
    else if (operation == "TAN")
        answer = tan(firstNumber * 3.141592653589793 / 180.0);
    else
        errorMessage = "Error: Invalid operation";

    string result = errorMessage.empty()
                        ? to_string(answer)
                        : errorMessage;

    send(clientSocket, result.c_str(), static_cast<int>(result.size()), 0);

    cout << "Result: " << result << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
