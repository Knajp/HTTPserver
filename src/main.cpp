#include <iostream>
#include <cstring>
#include <sstream>
#include <string>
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

bool handleCustomPath(std::string path, int client)
{
  std::string filepath = path;

  std::string body = readHTML(filepath);
  if(std::strcmp(body.c_str(), "nf" ) == 0)
  {
    std::cerr << "Filepath: " << filepath << " doesn't exist, \n";
    respondNotFound(client);
    return false;
  }

  std::string response =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/html\r\n"
    "Content-Length: " + std::to_string(body.length()) + "\r\n"
    "Connection: close\r\n"
    "\r\n" +
    body;

    send(client, response.c_str(), response.length(), 0);

    return true;
}
bool serveAdditionalFile(const std::string& filename, int client)
{
  std::string body = serveFile(filename);
  if(std::strcmp(body.c_str(), "nf") == 0)
  {
    respondNotFound(client);
    return false;
  }
  std::string fileExtension = filename.substr(filename.find_last_of("."));

  std::string response =
  "HTTP/1.1 200 OK\r\n"
  "Content-Type: " + MIMETYPES.at(fileExtension) + "\r\n"
  "Content-Length: " + std::to_string(body.length()) + "\r\n"
  "Connection: close\r\n"
  "\r\n" +
  body;

  send(client, response.c_str(), response.length(), 0);

  return true;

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
        else if(std::string(PATH).find('.') != std::string::npos)
          serveAdditionalFile(PATH, client);
        else handleCustomPath(PATH, client);

        close(client);
    }
}
