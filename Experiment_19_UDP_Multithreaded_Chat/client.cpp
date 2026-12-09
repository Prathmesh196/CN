
#include <iostream>
#include <string>
#include <thread>
#include <atomic>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

const int PORT = 54011;

atomic<bool> running(true);

void receiveMessages(SOCKET clientSocket)
{
    char buffer[2048];

    while (running)
    {
        sockaddr_in serverAddress{};
        int addressLength = sizeof(serverAddress);

        int bytes = recvfrom(
            clientSocket, buffer, sizeof(buffer), 0,
            (sockaddr*)&serverAddress, &addressLength
        );

        if (bytes == SOCKET_ERROR)
        {
            if (!running)
                break;

            continue;
        }

        string message(buffer, bytes);

        cout << "\n" << message << endl;
        cout << "You: " << flush;
    }
}

int main()
{
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed." << endl;
        return 1;
    }

    SOCKET clientSocket =
        socket(AF_INET, SOCK_DGRAM, 0);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed." << endl;
        WSACleanup();
        return 1;
    }

    // Set receive timeout
    DWORD timeout = 500;

    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    // Configure server address
    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);

    inet_pton(AF_INET, "127.0.0.1",
              &serverAddress.sin_addr);

    string username;

    cout << "Enter your username: ";
    getline(cin, username);

    if (username.empty() ||
        username.find('|') != string::npos)
    {
        cout << "Invalid username." << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    // Register with the server
    string registration = "REGISTER|" + username;

    sendto(clientSocket, registration.c_str(),
           (int)registration.size(), 0,
           (sockaddr*)&serverAddress,
           sizeof(serverAddress));

    cout << "Connecting to UDP Chat Server..." << endl;

    // Start receiving messages in a separate thread
    thread receiverThread(receiveMessages, clientSocket);

    cout << "\nUDP Chat Started!" << endl;
    cout << "Type /exit to leave the chat.\n" << endl;

    string message;

    while (running)
    {
        cout << "You: ";

        if (!getline(cin, message))
            break;

        if (message == "/exit")
        {
            string exitMessage = "EXIT";

            sendto(clientSocket, exitMessage.c_str(),
                   (int)exitMessage.size(), 0,
                   (sockaddr*)&serverAddress,
                   sizeof(serverAddress));

            break;
        }

        if (message.empty())
            continue;

        string chatMessage = "MSG|" + message;

        int result = sendto(
            clientSocket, chatMessage.c_str(),
            (int)chatMessage.size(), 0,
            (sockaddr*)&serverAddress,
            sizeof(serverAddress)
        );

        if (result == SOCKET_ERROR)
        {
            cout << "Message sending failed." << endl;
            break;
        }
    }

    running = false;

    closesocket(clientSocket);

    if (receiverThread.joinable())
        receiverThread.join();

    WSACleanup();

    cout << "Chat client closed." << endl;

    return 0;
}
