
#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

const int PORT = 54008;
const int BUFFER_SIZE = 65536;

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
    string filePath;

    cout << "Enter audio/video file path: ";
    getline(cin, filePath);

    // Open the selected file in binary mode
    ifstream inputFile(filePath, ios::binary);

    if (!inputFile)
    {
        cout << "Could not open the selected file." << endl;
        return 1;
    }

    // Extract the filename from the path
    size_t separator = filePath.find_last_of("/\\");
    string filename = (separator == string::npos)
                      ? filePath
                      : filePath.substr(separator + 1);

    if (filename.empty() || filename.size() > 255)
    {
        cout << "Invalid filename." << endl;
        return 1;
    }

    // Find the file size
    inputFile.seekg(0, ios::end);
    uint64_t fileSize = (uint64_t)inputFile.tellg();
    inputFile.seekg(0, ios::beg);

    cout << "File loaded successfully." << endl;
    cout << "File name: " << filename << endl;
    cout << "File size: " << fileSize << " bytes" << endl;

    // Initialize Winsock
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed." << endl;
        return 1;
    }

    // Create TCP socket
    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed." << endl;
        WSACleanup();
        return 1;
    }

    // Configure server address
    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    // Connect to server
    if (connect(clientSocket, (sockaddr*)&serverAddress,
                sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Connection failed. Start the server first." << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!" << endl;

    // Send the filename length as 2 bytes
    unsigned int nameLength = (unsigned int)filename.size();
    unsigned char nameLengthBytes[2];

    nameLengthBytes[0] = (nameLength >> 8) & 0xFF;
    nameLengthBytes[1] = nameLength & 0xFF;

    bool success = sendAll(clientSocket,
                           (char*)nameLengthBytes, 2);

    // Send the filename
    if (success)
        success = sendAll(clientSocket, filename.c_str(),
                          (int)filename.size());

    // Prepare and send the 8-byte file size
    unsigned char sizeBytes[8];

    for (int i = 7; i >= 0; i--)
    {
        sizeBytes[i] = (unsigned char)(fileSize & 0xFF);
        fileSize >>= 8;
    }

    if (success)
        success = sendAll(clientSocket, (char*)sizeBytes, 8);

    // Send the actual file data in chunks
    char buffer[BUFFER_SIZE];

    while (success && inputFile)
    {
        inputFile.read(buffer, BUFFER_SIZE);
        streamsize bytesRead = inputFile.gcount();

        if (bytesRead > 0)
        {
            success = sendAll(clientSocket, buffer,
                              (int)bytesRead);
        }
    }

    if (success)
        cout << "File sent successfully!" << endl;
    else
        cout << "File transfer failed." << endl;

    inputFile.close();
    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
