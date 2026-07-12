#include <iostream>
#include <cstring>
#include <sstream>
#include <string_view>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <unordered_map>
#include "html.cpp"

const std::unordered_map<std::string, std::string> MIMETYPES = 
{
    {".html", "text/html"},
    {".css", "text/css"},
    {".js", "text/js"},
    {".json", "application/json"},
    {".png", "image/png"},
    {".jpg", "image/jpeg"},
    {".jpeg", "image/jpeg"},
    {".gif", "image/gif"},
    {".svg", "image/svg+xml"},
    {".ico", "image/x-icon"},
    {".txt", "text/plain"},
    {".pdf", "application/pdf"},
    {".wasm", "application/wasm"}
};

void respondNotFound(int client)
{
    const std::string response = 
        "HTTP/1.1 404 Not Found\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: 9\r\n"
        "Connection: close\r\n"
        "\r\n"
        "Not Found";
    
    std::cerr << "Returning 404!\n"; 
    send(client, response.c_str(), response.size(), 0);
}
void respondServerError(int client)
{
    const std::string response = 
        "HTTP/1.1 500 Internal Server Error\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: 21\r\n"
        "Connection: close\r\n"
        "\r\n"
        "Internal Server Error";

    std::cerr << "Returning 500!\n";
    send(client, response.c_str(), response.size(), 0);
}

std::string evaluateMIMEtype(std::string extension)
{
    auto it = MIMETYPES.find(extension);
    if(it != MIMETYPES.end())
        return it->second;

    return "application/octet-stream";
}

int main()
{
    int server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    if(bind(server, (sockaddr*)&addr, sizeof(addr)) < 0)
        {perror("bind"); return 1;}

    listen(server, 10);

    std::cout << "Listening on port 8080.\n";

    while(true)
    {
        int client = accept(server, nullptr, nullptr);
        std::cout << "ACCEPTED CLIENT\n";

        char buffer[4096];
        int bytes = recv(client, buffer, sizeof(buffer) - 1, 0);

        buffer[bytes] = '\0';
        std::cout << buffer << '\n';
        
        std::istringstream iss(buffer);

        std::string REC_METHOD, REC_PATH, REC_VERSION;

        iss >> REC_METHOD >> REC_PATH >> REC_VERSION;

        const char* METHOD = REC_METHOD.c_str();
        const char* PATH = REC_PATH.c_str();
        const char* VERSION = REC_VERSION.c_str();

        if(strcmp(PATH, "/") == 0)
        {
            std::string body = generateIndex();
            std::string response = 
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: text/html\r\n"
                "Content-Length: " + std::to_string(body.size()) + "\r\n"
                "Connection: close\r\n"
                "\r\n" +
                body;
        
            send(client, response.c_str(), response.size(), 0);
        }
        else if(strcmp(PATH, "/ai") == 0)
        {
            std::string body = readHTML("ai");
            if(strcmp(body.c_str(), "err") != 0)
            {
                std::string response =
                    "HTTP/1.1 200 OK\r\n"
                    "Content-Type: text/html\r\n"
                    "Content-Length: " + std::to_string(body.size()) + "\r\n"
                    "Connection: close\r\n"
                    "\r\n" +
                    body;

                send(client, response.c_str(), response.size(), 0);
            }
            else 
            {
                respondServerError(client);
            }
        }
        else
        {
            std::string_view view = PATH;
            if(!view.empty())
                view.remove_prefix(1);

            std::string fileBody = serveFile(std::string(view));

            if(strcmp(fileBody.c_str(), "nf") == 0)
                respondNotFound(client);
            else if(strcmp(fileBody.c_str(), "err") == 0)
                respondServerError(client);

            size_t pos = view.rfind('.');
            std::string_view ext = (pos == std::string_view::npos) ? std::string_view{} : view.substr(pos);

            std::string MIMEtype = evaluateMIMEtype(std::string(ext));

            std::string response = 
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: " + MIMEtype + "\r\n"
                "Content-Length: " + std::to_string(fileBody.size()) + "\r\n"
                "Connection: close\r\n"
                "\r\n" + fileBody;
            
            send(client, response.c_str(), response.size(), 0);
        }

        close(client);
    }
}