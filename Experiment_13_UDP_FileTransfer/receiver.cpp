
#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <winsock2.h>
#include <algorithm>

using namespace std;

const int PORT = 54009;
const int CHUNK_SIZE = 1024;
const int PACKET_SIZE = CHUNK_SIZE + 5;

void sendAck(SOCKET sock, const sockaddr_in& sender,
             int senderLength, uint32_t sequence)
{
    char ack[5];
    ack[0] = 'A';

    for (int i = 0; i < 4; i++)
        ack[i + 1] = (sequence >> (24 - 8 * i)) & 0xFF;

    sendto(sock, ack, 5, 0,
           (sockaddr*)&sender, senderLength);
}

uint32_t readSequence(const char* data)
{
    uint32_t sequence = 0;

    for (int i = 1; i <= 4; i++)
        sequence = (sequence << 8) |
                   (unsigned char)data[i];

    return sequence;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET receiverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (receiverSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed." << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in receiverAddress{};
    receiverAddress.sin_family = AF_INET;
    receiverAddress.sin_port = htons(PORT);
    receiverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(receiverSocket, (sockaddr*)&receiverAddress,
             sizeof(receiverAddress)) == SOCKET_ERROR)
    {
        cout << "Bind failed." << endl;
        closesocket(receiverSocket);
        WSACleanup();
        return 1;
    }

    cout << "UDP file receiver is waiting..." << endl;

    while (true)
    {
        char packet[PACKET_SIZE + 300] = {};
        sockaddr_in senderAddress{};
        int senderLength = sizeof(senderAddress);

        // Wait for file metadata
        int bytes = recvfrom(receiverSocket, packet,
                             sizeof(packet), 0,
                             (sockaddr*)&senderAddress,
                             &senderLength);

        if (bytes < 11 || packet[0] != 'M')
            continue;

        unsigned int nameLength =
            ((unsigned char)packet[1] << 8) |
            (unsigned char)packet[2];

        if (nameLength == 0 || nameLength > 255 ||
            bytes != (int)(11 + nameLength))
        {
            cout << "Invalid file metadata." << endl;
            continue;
        }

        string filename(packet + 3, nameLength);

        // Remove directory information from the filename
        size_t separator = filename.find_last_of("/\\");
        if (separator != string::npos)
            filename = filename.substr(separator + 1);

        if (filename.empty() || filename == "." || filename == "..")
            continue;

        uint64_t fileSize = 0;

        for (int i = 3 + nameLength; i < 11 + nameLength; i++)
        {
            fileSize = (fileSize << 8) |
                       (unsigned char)packet[i];
        }

        string outputName = "received_" + filename;

        ofstream outputFile(outputName, ios::binary);

        if (!outputFile)
        {
            cout << "Could not create output file." << endl;
            continue;
        }

        cout << "\nClient connected through UDP." << endl;
        cout << "Receiving: " << filename << endl;
        cout << "File size: " << fileSize << " bytes" << endl;

        // Acknowledge metadata
        char metadataAck = 'K';
        sendto(receiverSocket, &metadataAck, 1, 0,
               (sockaddr*)&senderAddress, senderLength);

        uint32_t expectedSequence = 0;
        uint64_t totalReceived = 0;
        bool transferOK = true;

        while (totalReceived < fileSize)
        {
            char dataPacket[PACKET_SIZE] = {};
            sockaddr_in currentSender{};
            int currentSenderLength = sizeof(currentSender);

            int receivedBytes = recvfrom(
                receiverSocket, dataPacket, sizeof(dataPacket), 0,
                (sockaddr*)&currentSender, &currentSenderLength
            );

            if (receivedBytes <= 0)
                continue;

            // Handle a repeated metadata packet if its ACK was lost
            if (dataPacket[0] == 'M')
            {
                if (receivedBytes == bytes &&
                    string(dataPacket, receivedBytes) ==
                    string(packet, bytes))
                {
                    sendto(receiverSocket, &metadataAck, 1, 0,
                           (sockaddr*)&currentSender,
                           currentSenderLength);
                }
                continue;
            }

            if (receivedBytes < 5 || dataPacket[0] != 'D')
                continue;

            uint32_t sequence = readSequence(dataPacket);
            int payloadSize = receivedBytes - 5;

            if (sequence == expectedSequence)
            {
                if (totalReceived + payloadSize > fileSize)
                {
                    transferOK = false;
                    break;
                }

                outputFile.write(dataPacket + 5, payloadSize);

                totalReceived += payloadSize;
                expectedSequence++;

                cout << "\rReceived " << totalReceived
                     << " / " << fileSize << " bytes" << flush;
            }

            // ACK current or previously received packet
            if (sequence < expectedSequence)
            {
                sendAck(receiverSocket, currentSender,
                        currentSenderLength, sequence);
            }
        }

        outputFile.close();

        if (transferOK && totalReceived == fileSize)
        {
            cout << "\nFile received successfully!" << endl;
            cout << "Saved as: " << outputName << endl;
        }
        else
        {
            cout << "\nFile transfer incomplete." << endl;
        }
    }

    closesocket(receiverSocket);
    WSACleanup();

    return 0;
}
