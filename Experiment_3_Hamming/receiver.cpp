#include<iostream>
#include<string>
#include<winsock2.h>
#include<ws2tcpip.h>

using namespace std;

int main(){
    WSADATA wsa;
    SOCKET serverSocket, clientSocket;
    sockaddr_in serverAddress{};

    //Initialize Winsock
    if(WSAStartup(MAKEWORD(2,2), &wsa)!=0){
        cout<<"Winsock initialization failed.\n";
        return 1;
    }

    //Create TCP socket
    serverSocket=socket(AF_INET, SOCK_STREAM, 0);

    if(serverSocket ==INVALID_SOCKET){
        cout<<"Socket creation failed.\n";
        WSACleanup();
        return 1;
    }

    //Configure server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port=htons(54000);
    serverAddress.sin_addr.s_addr=INADDR_ANY;

    //Bind socket
    if(bind(serverSocket, (sockaddr*)&serverAddress, sizeof(serverAddress))==SOCKET_ERROR){
        cout<<"Bind failed.\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    //Listen for sender
    listen(serverSocket,1);
    cout<<"Receiver waiting for sender...\n";

    //Accept connection
    clientSocket=accept(serverSocket, nullptr, nullptr);

    if(clientSocket==INVALID_SOCKET){
        cout<<"Connection failed\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }
    cout<<"Sender connected successfully!\n";

    // Receive 12-bit Hamming codeword
    char buffer[13] = {0};
    int bytesReceived = recv(clientSocket, buffer, 12, 0);

    if (bytesReceived != 12) {
        cout << "Invalid data received.\n";
    } else {
        string received(buffer, 12);

        cout << "\nReceived codeword: " << received << endl;

        // Store bits using positions 1 to 12
        int bits[13] = {0};

        for (int i = 1; i <= 12; i++) {
            bits[i] = received[i - 1] - '0';
        }

        // Calculate syndrome
        int syndrome = 0;

        for (int p : {1, 2, 4, 8}) {
            int parity = 0;

            for (int i = 1; i <= 12; i++) {
                if (i & p) {
                    parity ^= bits[i];
                }
            }

            if (parity != 0) {
                syndrome += p;
            }
        }

        cout << "Syndrome: " << syndrome << endl;

        // Correct single-bit error
        if (syndrome >= 1 && syndrome <= 12) {
            cout << "Error detected at position: " << syndrome << endl;
            bits[syndrome] ^= 1;
            cout << "Error corrected.\n";
        } else if (syndrome == 0) {
            cout << "No error detected.\n";
        } else {
            cout << "Invalid syndrome. Cannot correct.\n";
        }

        // Display corrected codeword
        string corrected = "";

        for (int i = 1; i <= 12; i++) {
            corrected += char(bits[i] + '0');
        }

        cout << "Corrected codeword: " << corrected << endl;

        // Extract original 8 data bits
        string data = "";

        for (int i : {3, 5, 6, 7, 9, 10, 11, 12}) {
            data += char(bits[i] + '0');
        }

        // Convert binary data to ASCII
        int asciiValue = stoi(data, nullptr, 2);
        char originalCharacter = char(asciiValue);

        cout << "Recovered data bits: " << data << endl;
        cout << "ASCII value: " << asciiValue << endl;
        cout << "Recovered character: " << originalCharacter << endl;
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}




