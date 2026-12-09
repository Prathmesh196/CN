
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

const string GENERATOR = "1101";

// Calculate CRC remainder using modulo-2 division
string calculateCRC(string data) {
    string temp = data + string(GENERATOR.length() - 1, '0');

    for (int i = 0; i <= (int)temp.length() - (int)GENERATOR.length(); i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < (int)GENERATOR.length(); j++) {
                temp[i + j] = (temp[i + j] == GENERATOR[j]) ? '0' : '1';
            }
        }
    }

    return temp.substr(temp.length() - GENERATOR.length() + 1);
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

// Receive a newline-terminated response
string receiveLine(SOCKET sock) {
    string response;
    char ch;

    while (true) {
        int received = recv(sock, &ch, 1, 0);

        if (received <= 0)
            return "";

        if (ch == '\n')
            break;

        response += ch;
    }

    return response;
}

int main() {
    WSADATA wsa;
    SOCKET clientSocket;
    sockaddr_in serverAddress{};

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed.\n";
        return 1;
    }

    // Create TCP socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == INVALID_SOCKET) {
        cout << "Socket creation failed.\n";
        WSACleanup();
        return 1;
    }

    // Configure receiver address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(54001);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to receiver
    if (connect(clientSocket, (sockaddr*)&serverAddress,
                sizeof(serverAddress)) == SOCKET_ERROR) {
        cout << "Connection failed. Start receiver first.\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to CRC receiver!\n";

    // Take binary data input
    string data;

    cout << "Enter binary data: ";
    cin >> data;

    for (char bit : data) {
        if (bit != '0' && bit != '1') {
            cout << "Invalid binary input.\n";
            closesocket(clientSocket);
            WSACleanup();
            return 1;
        }
    }

    // Generate CRC codeword
    string remainder = calculateCRC(data);
    string codeword = data + remainder;

    cout << "Data: " << data << endl;
    cout << "CRC remainder: " << remainder << endl;
    cout << "Generated codeword: " << codeword << endl;

    // Introduce optional error
    string transmitted = codeword;
    int errorPosition;

    cout << "Enter error position (0 for no error, 1-"
         << codeword.length() << " to introduce error): ";
    cin >> errorPosition;

    if (errorPosition >= 1 &&
        errorPosition <= (int)transmitted.length()) {
        int index = errorPosition - 1;
        transmitted[index] =
            (transmitted[index] == '0') ? '1' : '0';
    } else if (errorPosition != 0) {
        cout << "Invalid error position.\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Transmitted codeword: " << transmitted << endl;

    // Send first frame
    if (!sendAll(clientSocket, transmitted + "\n")) {
        cout << "Transmission failed.\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Codeword sent successfully!\n";

    // Receive receiver response
    string response = receiveLine(clientSocket);
    cout << "Receiver response: " << response << endl;

    // Retransmit if CRC detects an error
    if (response == "NACK") {
        cout << "Error detected. Retransmitting correct codeword...\n";

        if (!sendAll(clientSocket, codeword + "\n")) {
            cout << "Retransmission failed.\n";
            closesocket(clientSocket);
            WSACleanup();
            return 1;
        }

        response = receiveLine(clientSocket);
        cout << "Receiver response: " << response << endl;
    }

    if (response == "ACK")
        cout << "Data successfully received!\n";
    else
        cout << "Transmission unsuccessful.\n";

    // Close connection
    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
