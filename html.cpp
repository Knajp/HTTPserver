#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>

namespace fs = std::filesystem;

std::string generateIndex()
{
    std::string body =
        "<!DOCTYPE html>\r\n"
        "<html lang=\"en\">\r\n"
        "<head>\r\n"
        "<meta charset=\"UTF-8\">\r\n"
        "<title>HTTP SERVER</title>\r\n"
        "</head>\r\n"
        "<body>\r\n"
        "<h1>Site Root</h1>\r\n"
        "<ul>\r\n";

    for(const auto& entry : fs::directory_iterator("subsites"))
    {
        std::string filename = entry.path().filename().string();
        std::string name = filename.substr(0, filename.size() - 5);

        body += "<li><a href=\"/";
        body += name;
        body += "\">";
        body += filename;
        body += "</a></li>\r\n";
    }

    body +=
        "</ul>\r\n"
        "</body>\r\n"
        "</html>\r\n";
    
    return body;

}

std::string readHTML(const std::string& filename)
{
    std::ifstream file("subsites/" + filename + ".html", std::ios::binary);
    if (!file)
        return "err";

    return std::string(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    );
}

std::string serveFile(const std::string filename)
{
    std::cout << "CLIENT REQUEST: " << filename << "\n";

    std::error_code ec;
    bool fileExists = fs::exists("subsites/" + filename, ec);

    if(ec)
    {
        std::cerr << "Filesystem error: " << ec.message() << "\n";
        return "err";
    }
    if(!fileExists)
        return "nf";

    std::ifstream file("subsites/" + filename, std::ios::binary);
    if(!file)
        return "err";

    return std::string(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    );
}