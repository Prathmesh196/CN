
#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

const double PI = 3.14159265358979323846;

bool sendAll(SOCKET sock, const string& message)
{
    int totalSent = 0;

    while (totalSent < (int)message.size())
    {
        int bytes = send(sock, message.c_str() + totalSent,
                         (int)message.size() - totalSent, 0);

        if (bytes <= 0)
            return false;

        totalSent += bytes;
    }

    return true;
}

bool receiveLine(SOCKET sock, string& message)
{
    message.clear();
    char ch;

    while (true)
    {
        int bytes = recv(sock, &ch, 1, 0);

        if (bytes <= 0)
            return false;

        if (ch == '\n')
            return true;

        message += ch;
    }
}

string calculate(string request)
{
    stringstream ss(request);
    string type, operation;
    double a, b, result;

    getline(ss, type, '|');
    getline(ss, operation, '|');

    if (type == "A")
    {
        ss >> a;
        ss.ignore();
        ss >> b;

        if (operation == "+")
            result = a + b;
        else if (operation == "-")
            result = a - b;
        else if (operation == "*")
            result = a * b;
        else if (operation == "/")
        {
            if (b == 0)
                return "Error: Division by zero is not allowed.";
            result = a / b;
        }
        else
            return "Error: Invalid arithmetic operation.";

        return "Result: " + to_string(result);
    }
    else if (type == "T")
    {
        ss >> a;

        double radians = a * PI / 180.0;

        if (operation == "SIN")
            result = sin(radians);
        else if (operation == "COS")
            result = cos(radians);
        else if (operation == "TAN")
        {
            if (fabs(cos(radians)) < 1e-10)
                return "Error: Tangent is undefined for this angle.";

            result = tan(radians);
        }
        else
            return "Error: Invalid trigonometric operation.";

        return "Result: " + to_string(result);
    }

    return "Error: Invalid request.";
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(54004);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddress,
         sizeof(serverAddress));

    listen(serverSocket, 1);

    cout << "Calculator server waiting for client..." << endl;

    SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Client connection failed." << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Client connected!" << endl;

    string request;

    while (receiveLine(clientSocket, request))
    {
        if (request == "EXIT")
            break;

        cout << "Request received: " << request << endl;

        string response = calculate(request) + "\n";

        if (!sendAll(clientSocket, response))
            break;

        cout << "Response sent: " << response;
    }

    cout << "Client disconnected." << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
