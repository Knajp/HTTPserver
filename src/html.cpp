#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>

namespace fs = std::filesystem;

std::string generateIndex() {
  std::ifstream file("index.php", std::ios::binary);
  if (!file)
    return "err";

  return std::string(std::istreambuf_iterator<char>(file),
                     std::istreambuf_iterator<char>());
}

std::string readHTML(const std::string &filename) {
  std::ifstream file("subsites/" + filename + ".html", std::ios::binary);
  if (!file)
    return "err";

  return std::string(std::istreambuf_iterator<char>(file),
                     std::istreambuf_iterator<char>());
}

std::string serveFile(const std::string filename) {
  std::cout << "CLIENT REQUEST: " << filename << "\n";

  std::ifstream file;

  for(const std::string& dir : {".", "subsites"})
  {
    auto path = dir + "/" + filename;

    if(fs::exists(path))
    {
      file.open(path);
      break;
    }
    else return "nf";

  }

  return std::string(std::istreambuf_iterator<char>(file),
                     std::istreambuf_iterator<char>());
}
