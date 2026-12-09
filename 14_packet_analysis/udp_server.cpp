#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    SOCKET server;
    sockaddr_in addr = {}, clientAddr = {};
    char buffer[1024] = {0};

    WSAStartup(MAKEWORD(2,2), &wsa);

    server = socket(AF_INET, SOCK_DGRAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));

    int len = sizeof(clientAddr);

    // Hello Logic

    int bytes = recvfrom(server, buffer, 1023, 0,
                (sockaddr*)&clientAddr, &len);

    buffer[bytes] = '\0';

    cout << buffer << endl;

    sendto(server, "Hello from Server", 17, 0,
           (sockaddr*)&clientAddr, len);

    closesocket(server);
    WSACleanup();

    return 0;
}