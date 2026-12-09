
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

bool sendAll(SOCKET sock, const char* data, int length)
{
    int totalSent = 0;

    while (totalSent < length)
    {
        int bytes = send(sock, data + totalSent,
                         length - totalSent, 0);

        if (bytes <= 0)
            return false;

        totalSent += bytes;
    }

    return true;
}

int main()
{
    // Read the file
    ifstream inputFile("sample.txt", ios::binary);

    if (!inputFile)
    {
        cout << "Could not open sample.txt" << endl;
        return 1;
    }

    vector<char> fileData(
        (istreambuf_iterator<char>(inputFile)),
        istreambuf_iterator<char>()
    );

    inputFile.close();

    uint64_t fileSize = fileData.size();

    cout << "File loaded successfully." << endl;
    cout << "File size: " << fileSize << " bytes" << endl;

    // Initialize Winsock
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create TCP socket
    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server address
    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(54003);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    // Connect to server
    if (connect(clientSocket, (sockaddr*)&serverAddress,
                sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Connection failed." << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!" << endl;

    // Prepare 8-byte file size header
    unsigned char header[8];

    for (int i = 7; i >= 0; i--)
    {
        header[i] = (unsigned char)(fileSize & 0xFF);
        fileSize >>= 8;
    }

    // Send file size
    if (!sendAll(clientSocket, (char*)header, 8))
    {
        cout << "Failed to send file size." << endl;
    }
    // Send file contents
    else if (!fileData.empty() &&
             !sendAll(clientSocket, fileData.data(),
                      (int)fileData.size()))
    {
        cout << "File transfer failed." << endl;
    }
    else
    {
        cout << "File sent successfully!" << endl;
    }

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
