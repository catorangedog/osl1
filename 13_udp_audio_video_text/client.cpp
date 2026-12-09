#include <iostream>
#include <fstream>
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

    // File Transfer Logic

    string files[4] = {
        "script.py",
        "input.txt",
        "audio.mp3",
        "video.mp4"
    };

    for (int i = 0; i < 4; i++) {

        ifstream file(files[i], ios::binary);

        int bytes;

        while (file.read(buffer, 1024) || file.gcount() > 0) {

            bytes = file.gcount();

            sendto(client, buffer, bytes, 0,
                   (sockaddr*)&addr, sizeof(addr));

            Sleep(1);
        }

        // Indicate end of file
        sendto(client, buffer, 0, 0,
               (sockaddr*)&addr, sizeof(addr));

        file.close();

        cout << files[i] << " sent!" << endl;
    }

    closesocket(client);
    WSACleanup();

    return 0;
}