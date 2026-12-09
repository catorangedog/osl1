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

    // One Bit ARQ Logic

    int expected = 0;
    int count = 0;

    while (true) {

        int bytes = recv(client, buffer, 1, 0);

        if (bytes <= 0)
            break;

        int seq = buffer[0] - '0';

        cout << "Received Sequence " << seq << endl;

        if (seq == expected) {

            cout << "Frame " << count << " accepted!" << endl;

            count++;
            expected = 1 - expected;

            // Simulate ACK loss
            if (count == 2) {
                cout << "ACK lost!" << endl;
                continue;
            }
        }
        else {
            cout << "Duplicate frame discarded!" << endl;
        }

        char ack = '0' + seq;

        send(client, &ack, 1, 0);

        cout << "Sending ACK " << seq << endl;
    }

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}