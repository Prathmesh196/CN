
#include <iostream>
#include <string>
#include <cstring>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

int main()
{
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed." << endl;
        return 1;
    }

    string input;

    cout << "===== DNS LOOKUP PROGRAM =====" << endl;
    cout << "Enter an IP address or domain name: ";
    getline(cin, input);

    // Check whether input is an IPv4 address
    sockaddr_in address{};
    int isIP = inet_pton(AF_INET, input.c_str(),
                         &address.sin_addr);

    if (isIP == 1)
    {
        // Reverse DNS lookup: IP address to hostname
        sockaddr_in reverseAddress{};
        reverseAddress.sin_family = AF_INET;
        reverseAddress.sin_addr = address.sin_addr;

        char hostname[NI_MAXHOST];

        int result = getnameinfo(
            (sockaddr*)&reverseAddress,
            sizeof(reverseAddress),
            hostname,
            sizeof(hostname),
            nullptr,
            0,
            NI_NAMEREQD
        );

        if (result == 0)
        {
            cout << "\nReverse DNS Lookup Successful!" << endl;
            cout << "IP Address: " << input << endl;
            cout << "Hostname: " << hostname << endl;
        }
        else
        {
            cout << "\nReverse DNS lookup failed." << endl;
            cout << "No hostname is available for this IP address."
                 << endl;
        }
    }
    else
    {
        // Forward DNS lookup: hostname to IP address
        addrinfo hints{};
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;

        addrinfo* result = nullptr;

        int status = getaddrinfo(
            input.c_str(),
            nullptr,
            &hints,
            &result
        );

        if (status != 0)
        {
            cout << "\nDNS lookup failed." << endl;
            cout << "Unable to resolve the domain name." << endl;
        }
        else
        {
            cout << "\nForward DNS Lookup Successful!" << endl;
            cout << "Domain Name: " << input << endl;
            cout << "IP Addresses:" << endl;

            for (addrinfo* ptr = result;
                 ptr != nullptr;
                 ptr = ptr->ai_next)
            {
                char ipAddress[INET_ADDRSTRLEN];

                sockaddr_in* ipv4 =
                    (sockaddr_in*)ptr->ai_addr;

                inet_ntop(
                    AF_INET,
                    &ipv4->sin_addr,
                    ipAddress,
                    sizeof(ipAddress)
                );

                cout << ipAddress << endl;
            }

            freeaddrinfo(result);
        }
    }

    WSACleanup();

    return 0;
}
