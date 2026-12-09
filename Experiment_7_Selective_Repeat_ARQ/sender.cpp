
#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;
using namespace chrono;

const int TOTAL_FRAMES = 8;
const int WINDOW_SIZE = 4;
const int PORT = 54007;
const int TIMEOUT = 2000;


// Function to send an individual frame
bool sendFrame(SOCKET senderSocket,
               const sockaddr_in& receiverAddr,
               int sequenceNumber) {

    string payload = "Message_" + to_string(sequenceNumber);

    string frame = "D|" + to_string(sequenceNumber) + "|" + payload;

    int result = sendto(
        senderSocket,
        frame.c_str(),
        (int)frame.length(),
        0,
        (const sockaddr*)&receiverAddr,
        sizeof(receiverAddr)
    );

    if (result == SOCKET_ERROR) {
        cout << "Error sending Frame " << sequenceNumber << endl;
        return false;
    }

    cout << "Sent Frame " << sequenceNumber << endl;

    return true;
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

    // Step 4: Enable non-blocking mode
    u_long mode = 1;

    if (ioctlsocket(senderSocket, FIONBIO, &mode) == SOCKET_ERROR) {
        cout << "Could not enable non-blocking mode." << endl;
        closesocket(senderSocket);
        WSACleanup();
        return 1;
    }

    // Step 5: Initialize sliding window variables
    int base = 0;
    int nextSeqNum = 0;

    vector<bool> acknowledged(TOTAL_FRAMES, false);
    vector<bool> sent(TOTAL_FRAMES, false);

    vector<steady_clock::time_point> lastSent(TOTAL_FRAMES);

    cout << "Selective Repeat Sender Started" << endl;
    cout << "Window Size: " << WINDOW_SIZE << endl;
    cout << "Total Frames: " << TOTAL_FRAMES << endl;

    // Step 6: Main transmission loop
    while (base < TOTAL_FRAMES) {

        // Send frames within the current window
        while (nextSeqNum < base + WINDOW_SIZE &&
               nextSeqNum < TOTAL_FRAMES) {

            if (sendFrame(senderSocket, receiverAddr, nextSeqNum)) {

                sent[nextSeqNum] = true;
                lastSent[nextSeqNum] = steady_clock::now();

                nextSeqNum++;
            }
            else {
                break;
            }
        }

        // Step 7: Receive acknowledgements
        while (true) {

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

            if (bytesReceived == SOCKET_ERROR) {

                int error = WSAGetLastError();

                if (error == WSAEWOULDBLOCK) {
                    break;
                }

                cout << "ACK receive error: " << error << endl;
                break;
            }

            ackBuffer[bytesReceived] = '\0';

            string ack(ackBuffer);

            if (ack.find("A|") != 0) {
                cout << "Invalid ACK: " << ack << endl;
                continue;
            }

            int ackNumber;

            try {
                ackNumber = stoi(ack.substr(2));
            }
            catch (...) {
                cout << "Invalid ACK number." << endl;
                continue;
            }

            if (ackNumber < 0 || ackNumber >= TOTAL_FRAMES) {
                cout << "ACK number out of range." << endl;
                continue;
            }

            cout << "Received ACK: " << ackNumber << endl;

            if (sent[ackNumber] && !acknowledged[ackNumber]) {

                acknowledged[ackNumber] = true;

                cout << "Frame " << ackNumber
                     << " acknowledged." << endl;
            }
            else {
                cout << "Duplicate or unexpected ACK ignored." << endl;
            }
        }

        // Step 8: Slide the window over consecutively ACKed frames
        while (base < TOTAL_FRAMES && acknowledged[base]) {
            base++;
        }

        // Step 9: Check timeout of each unacknowledged frame
        auto currentTime = steady_clock::now();

        for (int i = base; i < nextSeqNum; i++) {

            if (sent[i] && !acknowledged[i]) {

                auto elapsed = duration_cast<milliseconds>(
                    currentTime - lastSent[i]
                ).count();

                if (elapsed >= TIMEOUT) {

                    cout << "\nTimeout for Frame " << i << endl;

                    if (sendFrame(senderSocket, receiverAddr, i)) {
                        cout << "Retransmitted Frame " << i << endl;
                        lastSent[i] = steady_clock::now();
                    }
                }
            }
        }

        // Small delay to avoid continuous busy polling
        this_thread::sleep_for(milliseconds(10));
    }

    cout << "\nAll frames transmitted and acknowledged!" << endl;

    // Step 10: Close socket and cleanup
    closesocket(senderSocket);
    WSACleanup();

    return 0;
}
