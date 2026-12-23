#include <iostream>
#include <WS2tcpip.h>
#include <cstring>
#include <string>

#pragma comment(lib, "ws2_32.lib")
using namespace std;

int main()
{
    WSADATA data;
    int wsOk = WSAStartup(MAKEWORD(2, 2), &data);
    if (wsOk != 0) {
        cout << "Can't start Winsock! " << wsOk << endl;
        return 1;
    }

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port   = htons(54000);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    SOCKET out = socket(AF_INET, SOCK_STREAM, 0);
    if (out == INVALID_SOCKET) {
        cout << "socket() failed: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    if (connect(out, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        cout << "connect() failed: " << WSAGetLastError() << endl;
        closesocket(out);
        WSACleanup();
        return 1;
    }

    string msg;
    while (true) {
        msg.clear();
        if (!(cin >> msg)) break;

        int sendOk = send(out, msg.c_str(), (int)msg.size(), 0);
        if (sendOk == SOCKET_ERROR) {
            cout << "send() failed: " << WSAGetLastError() << endl;
            break;
        }

        if (msg == "0")
        {
            cout << "Server disconneted!" << endl;
            break;
        }
    }

    closesocket(out);
    WSACleanup();
    return 0;
}