#include <iostream>
#include <WS2tcpip.h>
#include <cstring>

#pragma comment (lib, "ws2_32.lib")

using namespace std;

int main()
{
    WSADATA data;
    WORD version = MAKEWORD(2, 2);
    int wsOk = WSAStartup(version, &data);
    if (wsOk !=0)
    {
        cout << "Can't start Winsock!" << wsOk;
        return 1;
    }
    
    SOCKET in = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverHint;
    serverHint.sin_addr.S_un.S_addr = ADDR_ANY;
    serverHint.sin_family = AF_INET;
    serverHint.sin_port = htons(54000);

    if (bind(in, (sockaddr*)&serverHint, sizeof(serverHint)) == SOCKET_ERROR)
    {
        cout << "Can't bind socket!" << WSAGetLastError() << endl;
        return 1;
    }
    
    listen(in, SOMAXCONN);

    sockaddr_in client;
    int clientLength = sizeof(client);
    SOCKET clientSocket = accept(in, (sockaddr*)&client, &clientLength);    
    char clientIp[256];
    ZeroMemory(clientIp, 256);
    inet_ntop(AF_INET, &client.sin_addr, clientIp, 256);
    closesocket(in);
    char buf[1024];

    while (true)
    {
        ZeroMemory(buf, 1024);

        int bytesIn = recv(clientSocket, buf, 1024, 0);

        if (bytesIn == SOCKET_ERROR)
        {
            cout << "Error receiving from client " << WSAGetLastError() << endl;
            return 1;
        }

        if (bytesIn == 0)
        {
            cout << "Disconnected" << endl;
            return 1;
        }

        cout << "Message recv from " << clientIp << " : " << buf << endl;
    
        if (strcmp(buf, "0") == 0) break;

        send(clientSocket, buf, bytesIn, 0);
    }

    closesocket(clientSocket);
    WSACleanup();
    return 0;
}