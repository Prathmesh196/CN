
#include <iostream>
#include <string>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

const int TOTAL_FRAMES = 8;
const int WINDOW_SIZE = 4;
const int PORT = 54006;
const int TIMEOUT = 2000;

// Function to send a data frame
void sendFrame(SOCKET senderSocket,
               sockaddr_in receiverAddr,
               int sequenceNumber) {

    string payload = "Message_" + to_string(sequenceNumber);

    string frame = "D|" + to_string(sequenceNumber) + "|" + payload;

    sendto(senderSocket,
           frame.c_str(),
           (int)frame.length(),
           0,
           (sockaddr*)&receiverAddr,
           sizeof(receiverAddr));

    cout << "Sent Frame " << sequenceNumber
         << ": " << frame << endl;
}

int main() {

    // Step 1: Initialize Winsock
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed." << endl;
        return 1;
    }

    // Step 2: Create UDP socket
    SOCKET senderSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (senderSocket == INVALID_SOCKET) {
        cout << "Socket creation failed." << endl;
        WSACleanup();
        return 1;
    }

    // Step 3: Configure receiver address
    sockaddr_in receiverAddr{};

    receiverAddr.sin_family = AF_INET;
    receiverAddr.sin_port = htons(PORT);
    receiverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Step 4: Set ACK timeout
    DWORD timeout = TIMEOUT;

    setsockopt(senderSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    // Step 5: Initialize sliding window variables
    int base = 0;
    int nextSeqNum = 0;

    cout << "Go-Back-N Sender Started" << endl;
    cout << "Window Size: " << WINDOW_SIZE << endl;
    cout << "Total Frames: " << TOTAL_FRAMES << endl;

    // Step 6: Main transmission loop
    while (base < TOTAL_FRAMES) {

        // Send frames within the current window
        while (nextSeqNum < base + WINDOW_SIZE &&
               nextSeqNum < TOTAL_FRAMES) {

            sendFrame(senderSocket, receiverAddr, nextSeqNum);

            nextSeqNum++;
        }

        // Step 7: Wait for acknowledgement
        char ackBuffer[100] = {0};

        sockaddr_in fromAddr{};
        int fromLength = sizeof(fromAddr);

        int bytesReceived = recvfrom(
            senderSocket,
            ackBuffer,
            sizeof(ackBuffer) - 1,
            0,
            (sockaddr*)&fromAddr,
            &fromLength
        );

        // Step 8: Handle timeout
        if (bytesReceived == SOCKET_ERROR) {

            int error = WSAGetLastError();

            if (error == WSAETIMEDOUT) {

                cout << "\nTimeout occurred!" << endl;
                cout << "Go-Back-N retransmission started." << endl;

                // Retransmit all outstanding frames
                for (int i = base; i < nextSeqNum; i++) {
                    sendFrame(senderSocket, receiverAddr, i);
                }

                continue;
            }

            cout << "Receive error: " << error << endl;
            break;
        }

        // Step 9: Process cumulative ACK
        ackBuffer[bytesReceived] = '\0';

        string ack(ackBuffer);

        if (ack.find("A|") != 0) {
            cout << "Invalid ACK received: " << ack << endl;
            continue;
        }

        int ackNumber = stoi(ack.substr(2));

        cout << "Received ACK: " << ackNumber << endl;

        // Step 10: Slide the window
        if (ackNumber >= base && ackNumber < nextSeqNum) {

            base = ackNumber + 1;

            cout << "Window moved forward." << endl;
            cout << "New Base: " << base << endl;

        }
        else {

            cout << "Duplicate or outdated ACK ignored." << endl;
        }
    }

    cout << "\nAll frames transmitted and acknowledged!" << endl;

    // Step 11: Close socket and cleanup
    closesocket(senderSocket);
    WSACleanup();

    return 0;
}
