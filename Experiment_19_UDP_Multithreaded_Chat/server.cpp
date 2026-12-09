
#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>
#include <winsock2.h>

using namespace std;

const int PORT = 54011;

struct Client
{
    sockaddr_in address;
    string username;
};

vector<Client> clients;
mutex clientsMutex;
atomic<bool> running(true);

bool sameAddress(const sockaddr_in& a, const sockaddr_in& b)
{
    return a.sin_addr.s_addr == b.sin_addr.s_addr &&
           a.sin_port == b.sin_port;
}

void sendMessage(const sockaddr_in& address,
                 const string& message,
                 SOCKET serverSocket)
{
    sendto(serverSocket, message.c_str(),
           (int)message.size(), 0,
           (const sockaddr*)&address, sizeof(address));
}

void broadcastMessage(const string& message,
                      SOCKET serverSocket)
{
    lock_guard<mutex> lock(clientsMutex);

    for (const Client& client : clients)
    {
        sendMessage(client.address, message, serverSocket);
    }
}

void receiveMessages(SOCKET serverSocket)
{
    char buffer[2048];

    while (running)
    {
        sockaddr_in clientAddress{};
        int addressLength = sizeof(clientAddress);

        int bytes = recvfrom(
            serverSocket, buffer, sizeof(buffer), 0,
            (sockaddr*)&clientAddress, &addressLength
        );

        if (bytes == SOCKET_ERROR)
        {
            if (!running)
                break;

            continue;
        }

        string message(buffer, bytes);

        // Client registration
        if (message.rfind("REGISTER|", 0) == 0)
        {
            string username = message.substr(9);

            if (username.empty())
                continue;

            bool alreadyRegistered = false;

            {
                lock_guard<mutex> lock(clientsMutex);

                for (const Client& client : clients)
                {
                    if (sameAddress(client.address, clientAddress))
                    {
                        alreadyRegistered = true;
                        break;
                    }
                }

                if (!alreadyRegistered)
                {
                    clients.push_back({clientAddress, username});
                }
            }

            if (!alreadyRegistered)
            {
                cout << username << " joined the chat." << endl;

                sendMessage(clientAddress,
                            "Welcome to the UDP chat, " +
                            username + "!", serverSocket);

                broadcastMessage(
                    username + " joined the chat.",
                    serverSocket
                );
            }
        }

        // Chat message
        else if (message.rfind("MSG|", 0) == 0)
        {
            string chatText = message.substr(4);
            string username;
            bool registered = false;

            {
                lock_guard<mutex> lock(clientsMutex);

                for (const Client& client : clients)
                {
                    if (sameAddress(client.address, clientAddress))
                    {
                        username = client.username;
                        registered = true;
                        break;
                    }
                }
            }

            if (registered && !chatText.empty())
            {
                string formattedMessage =
                    username + ": " + chatText;

                cout << formattedMessage << endl;

                broadcastMessage(formattedMessage,
                                 serverSocket);
            }
        }

        // Client leaving
        else if (message == "EXIT")
        {
            string username;

            {
                lock_guard<mutex> lock(clientsMutex);

                for (auto it = clients.begin();
                     it != clients.end(); ++it)
                {
                    if (sameAddress(it->address, clientAddress))
                    {
                        username = it->username;
                        clients.erase(it);
                        break;
                    }
                }
            }

            if (!username.empty())
            {
                cout << username << " left the chat." << endl;

                broadcastMessage(
                    username + " left the chat.",
                    serverSocket
                );
            }
        }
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

    SOCKET serverSocket =
        socket(AF_INET, SOCK_DGRAM, 0);

    if (serverSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed." << endl;
        WSACleanup();
        return 1;
    }

    // Set a timeout so the receiving thread can check running
    DWORD timeout = 500;

    setsockopt(serverSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket,
             (sockaddr*)&serverAddress,
             sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Bind failed." << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "UDP Chat Server Started!" << endl;
    cout << "Waiting for clients on port "
         << PORT << "..." << endl;

    // Receiving runs in a separate thread
    thread receiverThread(receiveMessages, serverSocket);

    cout << "Type quit to stop the server." << endl;

    string command;

    while (getline(cin, command))
    {
        if (command == "quit")
            break;
    }

    running = false;

    closesocket(serverSocket);

    if (receiverThread.joinable())
        receiverThread.join();

    {
        lock_guard<mutex> lock(clientsMutex);
        clients.clear();
    }

    WSACleanup();

    cout << "UDP Chat Server stopped." << endl;

    return 0;
}
