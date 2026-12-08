// Wireshark Filter: dns

#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

int main()
{
    // STEP 1: Start the Windows networking service.
    // Winsock is required to perform DNS lookup in Windows.

    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        cout << "Winsock initialization failed!" << endl;
        return 1;
    }

    int choice;

    cout << "========== DNS LOOKUP ==========" << endl;
    cout << "1. Domain Name to IP Address" << endl;
    cout << "2. IP Address to Domain Name" << endl;

    cout << "Enter your choice: ";
    cin >> choice;

    // ==========================================
    // CASE 1: DOMAIN NAME TO IP ADDRESS
    // ==========================================

    if (choice == 1)
    {
        char domain[256];

        cout << "Enter domain name: ";
        cin >> domain;

        // This structure stores the information
        // returned by the DNS lookup.

        struct addrinfo hints, *result;

        // Initially set all fields to zero.
        ZeroMemory(&hints, sizeof(hints));

        // We want an IPv4 address.
        hints.ai_family = AF_INET;

        // We are looking for an IP address.
        hints.ai_socktype = SOCK_STREAM;

        // getaddrinfo() converts the domain name
        // into its corresponding IP address.

        struct hostent *host = gethostbyname(domain);

        if (host == NULL)
        {
            cout << "DNS lookup failed!" << endl;
        }
        else
        {
            cout << "\nIP Address(es):" << endl;

            for (char **address = host->h_addr_list;
                 *address != NULL;
                 address++)
            {
                struct in_addr ipAddress;
                ipAddress.s_addr = *(u_long *)*address;
                cout << inet_ntoa(ipAddress) << endl;
            }
        }
    }

    // ==========================================
    // CASE 2: IP ADDRESS TO DOMAIN NAME
    // ==========================================

    else if (choice == 2)
    {
        char ip[INET_ADDRSTRLEN];

        cout << "Enter IPv4 address: ";
        cin >> ip;

        // This structure stores the IP address.
        struct sockaddr_in address;

        ZeroMemory(&address, sizeof(address));

        // Specify that we are using IPv4.
        address.sin_family = AF_INET;

        // Convert the entered IP string into
        // the binary format required by Winsock.

        address.sin_addr.s_addr = inet_addr(ip);

        if (address.sin_addr.s_addr == INADDR_NONE)
        {
            cout << "Invalid IP address!" << endl;
        }
        else
        {
            struct hostent *host = gethostbyaddr(
                (char *)&address.sin_addr,
                sizeof(address.sin_addr),
                AF_INET
            );

            if (host == NULL)
            {
                cout << "Reverse DNS lookup failed!" << endl;
                cout << "No hostname was found for this IP." << endl;
            }
            else
            {
                cout << "\nDomain Name: " << host->h_name << endl;
            }
        }
    }

    else
    {
        cout << "Invalid choice!" << endl;
    }

    // STEP 2: Close the Winsock networking service.
    WSACleanup();

    return 0;
}
