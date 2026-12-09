
#include <iostream>
#include <string>
#include <vector>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

const int TOTAL_FRAMES = 8;
const int WINDOW_SIZE = 4;
const int PORT = 54007;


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
    receiverAddr.sin_port = htons(PORT);
    receiverAddr.sin_addr.s_addr = INADDR_ANY;

    // Step 4: Bind socket
    if (bind(receiverSocket, (sockaddr*)&receiverAddr,
             sizeof(receiverAddr)) == SOCKET_ERROR) {

        cout << "Bind failed." << endl;

        closesocket(receiverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Selective Repeat Receiver Started" << endl;
    cout << "Waiting for data frames..." << endl;

    // Step 5: Initialize receiver variables
    int expectedSeqNum = 0;

    vector<bool> received(TOTAL_FRAMES, false);
    vector<string> frameData(TOTAL_FRAMES);

    // Step 6: Configure frame-loss simulation
    bool DROP_FRAME_TWO = true;
    bool frameTwoDropped = false;

    // Step 7: Continuously receive frames
    while (expectedSeqNum < TOTAL_FRAMES) {

        char buffer[1024] = {0};

        sockaddr_in senderAddr{};
        int senderLength = sizeof(senderAddr);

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

        cout << "\nReceived Frame: " << frame << endl;

        // Step 8: Validate frame format
        if (frame.find("D|") != 0) {
            cout << "Invalid frame received." << endl;
            continue;
        }

        size_t separator = frame.find('|', 2);

        if (separator == string::npos) {
            cout << "Invalid frame format." << endl;
            continue;
        }

        int receivedSeqNum;

        try {
            receivedSeqNum = stoi(
                frame.substr(2, separator - 2)
            );
        }
        catch (...) {
            cout << "Invalid sequence number." << endl;
            continue;
        }

        string message = frame.substr(separator + 1);

        if (receivedSeqNum < 0 ||
            receivedSeqNum >= TOTAL_FRAMES) {

            cout << "Sequence number out of range." << endl;
            continue;
        }

        // Step 9: Simulate loss of first transmission of Frame 2
        if (DROP_FRAME_TWO &&
            receivedSeqNum == 2 &&
            !frameTwoDropped) {

            frameTwoDropped = true;

            cout << "Simulating loss of Frame 2!" << endl;
            cout << "Frame discarded. No ACK sent." << endl;

            continue;
        }

        // Step 10: Check whether frame is within receiver window
        if (receivedSeqNum < expectedSeqNum) {

            cout << "Previously delivered duplicate frame." << endl;
        }
        else if (receivedSeqNum >= expectedSeqNum + WINDOW_SIZE) {

            cout << "Frame outside receiver window. Discarded." << endl;
            continue;
        }
        else {

            // Accept and buffer the frame
            if (!received[receivedSeqNum]) {

                received[receivedSeqNum] = true;
                frameData[receivedSeqNum] = message;

                cout << "Frame " << receivedSeqNum
                     << " accepted and buffered." << endl;
            }
            else {

                cout << "Duplicate Frame "
                     << receivedSeqNum << " received." << endl;
            }
        }

        // Step 11: Send individual acknowledgement
        string ack = "A|" + to_string(receivedSeqNum);

        sendto(
            receiverSocket,
            ack.c_str(),
            (int)ack.length(),
            0,
            (sockaddr*)&senderAddr,
            senderLength
        );

        cout << "Sent ACK: " << ack << endl;

        // Step 12: Deliver consecutive buffered frames in order
        while (expectedSeqNum < TOTAL_FRAMES &&
               received[expectedSeqNum]) {

            cout << "Delivered Frame " << expectedSeqNum
                 << ": " << frameData[expectedSeqNum] << endl;

            expectedSeqNum++;
        }
    }

    cout << "\nAll frames received and delivered in order!" << endl;

    // Step 13: Close socket and cleanup
    closesocket(receiverSocket);
    WSACleanup();

    return 0;
}
