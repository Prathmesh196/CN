
#include <iostream>
#include <string>
#include <thread>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

const int PORT = 54010;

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

// Receive messages continuously
void receiveMessages(SOCKET clientSocket)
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

            cout << "\n" << message << endl;
            cout << "You: " << flush;
        }
    }

    cout << "\nDisconnected from chat server." << endl;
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
        socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed." << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);

    // Use the server's IP address
    inet_pton(AF_INET, "127.0.0.1",
              &serverAddress.sin_addr);

    if (connect(clientSocket,
                (sockaddr*)&serverAddress,
                sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Connection failed. Start the server first."
             << endl;

        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to TCP Chat Server!" << endl;

    string username;

    cout << "Enter your username: ";
    getline(cin, username);

    // Start receiving messages in a separate thread
    thread receiverThread(receiveMessages, clientSocket);

    cout << "\nChat started!" << endl;
    cout << "Type /exit to leave the chat.\n" << endl;

    string message;

    while (true)
    {
        cout << "You: ";
        getline(cin, message);

        if (message == "/exit")
            break;

        if (!sendAll(clientSocket,
                     username + ": " + message + "\n"))
        {
            cout << "Message sending failed." << endl;
            break;
        }
    }

    // Close connection and stop receiving thread
    shutdown(clientSocket, SD_BOTH);

    if (receiverThread.joinable())
        receiverThread.join();

    closesocket(clientSocket);
    WSACleanup();

    cout << "Chat client closed." << endl;

    return 0;
}
