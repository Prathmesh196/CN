
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

const string GENERATOR = "1101";

// Receive a newline-terminated message
string receiveLine(SOCKET sock) {
    string message;
    char ch;

    while (true) {
        int received = recv(sock, &ch, 1, 0);

        if (received <= 0)
            return "";

        if (ch == '\n')
            break;

        message += ch;
    }

    return message;
}

// Send complete message
bool sendAll(SOCKET sock, const string& message) {
    int totalSent = 0;

    while (totalSent < (int)message.length()) {
        int sent = send(sock, message.c_str() + totalSent,
                        (int)message.length() - totalSent, 0);

        if (sent <= 0)
            return false;

        totalSent += sent;
    }

    return true;
}

// Check CRC remainder
string calculateCRC(string received) {
    string temp = received;

    for (int i = 0; i <= (int)temp.length() - (int)GENERATOR.length(); i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < (int)GENERATOR.length(); j++) {
                temp[i + j] = (temp[i + j] == GENERATOR[j]) ? '0' : '1';
            }
        }
    }

    return temp.substr(temp.length() - GENERATOR.length() + 1);
}

int main() {
    WSADATA wsa;
    SOCKET serverSocket, clientSocket;
    sockaddr_in serverAddress{};

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed.\n";
        return 1;
    }

    // Create TCP socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == INVALID_SOCKET) {
        cout << "Socket creation failed.\n";
        WSACleanup();
        return 1;
    }

    // Configure server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(54001);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(serverSocket, (sockaddr*)&serverAddress,
             sizeof(serverAddress)) == SOCKET_ERROR) {
        cout << "Bind failed.\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // Listen for sender
    listen(serverSocket, 1);

    cout << "CRC Receiver waiting for sender...\n";

    // Accept connection
    clientSocket = accept(serverSocket, nullptr, nullptr);

    if (clientSocket == INVALID_SOCKET) {
        cout << "Connection failed.\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Sender connected successfully!\n";

    // Receive and verify frames
    while (true) {
        string received = receiveLine(clientSocket);

        if (received.empty()) {
            cout << "Connection closed or empty frame received.\n";
            break;
        }

        cout << "\nReceived codeword: " << received << endl;

        string remainder = calculateCRC(received);

        cout << "CRC remainder at receiver: " << remainder << endl;

        if (remainder == "000") {
            cout << "No error detected!\n";

            string data = received.substr(0, received.length() - 3);

            cout << "Recovered data: " << data << endl;

            sendAll(clientSocket, "ACK\n");
            break;
        } else {
            cout << "Error detected in received data!\n";
            cout << "Sending NACK to request retransmission.\n";

            if (!sendAll(clientSocket, "NACK\n"))
                break;
        }
    }

    // Close sockets
    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
