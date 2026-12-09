#include <iostream>
#include <fstream>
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

    // File Transfer Logic

    string files[4] = {
        "received_script.py",
        "received_input.txt",
        "received_audio.mp3",
        "received_video.mp4"
    };

    for (int i = 0; i < 4; i++) {

        ofstream file(files[i], ios::binary);

        int bytes;

        while ((bytes = recvfrom(server, buffer, 1024, 0,
                     (sockaddr*)&clientAddr, &len)) > 0) {

            file.write(buffer, bytes);
        }

        file.close();

        cout << files[i] << " received!" << endl;
    }

    closesocket(server);
    WSACleanup();

    return 0;
}