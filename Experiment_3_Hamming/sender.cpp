
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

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

    // Configure server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(54000);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to receiver
    if (connect(clientSocket, (sockaddr*)&serverAddress,
                sizeof(serverAddress)) == SOCKET_ERROR) {
        cout << "Connection failed. Start receiver first.\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to receiver successfully!\n";

    // Take character input
    char ch;
    cout << "Enter an ASCII character: ";
    cin >> ch;

    int asciiValue = static_cast<unsigned char>(ch);

    if (asciiValue > 127) {
        cout << "Please enter a standard 7-bit ASCII character.\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "ASCII value: " << asciiValue << endl;

    // Convert character into 8-bit binary
    int dataBits[13] = {0};

    int positions[] = {3, 5, 6, 7, 9, 10, 11, 12};

    for (int i = 0; i < 8; i++) {
        dataBits[positions[i]] = (asciiValue >> (7 - i)) & 1;
    }

    // Generate Hamming parity bits
    for (int p : {1, 2, 4, 8}) {
        int parity = 0;

        for (int i = 1; i <= 12; i++) {
            if ((i & p) && i != p) {
                parity ^= dataBits[i];
            }
        }

        dataBits[p] = parity;
    }

    // Generate 12-bit Hamming codeword
    string codeword = "";

    for (int i = 1; i <= 12; i++) {
        codeword += char(dataBits[i] + '0');
    }

    cout << "Generated Hamming codeword: " << codeword << endl;

    // Introduce optional single-bit error
    int errorPosition;

    cout << "Enter error position (0 for no error, 1-12 to introduce error): ";
    cin >> errorPosition;

    if (errorPosition >= 1 && errorPosition <= 12) {
        dataBits[errorPosition] ^= 1;
    } else if (errorPosition != 0) {
        cout << "Invalid error position.\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    // Create transmitted codeword
    string transmitted = "";

    for (int i = 1; i <= 12; i++) {
        transmitted += char(dataBits[i] + '0');
    }

    cout << "Transmitted codeword: " << transmitted << endl;

    // Send complete codeword
    int totalSent = 0;

    while (totalSent < 12) {
        int bytesSent = send(clientSocket,
                             transmitted.c_str() + totalSent,
                             12 - totalSent, 0);

        if (bytesSent == SOCKET_ERROR || bytesSent == 0) {
            cout << "Data transmission failed.\n";
            closesocket(clientSocket);
            WSACleanup();
            return 1;
        }

        totalSent += bytesSent;
    }

    cout << "Hamming codeword sent successfully!\n";

    // Close socket
    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
