#include <iostream>
#include <string>
#include <sstream>
#include <winsock2.h>
using namespace std;

// Receive HTTP headers
string receiveHeader(SOCKET s)
{
    string msg;
    char c;

    while(recv(s, &c, 1, 0) > 0)
    {
        msg += c;

        if(msg.size() >= 4 &&
           msg.substr(msg.size()-4) == "\r\n\r\n")
            break;
    }

    return msg;
}

int main()
{
    WSADATA wsa;
    SOCKET server, client;
    sockaddr_in addr = {};

    WSAStartup(MAKEWORD(2,2), &wsa);

    server = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "HTTP Server Started" << endl;

    while(true)
    {
        client = accept(server, NULL, NULL);

        while(true)
        {
            string request = receiveHeader(client);

            if(request.empty())
                break;

            cout << request << endl;

            string method, path, version;
            stringstream ss(request);

            ss >> method >> path >> version;

            string status, body;

            bool keepAlive = (version == "HTTP/1.1");

            if(version != "HTTP/1.0" &&
               version != "HTTP/1.1")
            {
                status = "505 HTTP Version Not Supported";
                keepAlive = false;
            }
            else if(method != "GET")
                status = "405 Method Not Allowed";

            else if(path == "/")
                status = "200 OK";

            else if(path == "/redirect")
                status = "301 Moved Permanently";

            else if(path == "/bad")
                status = "400 Bad Request";

            else if(path == "/login")
                status = "401 Unauthorized";

            else if(path == "/admin")
                status = "403 Forbidden";

            else if(path == "/error")
                status = "500 Internal Server Error";

            else
                status = "404 Not Found";

            body = status;

            string responseVersion = "HTTP/1.1";

            if(version == "HTTP/1.0")
                responseVersion = "HTTP/1.0";

            if(request.find("Connection: close")
               != string::npos)
                keepAlive = false;

            string response =
                responseVersion + " " + status + "\r\n";

            response += "Content-Type: text/plain\r\n";

            response += "Content-Length: " +
                        to_string(body.size()) + "\r\n";

            response += "Connection: ";
            response += keepAlive ? "keep-alive" : "close";

            response += "\r\n";

            if(status == "301 Moved Permanently")
                response += "Location: /\r\n";

            if(status == "401 Unauthorized")
                response += "WWW-Authenticate: Basic realm=\"Demo\"\r\n";

            if(status == "405 Method Not Allowed")
                response += "Allow: GET\r\n";

            response += "\r\n" + body;

            send(client, response.c_str(),
                 response.size(), 0);

            cout << "Response: " << status << endl;

            if(!keepAlive)
                break;
        }

        closesocket(client);
    }

    closesocket(server);
    WSACleanup();

    return 0;
}