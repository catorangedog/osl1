#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    SOCKET client;
    sockaddr_in addr = {};
    char buffer[1024] = {0};

    WSAStartup(MAKEWORD(2,2), &wsa);

    client = socket(AF_INET, SOCK_DGRAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int len = sizeof(addr);

    // Hello Logic

    sendto(client, "Hello from Client", 17, 0,
           (sockaddr*)&addr, sizeof(addr));

    int bytes = recvfrom(client, buffer, 1023, 0,
                (sockaddr*)&addr, &len);

    buffer[bytes] = '\0';

    cout << buffer << endl;

    closesocket(client);
    WSACleanup();

    return 0;
}

//g++ tcp_client.cpp -o tcp_client.exe -lws2_32
//g++ tcp_server.cpp -o tcp_server.exe -lws2_32
//.\tcp_client.exe
//.\tcp_server.exe