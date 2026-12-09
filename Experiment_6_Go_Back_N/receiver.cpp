
#include <iostream>
#include <string>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

const int PORT = 54006;
const int TOTAL_FRAMES = 8;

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

    cout << "Go-Back-N Receiver Started" << endl;
    cout << "Waiting for data frames..." << endl;

    //Step 5: Initialize expected sequence number
    int expectedSeqNum = 0;

    //Step 6: Configure frame loss simulation
    bool DROP_FRAME_TWO = true;
    bool frameTwoDropped = false;

    //Step 7: Continuously receive frames
    while(expectedSeqNum<TOTAL_FRAMES){

        char buffer[1024]={0};

        sockaddr_in senderAddr{};
        int senderLength = sizeof(senderAddr);

        int bytesReceived = recvfrom(receiverSocket, buffer, sizeof(buffer)-1,0,(sockaddr*)&senderAddr, &senderLength);

        if(bytesReceived == SOCKET_ERROR){
            cout<<"RECEIVE error:"<<WSAGetLastError()<<endl;
            continue;
        }
        buffer[bytesReceived]='\0';
        string frame(buffer);
        cout<<"\nReceived Frame: "<<frame<<endl;

        //Step 8: Validate frame format
        if(frame.find("D|")!=0){
            cout<<"Invalid frame received."<<endl;
            continue;
        }
        size_t separator = frame.find('|',2);

        if(separator == string::npos){
            cout<<"Invalid frame format."<<endl;
            continue;
        }

        int receivedSeqNum = stoi( frame.substr(2, separator -2));

        string message = frame.substr(separator+1);

        //Step 9: Simulate loss of frame 2
        if(DROP_FRAME_TWO && receivedSeqNum==2 && !frameTwoDropped){
            frameTwoDropped=true;

            cout<<"Simulating loss of frame 2."<<endl;
            cout<<"Frame discarded. No ACK sent."<<endl;
            continue;
        }
        // Step 10: Check frame sequence number
        if (receivedSeqNum == expectedSeqNum) {

            cout << "Frame accepted." << endl;
            cout << "Delivered: " << message << endl;

            expectedSeqNum++;
        }
        else {

            cout << "Out-of-order or duplicate frame discarded." << endl;
        }

        // Step 11: Send cumulative ACK
        int ackNumber = expectedSeqNum - 1;

        string ack = "A|" + to_string(ackNumber);

        sendto(
            receiverSocket,
            ack.c_str(),
            (int)ack.length(),
            0,
            (sockaddr*)&senderAddr,
            senderLength
        );

        cout << "Sent cumulative ACK: " << ackNumber << endl;
    }

    cout << "\nAll frames received successfully!" << endl;

    // Step 12: Close socket and cleanup
    closesocket(receiverSocket);
    WSACleanup();

    return 0;
}
    