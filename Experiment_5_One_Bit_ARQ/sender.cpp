
/* ========================= sender.cpp ========================= */

#include <iostream>
#include <string>
#include <cstring>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET senderSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (senderSocket == INVALID_SOCKET) {
        cout << "Socket creation failed." << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in receiverAddr{};
    receiverAddr.sin_family = AF_INET;
    receiverAddr.sin_port = htons(54005);
    receiverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Set ACK timeout to 2 seconds
    DWORD timeout = 2000;
    setsockopt(senderSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    int sequenceNumber = 0;
    const int MAX_RETRIES = 5;

    cout << "One-Bit ARQ Sender Started" << endl;
    cout << "Enter messages to send (type exit to stop)." << endl;

    string message;

    while (true) {
        cout << "\nEnter message: ";
        getline(cin, message);

        bool isExit = (message == "exit");

        string payload = isExit ? "__EXIT__" : message;

        // Construct data frame: D|sequence number|message
        string frame = "D|" + to_string(sequenceNumber) + "|" + payload;

        bool acknowledged = false;

        for (int attempt = 1; attempt <= MAX_RETRIES; attempt++) {

            cout << "\nSending Frame: " << frame << endl;
            cout << "Sequence Number: " << sequenceNumber << endl;
            cout << "Attempt: " << attempt << endl;

            sendto(senderSocket, frame.c_str(),
                   (int)frame.length(), 0,
                   (sockaddr*)&receiverAddr, sizeof(receiverAddr));

            char ackBuffer[100] = {0};
            sockaddr_in fromAddr{};
            int fromLength = sizeof(fromAddr);

            int bytesReceived = recvfrom(
                senderSocket, ackBuffer, sizeof(ackBuffer) - 1,
                0, (sockaddr*)&fromAddr, &fromLength
            );

            if (bytesReceived == SOCKET_ERROR) {
                int error = WSAGetLastError();

                if (error == WSAETIMEDOUT) {
                    cout << "ACK Timeout! Retransmitting frame..." << endl;
                    continue;
                }

                cout << "Receive error: " << error << endl;
                break;
            }

            ackBuffer[bytesReceived] = '\0';

            string ack(ackBuffer);
            string expectedAck = "A|" + to_string(sequenceNumber);

            if (ack == expectedAck) {
                cout << "ACK " << sequenceNumber
                     << " received successfully!" << endl;

                acknowledged = true;
                break;
            } else {
                cout << "Incorrect ACK received: " << ack << endl;
            }
        }

        if (!acknowledged) {
            cout << "Maximum retries reached. Stopping sender." << endl;
            break;
        }

        // Alternate between sequence numbers 0 and 1
        sequenceNumber = 1 - sequenceNumber;

        if (isExit) {
            cout << "Communication terminated." << endl;
            break;
        }
    }

    closesocket(senderSocket);
    WSACleanup();

    return 0;
}
