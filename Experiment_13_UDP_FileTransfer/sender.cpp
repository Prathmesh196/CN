
#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

const int PORT = 54009;
const int CHUNK_SIZE = 1024;
const int MAX_RETRIES = 10;

bool sendPacket(SOCKET sock, const char* data, int length,
                const sockaddr_in& receiver, int receiverLength)
{
    for (int attempt = 1; attempt <= MAX_RETRIES; attempt++)
    {
        sendto(sock, data, length, 0,
               (sockaddr*)&receiver, receiverLength);

        char ack[10];
        sockaddr_in ackAddress{};
        int ackAddressLength = sizeof(ackAddress);

        int bytes = recvfrom(sock, ack, sizeof(ack), 0,
                             (sockaddr*)&ackAddress,
                             &ackAddressLength);

        if (bytes > 0 && ack[0] == 'K')
            return true;

        if (bytes > 0 && ack[0] == 'A' && length >= 5)
        {
            uint32_t sentSequence = 0;
            uint32_t ackSequence = 0;

            for (int i = 1; i <= 4; i++)
            {
                sentSequence = (sentSequence << 8) |
                               (unsigned char)data[i];

                ackSequence = (ackSequence << 8) |
                              (unsigned char)ack[i];
            }

            if (ackSequence == sentSequence)
                return true;
        }

        cout << "Timeout or invalid ACK. Retry "
             << attempt << "/" << MAX_RETRIES << endl;
    }

    return false;
}

int main()
{
    string filePath;

    cout << "Enter file path to transfer: ";
    getline(cin, filePath);

    ifstream inputFile(filePath, ios::binary);

    if (!inputFile)
    {
        cout << "Could not open file." << endl;
        return 1;
    }

    size_t separator = filePath.find_last_of("/\\");
    string filename = (separator == string::npos)
                      ? filePath
                      : filePath.substr(separator + 1);

    if (filename.empty() || filename.size() > 255)
    {
        cout << "Invalid filename." << endl;
        return 1;
    }

    inputFile.seekg(0, ios::end);
    uint64_t fileSize = (uint64_t)inputFile.tellg();
    inputFile.seekg(0, ios::beg);

    cout << "File: " << filename << endl;
    cout << "Size: " << fileSize << " bytes" << endl;

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET senderSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (senderSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed." << endl;
        WSACleanup();
        return 1;
    }

    // Set acknowledgement timeout to 1.5 seconds
    DWORD timeout = 1500;
    setsockopt(senderSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    sockaddr_in receiverAddress{};
    receiverAddress.sin_family = AF_INET;
    receiverAddress.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &receiverAddress.sin_addr);

    // Prepare metadata packet:
    // M + 2-byte filename length + filename + 8-byte file size
    unsigned int nameLength = (unsigned int)filename.size();

    string metadata;
    metadata += 'M';
    metadata += (char)((nameLength >> 8) & 0xFF);
    metadata += (char)(nameLength & 0xFF);
    metadata += filename;

    for (int i = 7; i >= 0; i--)
    {
        metadata += (char)((fileSize >> (i * 8)) & 0xFF);
    }

    cout << "\nSending file information..." << endl;

    if (!sendPacket(senderSocket, metadata.c_str(),
                    (int)metadata.size(), receiverAddress,
                    sizeof(receiverAddress)))
    {
        cout << "Receiver did not acknowledge file information."
             << endl;
        closesocket(senderSocket);
        WSACleanup();
        return 1;
    }

    cout << "File information acknowledged." << endl;

    char buffer[CHUNK_SIZE];
    uint32_t sequence = 0;
    uint64_t totalSent = 0;
    bool transferOK = true;

    // Send file data in UDP packets
    while (totalSent < fileSize)
    {
        inputFile.read(buffer, CHUNK_SIZE);
        int bytesRead = (int)inputFile.gcount();

        if (bytesRead <= 0)
        {
            transferOK = false;
            break;
        }

        string dataPacket;
        dataPacket += 'D';

        for (int i = 3; i >= 0; i--)
        {
            dataPacket += (char)((sequence >> (i * 8)) & 0xFF);
        }

        dataPacket.append(buffer, bytesRead);

        cout << "\nSending packet " << sequence << endl;

        if (!sendPacket(senderSocket, dataPacket.c_str(),
                        (int)dataPacket.size(), receiverAddress,
                        sizeof(receiverAddress)))
        {
            cout << "Packet " << sequence
                 << " failed after maximum retries." << endl;
            transferOK = false;
            break;
        }

        totalSent += bytesRead;
        sequence++;

        cout << "Transferred " << totalSent
             << " / " << fileSize << " bytes" << endl;
    }

    if (transferOK)
        cout << "\nFile sent successfully!" << endl;
    else
        cout << "\nFile transfer failed." << endl;

    inputFile.close();
    closesocket(senderSocket);
    WSACleanup();

    return transferOK ? 0 : 1;
}
