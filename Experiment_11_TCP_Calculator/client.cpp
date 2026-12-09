
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

bool sendAll(SOCKET sock, const string& message)
{
    int totalSent = 0;

    while (totalSent < (int)message.size())
    {
        int bytes = send(sock, message.c_str() + totalSent,
                         (int)message.size() - totalSent, 0);

        if (bytes <= 0)
            return false;

        totalSent += bytes;
    }

    return true;
}

bool receiveLine(SOCKET sock, string& message)
{
    message.clear();
    char ch;

    while (true)
    {
        int bytes = recv(sock, &ch, 1, 0);

        if (bytes <= 0)
            return false;

        if (ch == '\n')
            return true;

        message += ch;
    }
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(54004);

    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    if (connect(clientSocket, (sockaddr*)&serverAddress,
                sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Connection failed. Start the server first." << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to calculator server!" << endl;

    int choice;

    while (true)
    {
        cout << "\n===== TCP CALCULATOR =====" << endl;
        cout << "1. Arithmetic Calculator" << endl;
        cout << "2. Trigonometric Calculator" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 0)
        {
            sendAll(clientSocket, "EXIT\n");
            break;
        }

        string request;

        if (choice == 1)
        {
            double a, b;
            char op;

            cout << "\n--- Arithmetic Calculator ---" << endl;
            cout << "Enter first number: ";
            cin >> a;

            cout << "Enter operator (+, -, *, /): ";
            cin >> op;

            cout << "Enter second number: ";
            cin >> b;

            request = "A|" + string(1, op) + "|" +
                      to_string(a) + "|" + to_string(b) + "\n";
        }
        else if (choice == 2)
        {
            int operation;
            double angle;
            string op;

            cout << "\n--- Trigonometric Calculator ---" << endl;
            cout << "1. Sine" << endl;
            cout << "2. Cosine" << endl;
            cout << "3. Tangent" << endl;
            cout << "Select operation: ";
            cin >> operation;

            if (operation == 1)
                op = "SIN";
            else if (operation == 2)
                op = "COS";
            else if (operation == 3)
                op = "TAN";
            else
            {
                cout << "Invalid choice!" << endl;
                continue;
            }

            cout << "Enter angle in degrees: ";
            cin >> angle;

            request = "T|" + op + "|" + to_string(angle) + "\n";
        }
        else
        {
            cout << "Invalid choice!" << endl;
            continue;
        }

        if (!sendAll(clientSocket, request))
        {
            cout << "Failed to send request." << endl;
            break;
        }

        string response;

        if (!receiveLine(clientSocket, response))
        {
            cout << "Server disconnected." << endl;
            break;
        }

        cout << "\nServer response: " << response << endl;
    }

    closesocket(clientSocket);
    WSACleanup();

    cout << "Calculator client closed." << endl;

    return 0;
}
