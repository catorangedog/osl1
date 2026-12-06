#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    SOCKET server, client;
    sockaddr_in addr = {};
    char buffer[1024] = {0};

    WSAStartup(MAKEWORD(2,2), &wsa);

    server = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));

    listen(server, 1);

    client = accept(server, NULL, NULL);

    // Go-Back-N Logic

    int expected = 0;
    bool lost = false;

    while (true) {

        int bytes = recv(client, buffer, 1, 0);

        if (bytes <= 0)
            break;

        int seq = buffer[0] - '0';

        cout << "Received Frame " << seq << endl;

        // Simulate frame loss once
        if (seq == 1 && !lost) {

            cout << "Frame 1 lost!" << endl;

            lost = true;
            continue;
        }

        if (seq == expected) {

            cout << "Frame " << seq << " accepted!" << endl;

            expected++;
        }
        else {
            cout << "Frame " << seq << " discarded!" << endl;
        }

        char ack = '0' + expected;

        send(client, &ack, 1, 0);

        cout << "Sending ACK " << expected << endl;
    }

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}