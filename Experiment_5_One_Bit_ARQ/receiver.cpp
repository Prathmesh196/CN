
#include <iostream>
#include <string>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {

    // Step 1: Initialize Winsock
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed." << endl;
        return 1;
    }

    // Step 2: Create UDP socket
    SOCKET receiverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (receiverSocket == INVALID_SOCKET) {
        cout << "Socket creation failed." << endl;
        WSACleanup();
        return 1;
    }

    // Step 3: Configure receiver address
    sockaddr_in receiverAddr{};

    receiverAddr.sin_family = AF_INET;
    receiverAddr.sin_port = htons(54005);
    receiverAddr.sin_addr.s_addr = INADDR_ANY;

    // Step 4: Bind socket to port
    if (bind(receiverSocket, (sockaddr*)&receiverAddr,
             sizeof(receiverAddr)) == SOCKET_ERROR) {

        cout << "Bind failed." << endl;

        closesocket(receiverSocket);
        WSACleanup();
        return 1;
    }

    cout << "One-Bit ARQ Receiver Started" << endl;
    cout << "Waiting for data frames..." << endl;

    // Step 5: Initialize expected sequence number
    int expectedSequence = 0;

    // Step 6: Configure frame-loss simulation
    bool DROP_FIRST_DATA = true;
    bool firstFrameSeen = false;

    // Step 7: Continuously receive frames
    while (true) {

        char buffer[1024] = {0};

        sockaddr_in senderAddr{};
        int senderLength = sizeof(senderAddr);

        // Receive incoming data frame
        int bytesReceived = recvfrom(
            receiverSocket,
            buffer,
            sizeof(buffer) - 1,
            0,
            (sockaddr*)&senderAddr,
            &senderLength
        );

        if (bytesReceived == SOCKET_ERROR) {
            cout << "Receive error: "
                 << WSAGetLastError() << endl;
            continue;
        }

        buffer[bytesReceived] = '\0';

        string frame(buffer);

        cout << "\nFrame received: " << frame << endl;

        // Step 8: Validate frame format
        if (frame.length() < 4 ||
            frame[0] != 'D' || frame[1] != '|') {

            cout << "Invalid frame received." << endl;
            continue;
        }

        size_t separator = frame.find('|', 2);

        if (separator == string::npos) {
            cout << "Invalid frame format." << endl;
            continue;
        }

        int receivedSequence = frame[2] - '0';
        string message = frame.substr(separator + 1);

        if (receivedSequence != 0 && receivedSequence != 1) {
            cout << "Invalid sequence number." << endl;
            continue;
        }

        // Step 9: Simulate loss of the first data frame
        if (DROP_FIRST_DATA && !firstFrameSeen) {

            firstFrameSeen = true;

            cout << "Simulating frame loss!" << endl;
            cout << "Frame discarded. No ACK sent." << endl;

            continue;
        }

        // Step 10: Check sequence number
        if (receivedSequence == expectedSequence) {

            cout << "New frame accepted." << endl;

            if (message == "__EXIT__") {
                cout << "Termination request received." << endl;
            }
            else {
                cout << "Delivered message: "
                     << message << endl;
            }

            // Change expected sequence number
            expectedSequence = 1 - expectedSequence;

        }
        else {

            cout << "Duplicate frame detected." << endl;
            cout << "Message will not be delivered again." << endl;
        }

        // Step 11: Send acknowledgement
        string ack = "A|" + to_string(receivedSequence);

        sendto(
            receiverSocket,
            ack.c_str(),
            (int)ack.length(),
            0,
            (sockaddr*)&senderAddr,
            senderLength
        );

        cout << "Sent " << ack << endl;

        // Step 12: Terminate after acknowledging exit frame
        if (message == "__EXIT__") {
            break;
        }
    }

    // Step 13: Close socket and cleanup
    closesocket(receiverSocket);

    WSACleanup();

    cout << "Receiver terminated." << endl;

    return 0;
}
