
#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <winsock2.h>

using namespace std;

const int PORT = 54010;

vector<SOCKET> clients;
mutex clientsMutex;

// Send complete message
bool sendAll(SOCKET sock, const string& message)
{
    int totalSent = 0;

    while (totalSent < (int)message.size())
    {
        int bytes = send(sock,
                         message.c_str() + totalSent,
                         (int)message.size() - totalSent,
                         0);

        if (bytes <= 0)
            return false;

        totalSent += bytes;
    }

    return true;
}

// Broadcast message to all connected clients
void broadcastMessage(const string& message)
{
    lock_guard<mutex> lock(clientsMutex);

    for (SOCKET client : clients)
    {
        sendAll(client, message);
    }
}

// Handle an individual client
void handleClient(SOCKET clientSocket)
{
    char buffer[1024];
    string pendingMessage;

    while (true)
    {
        int bytes = recv(clientSocket, buffer,
                         sizeof(buffer), 0);

        if (bytes <= 0)
            break;

        pendingMessage.append(buffer, bytes);

        size_t newlinePosition;

        while ((newlinePosition =
                pendingMessage.find('\n')) != string::npos)
        {
            string message =
                pendingMessage.substr(0, newlinePosition);

            pendingMessage.erase(0, newlinePosition + 1);

            if (!message.empty())
            {
                cout << message << endl;
                broadcastMessage(message + "\n");
            }
        }
    }

    // Remove disconnected client
    {
        lock_guard<mutex> lock(clientsMutex);

        for (auto it = clients.begin(); it != clients.end(); ++it)
        {
            if (*it == clientSocket)
            {
                clients.erase(it);
                break;
            }
        }
    }

    closesocket(clientSocket);

    cout << "A client disconnected." << endl;
    broadcastMessage("A client has left the chat.\n");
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
        socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed." << endl;
        WSACleanup();
        return 1;
    }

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

    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR)
    {
        cout << "Listen failed." << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "TCP Chat Server Started!" << endl;
    cout << "Waiting for clients on port "
         << PORT << "..." << endl;

    while (true)
    {
        SOCKET clientSocket =
            accept(serverSocket, nullptr, nullptr);

        if (clientSocket == INVALID_SOCKET)
        {
            cout << "Client connection failed." << endl;
            continue;
        }

        {
            lock_guard<mutex> lock(clientsMutex);
            clients.push_back(clientSocket);
        }

        cout << "New client connected!" << endl;

        thread clientThread(handleClient, clientSocket);
        clientThread.detach();
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
