#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    SOCKET client;
    sockaddr_in addr = {};
    char buffer[1024] = {0};

    WSAStartup(MAKEWORD(2,2), &wsa);

    client = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(client, (sockaddr*)&addr, sizeof(addr));

    // Hello Logic

    send(client, "Hello from Client", 17, 0);

    int bytes = recv(client, buffer, 1023, 0);

    buffer[bytes] = '\0';

    cout << buffer << endl;

    closesocket(client);
    WSACleanup();

    return 0;
}