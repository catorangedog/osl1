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

    // One Bit ARQ Logic

    int totalFrames = 6;
    int seq = 0;
    int i = 0;

    while (i < totalFrames) {

        char frame = '0' + seq;

        cout << "Sending Frame " << i << " with Sequence " << seq << endl;

        send(client, &frame, 1, 0);

        // Timeout
        fd_set readSet;
        FD_ZERO(&readSet);
        FD_SET(client, &readSet);

        timeval timeout = {3, 0};

        if (select(0, &readSet, NULL, NULL, &timeout) == 0) {
            cout << "Timeout! Retransmitting..." << endl;
            continue;
        }

        int bytes = recv(client, buffer, 1, 0);

        if (bytes <= 0)
            break;

        int ack = buffer[0] - '0';

        cout << "Received ACK " << ack << endl;

        if (ack == seq) {
            seq = 1 - seq;
            i++;
        }
    }

    if (i == totalFrames)
        cout << "All frames transmitted successfully!" << endl;

    closesocket(client);
    WSACleanup();

    return 0;
}