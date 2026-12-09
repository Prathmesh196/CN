
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

bool receiveAll(SOCKET sock, char* buffer, int length)
{
    int totalReceived = 0;

    while (totalReceived < length)
    {
        int bytes = recv(sock, buffer + totalReceived,
                         length - totalReceived, 0);

        if (bytes <= 0)
            return false;

        totalReceived += bytes;
    }

    return true;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(54003);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddress,
         sizeof(serverAddress));

    listen(serverSocket, 1);

    cout << "Server waiting for client..." << endl;

    SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Client connection failed." << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Client connected!" << endl;

    // Receive the 8-byte file size header
    unsigned char header[8];

    if (!receiveAll(clientSocket, (char*)header, 8))
    {
        cout << "Failed to receive file size." << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // Convert the header into the original file size
    uint64_t fileSize = 0;

    for (int i = 0; i < 8; i++)
    {
        fileSize = (fileSize << 8) | header[i];
    }

    cout << "File size: " << fileSize << " bytes" << endl;

    // Receive the file data
    vector<char> fileData((size_t)fileSize);

    if (fileSize > 0 &&
        !receiveAll(clientSocket, fileData.data(), (int)fileSize))
    {
        cout << "File transfer failed." << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // Save the received file
    ofstream outputFile("received_file.txt", ios::binary);

    if (!outputFile)
    {
        cout << "Could not create output file." << endl;
    }
    else
    {
        if (fileSize > 0)
            outputFile.write(fileData.data(), (streamsize)fileSize);

        outputFile.close();

        cout << "File received successfully!" << endl;
        cout << "Saved as received_file.txt" << endl;
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
