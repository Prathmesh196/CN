
#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <winsock2.h>

using namespace std;

const int PORT = 54008;
const int BUFFER_SIZE = 65536;

bool receiveAll(SOCKET sock, char* data, int length)
{
    int totalReceived = 0;

    while (totalReceived < length)
    {
        int bytes = recv(sock, data + totalReceived,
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

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed." << endl;
        return 1;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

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

    if (bind(serverSocket, (sockaddr*)&serverAddress,
             sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Bind failed." << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    if (listen(serverSocket, 5) == SOCKET_ERROR)
    {
        cout << "Listen failed." << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Media transfer server is waiting..." << endl;

    while (true)
    {
        SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);

        if (clientSocket == INVALID_SOCKET)
        {
            cout << "Client connection failed." << endl;
            continue;
        }

        cout << "\nClient connected!" << endl;

        // Receive the 2-byte filename length
        unsigned char nameLengthBytes[2];

        if (!receiveAll(clientSocket, (char*)nameLengthBytes, 2))
        {
            cout << "Failed to receive filename length." << endl;
            closesocket(clientSocket);
            continue;
        }

        unsigned int nameLength =
            (nameLengthBytes[0] << 8) | nameLengthBytes[1];

        if (nameLength == 0 || nameLength > 255)
        {
            cout << "Invalid filename length." << endl;
            closesocket(clientSocket);
            continue;
        }

        // Receive the filename
        string filename(nameLength, '\0');

        if (!receiveAll(clientSocket, &filename[0], nameLength))
        {
            cout << "Failed to receive filename." << endl;
            closesocket(clientSocket);
            continue;
        }

        // Keep only the filename, not any client directory path
        size_t separator = filename.find_last_of("/\\");
        if (separator != string::npos)
            filename = filename.substr(separator + 1);

        if (filename.empty() || filename == "." || filename == "..")
        {
            cout << "Invalid filename." << endl;
            closesocket(clientSocket);
            continue;
        }

        // Receive the 8-byte file size
        unsigned char sizeBytes[8];

        if (!receiveAll(clientSocket, (char*)sizeBytes, 8))
        {
            cout << "Failed to receive file size." << endl;
            closesocket(clientSocket);
            continue;
        }

        uint64_t fileSize = 0;

        for (int i = 0; i < 8; i++)
            fileSize = (fileSize << 8) | sizeBytes[i];

        cout << "File name: " << filename << endl;
        cout << "File size: " << fileSize << " bytes" << endl;

        string outputName = "received_" + filename;

        ofstream outputFile(outputName, ios::binary);

        if (!outputFile)
        {
            cout << "Could not create output file." << endl;
            closesocket(clientSocket);
            continue;
        }

        // Receive file data in chunks
        char buffer[BUFFER_SIZE];
        uint64_t totalReceived = 0;
        bool transferOK = true;

        while (totalReceived < fileSize)
        {
            int chunkSize = (int)min(
                (uint64_t)BUFFER_SIZE,
                fileSize - totalReceived
            );

            int bytes = recv(clientSocket, buffer, chunkSize, 0);

            if (bytes <= 0)
            {
                transferOK = false;
                break;
            }

            outputFile.write(buffer, bytes);
            totalReceived += bytes;
        }

        outputFile.close();

        if (transferOK)
        {
            cout << "File received successfully!" << endl;
            cout << "Saved as: " << outputName << endl;
        }
        else
        {
            cout << "File transfer was incomplete." << endl;
        }

        closesocket(clientSocket);
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
